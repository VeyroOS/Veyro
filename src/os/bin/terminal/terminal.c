/* Veyro terminal: command aliases are loaded from /bin/terminal/command.txt. */
#include "../../SYSTEM.h"
#include "input.h"
#include "commands.h"
#include "../bash/bash.h"
#include "../../../test/test.h"
#include "../../../kernel.h"
#include "../../../main/system/screen/screen.h"

#define TERM_LINE_MAX 256
#define TERM_NAME_MAX 40
#define TERM_MAX_COMMANDS 32
#define TERM_MAX_ARGS 16
#define TERM_CONFIG_PATH "/bin/terminal/command.txt"

typedef struct { char function[TERM_NAME_MAX]; char name[TERM_NAME_MAX]; } term_binding_t;
typedef struct { const char *name; terminal_command_handler_t handler; } term_function_t;

static term_binding_t bindings[TERM_MAX_COMMANDS];
static int binding_count;
static int terminal_initialized;
static int bash_ready;
static int config_status;   /* TERM_OK / TERM_WARN / TERM_ERR */

static unsigned int tlen(const char *s) { unsigned int n=0; if(s) while(s[n]) n++; return n; }
static void tcopy(char *d, const char *s, unsigned int cap) {
    unsigned int i=0; if(!cap) return;
    while(s && s[i] && i+1<cap) { d[i]=s[i]; i++; }
    d[i]=0;
}
static int teq(const char *a, const char *b) {
    unsigned int i=0; if(!a||!b) return 0;
    while(a[i] && b[i] && a[i]==b[i]) i++;
    return a[i]==b[i];
}
static void trim(char *s) {
    unsigned int a=0, n=tlen(s), b;
    while(s[a]==' ' || s[a]=='\t' || s[a]=='\r') a++;
    b=n; while(b>a && (s[b-1]==' ' || s[b-1]=='\t' || s[b-1]=='\r')) b--;
    if(a) { unsigned int i=0; while(a+i<b) { s[i]=s[a+i]; i++; } b-=a; }
    s[b]=0;
}
static int add_binding(const char *fn, const char *name) {
    unsigned int i;
    if(!fn||!name||!fn[0]||!name[0]||binding_count>=TERM_MAX_COMMANDS) return -1;
    if(tlen(fn)>=TERM_NAME_MAX || tlen(name)>=TERM_NAME_MAX) return -1;
    for(i=0;i<(unsigned int)binding_count;i++) if(teq(bindings[i].name,name)) return -1;
    tcopy(bindings[binding_count].function,fn,TERM_NAME_MAX);
    tcopy(bindings[binding_count].name,name,TERM_NAME_MAX);
    binding_count++; return 0;
}

