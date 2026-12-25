#include "vfs.h"
#define VFS_USED 1
typedef struct { const vfs_backend_t *ops; void *ctx; int mounted; } backend_slot_t;
typedef struct { int used; const vfs_backend_t *ops; void *ctx; void *handle; } vfd_t;
static backend_slot_t backends[VFS_MAX_BACKENDS];
static vfd_t descriptors[VFS_MAX_FDS];
static int active=-1, privileged=0;
static char client_root[VFS_PATH_MAX]="/";  /* что пользователь видит как "/" */
static char system_root[VFS_PATH_MAX]="/";  /* выше этого каталога выйти нельзя */
static char cwd_path[VFS_PATH_MAX]="/";     /* полный путь от system_root */
static volatile int vfs_lock_word=0;
static void lock_vfs(void){while(__sync_lock_test_and_set(&vfs_lock_word,1)){}}
static void unlock_vfs(void){__sync_lock_release(&vfs_lock_word);}
static unsigned int slen(const char*s){unsigned int n=0;if(s)while(s[n])n++;return n;}
static int scopy(char*d,const char*s,unsigned int cap){unsigned int i=0;if(!d||!s||!cap)return -1;while(s[i]&&i+1<cap){d[i]=s[i];i++;}if(s[i])return -1;d[i]=0;return 0;}
static int seq(const char*a,const char*b){unsigned int i=0;if(!a||!b)return 0;while(a[i]&&b[i]&&a[i]==b[i])i++;return a[i]==b[i];}
/* 1, если path равен root или лежит внутри него. */
static int inside(const char*path,const char*root){unsigned int i=0;if(seq(root,"/"))return 1;while(root[i]){if(path[i]!=root[i])return 0;i++;}return path[i]==0||path[i]=='/';}
static int is_link_name(const char*s){unsigned int n=slen(s);return n>5&&seq(s+n-5,".link");}
/* out = a + "/" + b (без двойного слэша). */
static int join(char out[VFS_PATH_MAX],const char*a,const char*b){unsigned int i=0,j=0;while(a[i]){if(j+1>=VFS_PATH_MAX)return -1;out[j++]=a[i++];}if(j&&out[j-1]!='/'){if(j+1>=VFS_PATH_MAX)return -1;out[j++]='/';}for(i=0;b[i];i++){if(j+1>=VFS_PATH_MAX)return -1;out[j++]=b[i];}out[j]=0;return 0;}
static void parent(char*p){unsigned int n=slen(p);while(n>1&&p[n-1]!='/')n--;if(n>1)n--;p[n]=0;}
/* 0 файл, 1 каталог, 2 прочее, -1 нет такого пути. */
static int node_type(const char*p){vfs_node_info_t i;const vfs_backend_t*o=backends[active].ops;if(!o->stat||o->stat(backends[active].ctx,p,&i))return -1;return i.type;}
/* Проводник в system_root: только "<client_root>/root.link" в корне клиента. */
#define VFS_GATEWAY_NAME "root.link"
static int is_gateway(const char*p){char g[VFS_PATH_MAX];return !join(g,client_root,VFS_GATEWAY_NAME)&&seq(p,g);}
/* Читает первую строку .link-файла без пробелов по краям. */
static int read_link(const char*p,char out[VFS_PATH_MAX]){
 const vfs_backend_t*o=backends[active].ops;void*c=backends[active].ctx,*h=0;char raw[VFS_PATH_MAX];int n,a=0,b=0;
 if(!o->open||!o->read||o->open(c,p,FS_O_READ,&h)<0)return -1;
 n=o->read(c,h,raw,VFS_PATH_MAX-1);if(o->close)o->close(c,h);
 if(n<=0)return -1;
 while(a<n&&(raw[a]==' '||raw[a]=='\t'||raw[a]=='\r'||raw[a]=='\n'))a++;
 b=a;while(b<n&&raw[b]&&raw[b]!='\r'&&raw[b]!='\n')b++;
 if(b==n&&n==VFS_PATH_MAX-1)return -1; /* слишком длинный путь */
 while(b>a&&(raw[b-1]==' '||raw[b-1]=='\t'))b--;
 if(b==a)return -1;
 for(n=0;a<b;a++)out[n++]=raw[a];
 out[n]=0;return 0;
}
/*
 * Превращает путь пользователя в полный путь внутри файловой системы.
 *  "/x"  — от client_root, через ".." выше него выйти нельзя;
 *  "x"   — от текущего каталога, ".." тоже заперт в client_root;
 *          если cwd уже в системной части (через проводник) — в system_root.
 * Проводник: "<client_root>/root.link" — единственная ссылка, чья
 * относительная цель поднимается до system_root.
 * Ссылки "<имя>.link" раскрываются на ходу; "<имя>" тоже находит "<имя>.link".
 * follow_last=0 — не раскрывать ссылку в последнем компоненте.
 * Вызывать под lock_vfs().
 */
