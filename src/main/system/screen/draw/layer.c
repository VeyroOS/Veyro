/*
 * Композитор: слои с z-порядком + грязные прямоугольники + задний буфер.
 * Потоки кооперативные, а здесь нет ни одного yield, поэтому блокировки
 * не нужны.
 */
#include "internal.h"

#define DIRTY_MAX 16

enum { L_FREE = 0, L_RECT, L_IMAGE, L_PAINT };

typedef struct {
    int type, visible, opaque;
    int x, y, w, h, z;
    uint32_t seq;                   /* порядок создания */
    rgba_t color;
    const unsigned char* rgba;
    layer_paint_fn fn;
    void* arg;
} layer_t;

typedef struct { int x0, y0, x1, y1; } rect_t;

static layer_t  layers[LAYER_MAX];
static int      order[LAYER_MAX];   /* id слоёв снизу вверх */
static int      count = 0;
static uint32_t next_seq = 0;

static rect_t dirty[DIRTY_MAX];
static int    ndirty = 0;
static int    paused = 0;

static uint32_t back[VIDEO_GFX_WIDTH * VIDEO_GFX_HEIGHT];

/* ---------- грязные области ---------- */

static int area(rect_t r) { return (r.x1 - r.x0) * (r.y1 - r.y0); }

static rect_t join(rect_t a, rect_t b) {
    if (b.x0 < a.x0) a.x0 = b.x0;
    if (b.y0 < a.y0) a.y0 = b.y0;
    if (b.x1 > a.x1) a.x1 = b.x1;
    if (b.y1 > a.y1) a.y1 = b.y1;
    return a;
}

static void add_dirty(rect_t r) {
    /* склеиваем, пока это не дороже, чем рисовать по отдельности */
    for (int i = 0; i < ndirty; ) {
        rect_t u = join(r, dirty[i]);
        if (area(u) <= area(r) + area(dirty[i])) {
            r = u;
            dirty[i] = dirty[--ndirty];
            i = 0;
        } else {
            i++;
        }
    }
    if (ndirty < DIRTY_MAX) { dirty[ndirty++] = r; return; }

    /* список полон: объединяем с тем, где прирост площади меньше всего */
    int best = 0, cost = 0x7FFFFFFF;
    for (int i = 0; i < ndirty; i++) {
        int grow = area(join(r, dirty[i])) - area(dirty[i]);
        if (grow < cost) { cost = grow; best = i; }
    }
    dirty[best] = join(r, dirty[best]);
}

void comp_invalidate(int x, int y, int w, int h) {
    int i0, i1, j0, j1;
    if (!px_clip(x, w, 0, VIDEO_GFX_WIDTH, &i0, &i1)) return;
    if (!px_clip(y, h, 0, VIDEO_GFX_HEIGHT, &j0, &j1)) return;
    add_dirty((rect_t){ x + i0, y + j0, x + i1, y + j1 });
}

void comp_invalidate_all(void) {
    ndirty = 0;
    comp_invalidate(0, 0, VIDEO_GFX_WIDTH, VIDEO_GFX_HEIGHT);
}

/* ---------- слои ---------- */

static layer_t* get(int id) {
    return (id >= 0 && id < LAYER_MAX && layers[id].type != L_FREE) ? &layers[id] : 0;
}

static void touch(const layer_t* l) {
    if (l->visible) comp_invalidate(l->x, l->y, l->w, l->h);
}

static int above(const layer_t* a, const layer_t* b) {
    return a->z > b->z || (a->z == b->z && a->seq > b->seq);
}

static void sort_layers(void) {
    count = 0;
    for (int id = 0; id < LAYER_MAX; id++) {
        if (layers[id].type == L_FREE) continue;
        int i = count++;
        while (i > 0 && above(&layers[order[i - 1]], &layers[id])) {
            order[i] = order[i - 1];
            i--;
        }
        order[i] = id;
    }
}

static int create(int type, int x, int y, int w, int h, int z) {
    if (w <= 0 || h <= 0) return -1;
    for (int id = 0; id < LAYER_MAX; id++) {
        layer_t* l = &layers[id];
        if (l->type != L_FREE) continue;
        *l = (layer_t){ .type = type, .visible = 1, .x = x, .y = y,
                        .w = w, .h = h, .z = z, .seq = next_seq++ };
        sort_layers();
        touch(l);
        return id;
    }
    return -1;
}

int layer_create_rect(int x, int y, int w, int h, int z, rgba_t color) {
    int id = create(L_RECT, x, y, w, h, z);
    if (id >= 0) {
        layers[id].color = color;
        layers[id].opaque = color.a == 255;
    }
    return id;
}