static int h_echo(int argc,char **argv) {
    char out[TERM_LINE_MAX]; unsigned int p=0; int i;
    for(i=0;i<argc;i++) { unsigned int j=0; if(i && p+1<sizeof(out)) out[p++]=' '; while(argv[i][j] && p+1<sizeof(out)) out[p++]=argv[i][j++]; }
    out[p]=0; bash.echo(out); return 0;
}
static int h_clear(int argc,char **argv) { (void)argc;(void)argv; bash.clear(); return 0; }
static int h_ls(int argc,char **argv) { return bash.ls(argc?argv[0]:"."); }
static int h_cd(int argc,char **argv) { return bash.cd(argc?argv[0]:"/"); }
static int h_pwd(int argc,char **argv) { (void)argc;(void)argv; bash.pwd(); return 0; }
static int h_cat(int argc,char **argv) {
    int i, r=0;
    if(!argc) { print("usage: cat <file>...\n"); return -1; }
    for(i=0;i<argc;i++) if(bash.cat(argv[i])) r=-1;
    return r;
}
static int h_ln(int argc,char **argv) {
    if(argc!=2) { print("usage: ln <target> <link>\n"); return -1; }
    return bash.ln(argv[0],argv[1]);
}
static int h_mkdir(int argc,char **argv) {
    int i, r=0;
    if(!argc) { print("usage: mkdir <directory>...\n"); return -1; }
    for(i=0;i<argc;i++) if(bash.mkdir(argv[i])) r=-1;
    return r;
}
static int h_mode(int argc,char **argv) {
    const char *a=argc?argv[0]:""; int ok=1;
    if(!a[0]) print(video_get_mode()==VIDEO_MODE_GFX?"mode: gfx\n":"mode: text\n");
    else if(teq(a,"text")) ok=video_set_mode(VIDEO_MODE_TEXT);
    else if(teq(a,"gfx")) ok=video_set_mode(VIDEO_MODE_GFX);
    else if(teq(a,"toggle")) ok=video_toggle();
    else print("usage: mode [text|gfx|toggle]\n");
    if(!ok) print("graphics is not available\n");
    return 0;
}
static int h_time(int argc,char **argv) { char t[12]; (void)argc;(void)argv; print(time_now(t,TIME_HH_MM_SS)); print("\n"); return 0; }
static int h_sleep(int argc,char **argv) { int ms=str_to_int(argc?argv[0]:"0"); if(ms<0) { print("usage: sleep <ms>\n"); return -1; } time_sleep((unsigned int)ms); return 0; }
static int h_gfx_test(int argc,char **argv) { (void)argc;(void)argv; gfx_test(); return 0; }
static int h_thread_test(int argc,char **argv) { (void)argc;(void)argv; thread_test(); return 0; }
static int h_bash_test(int argc,char **argv) { (void)argc;(void)argv; bash_test(); return 0; }
static int h_poweroff(int argc,char **argv) { (void)argc;(void)argv; poweroff(); return 1; }
static int h_help(int argc,char **argv) {
    int i; (void)argc;(void)argv;
    print("Commands loaded from command.txt:\n");
    for(i=0;i<binding_count;i++) { print("  "); print(bindings[i].name); print("\n"); }
    print("Always available: poweroff\n");
    return 0;
}

/* Built-ins are resolved here; bash_cmd_* handlers are added by the build. */
static const term_function_t functions[] = {
    {"bash.echo",h_echo}, {"bash.clear",h_clear}, {"bash.ls",h_ls},
    {"bash.cd",h_cd}, {"bash.pwd",h_pwd}, {"bash.cat",h_cat},
    {"bash.ln",h_ln},
    {"bash.mkdir",h_mkdir},
    {"terminal.mode",h_mode}, {"terminal.time",h_time}, {"terminal.sleep",h_sleep},
    {"terminal.gfx_test",h_gfx_test}, {"terminal.thread_test",h_thread_test},
    {"terminal.bash_test",h_bash_test}, {"terminal.poweroff",h_poweroff},
    {"terminal.help",h_help}
};
static terminal_command_handler_t resolve_function(const char *name) {
    unsigned int i;
    for(i=0;i<sizeof(functions)/sizeof(functions[0]);i++)
        if(teq(functions[i].name,name)) return functions[i].handler;
    return terminal_auto_resolve(name);
}
static void config_error(int line_no, const char *what) {
    char num[16];
    print("\n  " TERM_CONFIG_PATH ":"); print(int_to_str(line_no,num,10));
    print(": "); print(what);
    if(config_status==TERM_OK) config_status=TERM_WARN;
}
static void parse_config_line(char *line, int line_no) {
    unsigned int j; char *value;
    trim(line);
    if(!line[0] || line[0]=='#') return;
    for(j=0;line[j] && line[j]!='=';j++);
    if(line[j]!='=') { config_error(line_no,"no '='"); return; }
    line[j]=0; trim(line); value=line+j+1; trim(value);
    if(value[0]=='"') {
        unsigned int n=tlen(value);
        if(n<2 || value[n-1]!='"') { config_error(line_no,"unclosed quote"); return; }
        value[n-1]=0; value++;
    }
    if(!resolve_function(line)) { config_error(line_no,"unknown function"); return; }
    if(add_binding(line,value)) config_error(line_no,"bad or duplicate command name");
}
static void load_command_file(void) {
    char line[TERM_LINE_MAX]; int fd, n, line_no=1, too_long=0; unsigned int pos=0; char chunk[64];
    binding_count=0; config_status=TERM_OK;
    fd=vfs_open(TERM_CONFIG_PATH,FS_O_READ);
    if(fd<0) {
        print("\n  cannot open " TERM_CONFIG_PATH);
        config_status=TERM_ERR;
        return;
    }
    while((n=vfs_read(fd,chunk,(int)sizeof(chunk)))>0) {
        int i;
        for(i=0;i<n;i++) {
            if(chunk[i]=='\n') {
                line[pos]=0;
                if(too_long) config_error(line_no,"line too long"); else parse_config_line(line,line_no);
                pos=0; too_long=0; line_no++;
            }
            else if(pos+1<sizeof(line)) line[pos++]=chunk[i];
            else too_long=1;
        }
    }
    if(too_long) config_error(line_no,"line too long");
    else if(pos) { line[pos]=0; parse_config_line(line,line_no); }
    vfs_close(fd);
    if(n<0) { print("\n  read error: " TERM_CONFIG_PATH); config_status=TERM_ERR; }
    else if(!binding_count) { print("\n  no commands in " TERM_CONFIG_PATH); config_status=TERM_ERR; }
}