static int resolve_path(const char*in,char out[VFS_PATH_MAX],int follow_last){
 char work[VFS_PATH_MAX],cur[VFS_PATH_MAX],floor[VFS_PATH_MAX],part[VFS_PATH_MAX],cand[VFS_PATH_MAX],link[VFS_PATH_MAX],target[VFS_PATH_MAX],next[VFS_PATH_MAX];
 unsigned int pos=0,n;int depth=0,type,last,follow;
 if(!in||active<0||scopy(work,in,sizeof(work)))return -1;
 if(work[0]=='/'&&work[1]=='.'&&work[2]=='s'&&work[3]=='y'&&work[4]=='s'&&(work[5]==0||work[5]=='/')){
  if(!privileged)return -1;
  pos=5;scopy(cur,system_root,sizeof(cur));scopy(floor,system_root,sizeof(floor));
 }else if(work[0]=='/'){scopy(cur,client_root,sizeof(cur));scopy(floor,client_root,sizeof(floor));}
 else{scopy(cur,cwd_path,sizeof(cur));scopy(floor,inside(cwd_path,client_root)?client_root:system_root,sizeof(floor));}
 for(;;){
  while(work[pos]=='/')pos++;
  if(!work[pos])break;
  for(n=0;work[pos]&&work[pos]!='/';)part[n++]=work[pos++];
  part[n]=0;
  while(work[pos]=='/')pos++;
  last=!work[pos];
  if(seq(part,"."))continue;
  if(seq(part,"..")){if(!seq(cur,floor))parent(cur);continue;}
  if(join(cand,cur,part))return -1;
  type=node_type(cand);follow=0;
  if(type==0&&is_link_name(part)){scopy(link,cand,sizeof(link));follow=1;}
  else if(type<0){
   unsigned int len=slen(cand);
   if(len+5<VFS_PATH_MAX){scopy(link,cand,sizeof(link));scopy(link+len,".link",VFS_PATH_MAX-len);if(node_type(link)==0)follow=1;}
   if(!follow&&!last)return -1;
  }
  if(follow&&(!last||follow_last)){
   if(++depth>VFS_LINK_DEPTH||read_link(link,target))return -1;
   if(join(next,target,work+pos))return -1;
   scopy(work,next,sizeof(work));pos=0;
   if(target[0]=='/'){
    scopy(cur,client_root,sizeof(cur));
    scopy(floor,client_root,sizeof(floor));
   }else{
    /* относительный target: от каталога ссылки, floor = client_root;
       проводник root.link — единственное исключение, ему можно до system_root */
    scopy(cur,link,sizeof(cur));
    parent(cur);                 /* каталог самой ссылки */
    scopy(floor,is_gateway(link)?system_root:client_root,sizeof(floor));
   }
   continue;
  }
  if(follow){scopy(cur,link,sizeof(cur));continue;}
  if(!last&&type!=1)return -1;
  scopy(cur,cand,sizeof(cur));
 }
 return scopy(out,cur,VFS_PATH_MAX);
}
int vfs_register(const vfs_backend_t*ops,void*ctx){int i;if(!ops||!ops->name||!ops->mount)return -1;lock_vfs();for(i=0;i<VFS_MAX_BACKENDS;i++)if(backends[i].ops==ops){unlock_vfs();return -1;}for(i=0;i<VFS_MAX_BACKENDS;i++)if(!backends[i].ops){backends[i].ops=ops;backends[i].ctx=ctx;unlock_vfs();return 0;}unlock_vfs();return -1;}
int vfs_mount(const char*name){int i,r=-1;if(!name)return -1;lock_vfs();for(i=0;i<VFS_MAX_BACKENDS;i++)if(backends[i].ops&&seq(backends[i].ops->name,name)){r=backends[i].ops->mount(backends[i].ctx);if(!r){backends[i].mounted=1;active=i;scopy(cwd_path,client_root,sizeof(cwd_path));}break;}unlock_vfs();return r;}
int vfs_set_namespace(const char*croot,const char*sroot){char a[VFS_PATH_MAX],b[VFS_PATH_MAX];if(!croot||!sroot||croot[0]!='/'||sroot[0]!='/')return -1;if(scopy(a,croot,sizeof(a))||scopy(b,sroot,sizeof(b)))return -1;lock_vfs();scopy(client_root,a,sizeof(client_root));scopy(system_root,b,sizeof(system_root));scopy(cwd_path,a,sizeof(cwd_path));unlock_vfs();return 0;}
int vfs_set_privileged(int e){lock_vfs();privileged=e?1:0;unlock_vfs();return 0;}
int vfs_open(const char*p,int flags){char path[VFS_PATH_MAX];int i,fd=-1,r;void*h=0;const vfs_backend_t*o;void*c;lock_vfs();if(resolve_path(p,path,1)){unlock_vfs();return -1;}o=backends[active].ops;c=backends[active].ctx;if(!o->open){unlock_vfs();return -1;}for(i=0;i<VFS_MAX_FDS;i++)if(!descriptors[i].used){fd=i;break;}if(fd<0){unlock_vfs();return -1;}r=o->open(c,path,flags,&h);if(r<0){unlock_vfs();return -1;}descriptors[fd].ops=o;descriptors[fd].ctx=c;descriptors[fd].handle=h;descriptors[fd].used=1;unlock_vfs();return fd;}
int vfs_read(int fd,void*b,int n){int r;if(fd<0||fd>=VFS_MAX_FDS||n<0||(!b&&n))return -1;lock_vfs();if(!descriptors[fd].used||!descriptors[fd].ops->read)r=-1;else r=descriptors[fd].ops->read(descriptors[fd].ctx,descriptors[fd].handle,b,n);unlock_vfs();return r;}
int vfs_write(int fd,const void*b,int n){int r;if(fd<0||fd>=VFS_MAX_FDS||n<0||(!b&&n))return -1;lock_vfs();if(!descriptors[fd].used||!descriptors[fd].ops->write)r=-1;else r=descriptors[fd].ops->write(descriptors[fd].ctx,descriptors[fd].handle,b,n);unlock_vfs();return r;}
int vfs_close(int fd){int r;if(fd<0||fd>=VFS_MAX_FDS)return -1;lock_vfs();if(!descriptors[fd].used)r=-1;else{r=descriptors[fd].ops->close?descriptors[fd].ops->close(descriptors[fd].ctx,descriptors[fd].handle):0;descriptors[fd].used=0;}unlock_vfs();return r;}
static int pathop(int op,const char*p,const char*q,char*out,int max,vfs_node_info_t*info){char a[VFS_PATH_MAX],b[VFS_PATH_MAX];int r=-1,follow=(op!=1&&op!=2); /* delete/rename действуют на саму ссылку */const vfs_backend_t*o;void*c;lock_vfs();if(active<0||resolve_path(p,a,follow))goto done;if(op==2&&resolve_path(q,b,0))goto done;o=backends[active].ops;c=backends[active].ctx;switch(op){case 0:if(o->mkdir)r=o->mkdir(c,a);break;case 1:if(o->remove)r=o->remove(c,a);break;case 2:if(o->rename)r=o->rename(c,a,b);break;case 3:if(o->list)r=o->list(c,a,out,max);break;case 4:if(o->stat)r=o->stat(c,a,info);break;case 5:if(o->sync)r=o->sync(c);break;}done:unlock_vfs();return r;}
int vfs_mkdir(const char*p){return pathop(0,p,0,0,0,0);}
int vfs_delete(const char*p){return pathop(1,p,0,0,0,0);}
int vfs_rename(const char*a,const char*b){return pathop(2,a,b,0,0,0);}
int vfs_list(const char*p,char*out,int n){return pathop(3,p,0,out,n,0);}
int vfs_stat(const char*p,vfs_node_info_t*i){return pathop(4,p,0,0,0,i);}
int vfs_exists(const char*p){vfs_node_info_t i;return vfs_stat(p,&i)==0;}
int vfs_sync(void){return pathop(5,"/",0,0,0,0);}