int layer_create_image(int x, int y, int z, const char* path) {
    const image_t* im = image_find(path);
    if (!im) return -1;
    int id = create(L_IMAGE, x, y, im->w, im->h, z);
    if (id >= 0) {
        layers[id].rgba = im->rgba;
        /* один раз проверяем альфу: под непрозрачной картинкой рисовать нечего */
        int n = im->w * im->h, i = 0;
        while (i < n && im->rgba[i * 4 + 3] == 255) i++;
        layers[id].opaque = i == n;
    }
    return id;
}

int layer_create_paint(int x, int y, int w, int h, int z, layer_paint_fn fn, void* arg) {
    if (!fn) return -1;
    int id = create(L_PAINT, x, y, w, h, z);
    if (id >= 0) {
        layers[id].fn = fn;
        layers[id].arg = arg;
    }
    return id;
}

void layer_destroy(int id) {
    layer_t* l = get(id);
    if (!l) return;
    touch(l);
    l->type = L_FREE;
    sort_layers();
}

void layer_move(int id, int x, int y) {
    layer_t* l = get(id);
    if (!l || (l->x == x && l->y == y)) return;
    touch(l);                       /* старое место */
    l->x = x;
    l->y = y;
    touch(l);                       /* новое место */
}

void layer_set_z(int id, int z) {
    layer_t* l = get(id);
    if (!l || l->z == z) return;
    l->z = z;
    sort_layers();
    touch(l);
}

void layer_show(int id, int visible) {
    layer_t* l = get(id);
    visible = visible ? 1 : 0;
    if (!l || l->visible == visible) return;
    l->visible = 1;
    touch(l);
    l->visible = visible;
}

void layer_set_color(int id, rgba_t c) {
    layer_t* l = get(id);
    if (!l || l->type != L_RECT) return;
    if (l->color.r == c.r && l->color.g == c.g && l->color.b == c.b && l->color.a == c.a) return;
    l->color = c;
    l->opaque = c.a == 255;
    touch(l);
}

void layer_invalidate(int id) {
    layer_t* l = get(id);
    if (l) touch(l);
}

/* ---------- сборка кадра ---------- */

static int overlap(const layer_t* l, rect_t r, rect_t* out) {
    int i0, i1, j0, j1;
    if (!px_clip(l->x, l->w, r.x0, r.x1, &i0, &i1)) return 0;
    if (!px_clip(l->y, l->h, r.y0, r.y1, &j0, &j1)) return 0;
    *out = (rect_t){ l->x + i0, l->y + j0, l->x + i1, l->y + j1 };
    return 1;
}

static void set_clip(rect_t r) {
    draw_target.x0 = r.x0; draw_target.y0 = r.y0;
    draw_target.x1 = r.x1; draw_target.y1 = r.y1;
}

static void compose(rect_t r) {
    /* начинаем с самого верхнего слоя, который целиком закрывает область */
    int start = -1;
    for (int i = count - 1; i >= 0; i--) {
        const layer_t* l = &layers[order[i]];
        rect_t c;
        if (l->visible && l->opaque && overlap(l, r, &c) &&
            c.x0 == r.x0 && c.y0 == r.y0 && c.x1 == r.x1 && c.y1 == r.y1) {
            start = i;
            break;
        }
    }
    if (start < 0) {
        set_clip(r);
        draw_clear((rgba_t){ 0, 0, 0, 255 });
        start = 0;
    }

    for (int i = start; i < count; i++) {
        const layer_t* l = &layers[order[i]];
        rect_t c;
        if (!l->visible || !overlap(l, r, &c)) continue;
        set_clip(c);
        switch (l->type) {
            case L_RECT:  draw_fill_rect(l->x, l->y, l->w, l->h, l->color); break;
            case L_IMAGE: draw_image(l->x, l->y, l->rgba, l->w, l->h);      break;
            case L_PAINT: l->fn(l->x, l->y, l->arg);                        break;
        }
    }
}

void comp_present(void) {
    if (paused || !gfx_active() || ndirty == 0) return;

    draw_target_t screen = draw_target;
    draw_target.buf = back;

    for (int i = 0; i < ndirty; i++) {
        rect_t r = dirty[i];
        compose(r);
        for (int y = r.y0; y < r.y1; y++) {
            int off = y * VIDEO_GFX_WIDTH + r.x0;
            px_copy(gfx_fb() + off, back + off, (uint32_t)(r.x1 - r.x0));
        }
    }
    ndirty = 0;
    draw_target = screen;
}

void comp_pause(int on) {
    paused = on ? 1 : 0;
    if (!paused) comp_invalidate_all();
}