int terminal_init(void) {
    load_command_file();
    terminal_initialized=1;
    if(!bash.echo || !bash.clear || !bash.ls || !bash.cat || !bash.cd ||
       !bash.pwd || !bash.input || !bash.ln || !bash.mkdir) {
        bash_ready=0;
        print("\n  bash is not initialized");
        config_status=TERM_ERR;
    } else bash_ready=1;
    if(config_status==TERM_ERR) binding_count=0;   /* остаётся только poweroff */
    if(config_status!=TERM_OK) print("\n");
    return config_status;
}

static int parse_and_run(const char *text) {
    char buf[TERM_LINE_MAX], *argv[TERM_MAX_ARGS]; char name[TERM_NAME_MAX];
    unsigned int i=0,n=0; int argc=0,j; terminal_command_handler_t handler=0;
    tcopy(buf,text,sizeof(buf));
    while(buf[i]==' '||buf[i]=='\t') i++;
    while(buf[i] && buf[i]!=' ' && buf[i]!='\t' && n+1<sizeof(name)) name[n++]=buf[i++];
    name[n]=0; if(!name[0]) return 0;
    while(buf[i] && argc<TERM_MAX_ARGS) {
        while(buf[i]==' '||buf[i]=='\t') i++;
        if(!buf[i]) break;
        if(buf[i]=='"') { i++; argv[argc++]=&buf[i]; while(buf[i] && buf[i]!='"') i++; if(buf[i]) buf[i++]=0; }
        else { argv[argc++]=&buf[i]; while(buf[i] && buf[i]!=' ' && buf[i]!='\t') i++; if(buf[i]) buf[i++]=0; }
    }
    for(j=0;j<binding_count;j++) if(teq(bindings[j].name,name)) { handler=resolve_function(bindings[j].function); break; }
    if(!handler && teq(name,"poweroff")) handler=h_poweroff;   /* есть всегда */
    if(!handler) { print("unknown command: "); print(name); print("\n"); return -1; }
    return handler(argc,argv);
}

/* Programmatic entry point: execute the same commands as the interactive terminal. */
int command(const char *text) {
    if(!terminal_initialized) (void)terminal_init();
    else {
        load_command_file();
        if(!bash_ready || config_status==TERM_ERR) binding_count=0;
    }
    return parse_and_run(text);
}

void INT_TERMINAL(void) {
    char buf[TERM_LINE_MAX], cwd[TERM_LINE_MAX];
    (void)terminal_init();
    if(config_status==TERM_ERR) print("terminal started with errors, only 'poweroff' is available\n");
    while(GET_RUN()) {
        if(config_status!=TERM_ERR && fs_getcwd(cwd,sizeof(cwd))==0) { print(cwd); print(" "); }
        print("$ "); input(buf,sizeof(buf),0);
        if(command(buf)==1) break;
    }
}