int vfs_chdir(const char*p){char path[VFS_PATH_MAX];int r=-1;lock_vfs();if(!resolve_path(p,path,1)&&node_type(path)==1)r=scopy(cwd_path,path,sizeof(cwd_path));unlock_vfs();return r;}
/* "/..." внутри client_root, выше него — "src", "src/main" и т.д. */
int vfs_getcwd(char*out,int max){char tmp[VFS_PATH_MAX+4];unsigned int i,j=0;if(!out||max<=0)return -1;lock_vfs();
 if(inside(cwd_path,client_root)){i=seq(client_root,"/")?0:slen(client_root);if(!cwd_path[i])tmp[j++]='/';}
 else{tmp[j++]='s';tmp[j++]='r';tmp[j++]='c';i=seq(cwd_path,"/")?1:0;}
 while(cwd_path[i])tmp[j++]=cwd_path[i++];
 tmp[j]=0;unlock_vfs();return scopy(out,tmp,(unsigned int)max);}
/* Куда указывает .link (сама ссылка не раскрывается). */
int vfs_readlink(const char*p,char*out,int max){char path[VFS_PATH_MAX],target[VFS_PATH_MAX];int r=-1;if(!out||max<=0)return -1;lock_vfs();if(!resolve_path(p,path,0)&&is_link_name(path)&&node_type(path)==0&&!read_link(path,target))r=scopy(out,target,(unsigned int)max);unlock_vfs();return r;}
/*
 * Создаёт ссылку "<linkpath>.link" с первой строкой <target>.
 * linkpath резолвится с follow_last=0, чтобы ссылка создавалась
 * в каталоге, где находится пользователь, а не по цели существующей
 * ссылки с таким именем. Существующая ссылка/файл с таким именем
 * не перезаписывается.
 */
int vfs_symlink(const char *target, const char *linkpath) {
 char dir[VFS_PATH_MAX], base[VFS_PATH_MAX], path[VFS_PATH_MAX];
 const vfs_backend_t *o;
 void *c;
 int fd, n, r = -1;
 unsigned int i, len;

 if (!target || !linkpath || !target[0] || !linkpath[0]) return -1;
 if (active < 0) return -1;
 len = slen(target);
 if (len + 1 >= VFS_PATH_MAX) return -1;   /* плюс '\n' */

 lock_vfs();

 /* Раскрываем путь к ссылке, но не трогаем последний компонент. */
 if (resolve_path(linkpath, path, 0)) goto done;

 /* Отрезаем имя: dir = каталог, base = имя ссылки. */
 scopy(dir, path, sizeof(dir));
 parent(dir);
 i = slen(dir);
 scopy(base, path + (i && dir[i-1] != '/' ? i + 1 : i), sizeof(base));
 if (!base[0]) goto done;

 /* Не даём перезаписать существующий файл/каталог/ссылку. */
 if (node_type(path) >= 0) goto done;
 {
  char with_ext[VFS_PATH_MAX];
  unsigned int bl = slen(base);
  if (bl + 5 >= sizeof(with_ext)) goto done;
  scopy(with_ext, base, sizeof(with_ext));
  scopy(with_ext + bl, ".link", sizeof(with_ext) - bl);
  join(path, dir, with_ext);
 }
 if (node_type(path) >= 0) goto done;   /* такая ссылка уже есть */

 o = backends[active].ops;
 c = backends[active].ctx;
 if (!o->open || !o->write) goto done;

 fd = vfs_open(path, FS_O_READ | FS_O_CREATE | FS_O_TRUNC);
 if (fd < 0) goto done;

 /* Пишем цель одной строкой. */
 n = vfs_write(fd, target, (int)len);
 if (n == (int)len) {
  char nl = '\n';
  if (vfs_write(fd, &nl, 1) == 1) r = 0;
 }
 vfs_close(fd);

 done:
     unlock_vfs();
 return r;
}
