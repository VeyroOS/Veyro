#include "vfs.h"
#define VFS_USED 1
typedef struct { const vfs_backend_t *ops; void *ctx; int mounted; } backend_slot_t;
typedef struct { int used; const vfs_backend_t *ops; void *ctx; void *handle; } vfd_t;
static backend_slot_t backends[VFS_MAX_BACKENDS];
static vfd_t descriptors[VFS_MAX_FDS];
static int active=-1, privileged=0;
static char client_root[VFS_PATH_MAX]="/";
static char system_root[VFS_PATH_MAX]="/";
static volatile int vfs_lock_word=0;
static void lock_vfs(void){while(__sync_lock_test_and_set(&vfs_lock_word,1)){}}
static void unlock_vfs(void){__sync_lock_release(&vfs_lock_word);}
static unsigned int slen(const char*s){unsigned int n=0;if(s)while(s[n])n++;return n;}
static int scopy(char*d,const char*s,unsigned int cap){unsigned int i=0;if(!d||!s||!cap)return -1;while(s[i]&&i+1<cap){d[i]=s[i];i++;}if(s[i])return -1;d[i]=0;return 0;}
static int seq(const char*a,const char*b){unsigned int i=0;if(!a||!b)return 0;while(a[i]&&b[i]&&a[i]==b[i])i++;return a[i]==b[i];}
static int starts(const char*p,const char*prefix){unsigned int n=slen(prefix),i;if(!n)return 0;for(i=0;i<n;i++)if(p[i]!=prefix[i])return 0;return p[n]==0||p[n]=='/';}
static int resolve_path(const char *in,char out[VFS_PATH_MAX]){
 char tmp[VFS_PATH_MAX];unsigned int i=0,j=0,k=0;
 if(!in||in[0]!='/')return -1;
 if(starts(in,"/.sys")){const char *tail=in+5;unsigned int rlen=slen(system_root),tlen=slen(tail),q;if(!privileged)return -1;if(!tlen)return scopy(out,system_root,VFS_PATH_MAX);if(seq(system_root,"/"))return scopy(out,tail,VFS_PATH_MAX);if(rlen+tlen+1>=VFS_PATH_MAX)return -1;for(q=0;q<rlen;q++)out[q]=system_root[q];if(tail[0]!='/')out[q++]='/';for(;*tail;tail++)out[q++]=*tail;out[q]=0;return 0;}
 while(in[i]&&i+1<VFS_PATH_MAX){tmp[i]=in[i];i++;}if(in[i])return -1;tmp[i]=0;
 if(seq(client_root,"/"))return scopy(out,tmp,VFS_PATH_MAX);
 if(tmp[0]!='/')return -1;
 j=slen(client_root);while(tmp[k]=='/')k++;
 if(j+k+2>=VFS_PATH_MAX)return -1;
 for(i=0;i<j;i++)out[i]=client_root[i];
 if(j>1&&out[j-1]=='/')j--;
 if(k&&j>0)out[j++]='/';
 while(tmp[k])out[j++]=tmp[k++];
 out[j]=0;return 0;
}
int vfs_register(const vfs_backend_t*ops,void*ctx){int i;if(!ops||!ops->name||!ops->mount)return -1;lock_vfs();for(i=0;i<VFS_MAX_BACKENDS;i++)if(backends[i].ops==ops){unlock_vfs();return -1;}for(i=0;i<VFS_MAX_BACKENDS;i++)if(!backends[i].ops){backends[i].ops=ops;backends[i].ctx=ctx;unlock_vfs();return 0;}unlock_vfs();return -1;}
int vfs_mount(const char*name){int i,r=-1;if(!name)return -1;lock_vfs();for(i=0;i<VFS_MAX_BACKENDS;i++)if(backends[i].ops&&seq(backends[i].ops->name,name)){r=backends[i].ops->mount(backends[i].ctx);if(!r){backends[i].mounted=1;active=i;}break;}unlock_vfs();return r;}
int vfs_set_namespace(const char*croot,const char*sroot){char a[VFS_PATH_MAX],b[VFS_PATH_MAX];if(!croot||!sroot||croot[0]!='/'||sroot[0]!='/')return -1;if(scopy(a,croot,sizeof(a))||scopy(b,sroot,sizeof(b)))return -1;lock_vfs();scopy(client_root,a,sizeof(client_root));scopy(system_root,b,sizeof(system_root));unlock_vfs();return 0;}
int vfs_set_privileged(int e){lock_vfs();privileged=e?1:0;unlock_vfs();return 0;}
int vfs_open(const char*p,int flags){char path[VFS_PATH_MAX];int i,fd=-1,r;void*h=0;const vfs_backend_t*o;void*c;if(resolve_path(p,path))return -1;lock_vfs();if(active<0){unlock_vfs();return -1;}o=backends[active].ops;c=backends[active].ctx;if(!o->open){unlock_vfs();return -1;}for(i=0;i<VFS_MAX_FDS;i++)if(!descriptors[i].used){fd=i;break;}if(fd<0){unlock_vfs();return -1;}r=o->open(c,path,flags,&h);if(r<0){unlock_vfs();return -1;}descriptors[fd].ops=o;descriptors[fd].ctx=c;descriptors[fd].handle=h;descriptors[fd].used=1;unlock_vfs();return fd;}
int vfs_read(int fd,void*b,int n){int r;if(fd<0||fd>=VFS_MAX_FDS||n<0||(!b&&n))return -1;lock_vfs();if(!descriptors[fd].used||!descriptors[fd].ops->read)r=-1;else r=descriptors[fd].ops->read(descriptors[fd].ctx,descriptors[fd].handle,b,n);unlock_vfs();return r;}
int vfs_write(int fd,const void*b,int n){int r;if(fd<0||fd>=VFS_MAX_FDS||n<0||(!b&&n))return -1;lock_vfs();if(!descriptors[fd].used||!descriptors[fd].ops->write)r=-1;else r=descriptors[fd].ops->write(descriptors[fd].ctx,descriptors[fd].handle,b,n);unlock_vfs();return r;}
int vfs_close(int fd){int r;if(fd<0||fd>=VFS_MAX_FDS)return -1;lock_vfs();if(!descriptors[fd].used)r=-1;else{r=descriptors[fd].ops->close?descriptors[fd].ops->close(descriptors[fd].ctx,descriptors[fd].handle):0;descriptors[fd].used=0;}unlock_vfs();return r;}
static int pathop(int op,const char*p,const char*q,char*out,int max,vfs_node_info_t*info){char a[VFS_PATH_MAX],b[VFS_PATH_MAX];int r=-1;const vfs_backend_t*o;void*c;if(resolve_path(p,a))return -1;if(op==2&&resolve_path(q,b))return -1;lock_vfs();if(active<0)goto done;o=backends[active].ops;c=backends[active].ctx;switch(op){case 0:if(o->mkdir)r=o->mkdir(c,a);break;case 1:if(o->remove)r=o->remove(c,a);break;case 2:if(o->rename)r=o->rename(c,a,b);break;case 3:if(o->list)r=o->list(c,a,out,max);break;case 4:if(o->stat)r=o->stat(c,a,info);break;case 5:if(o->sync)r=o->sync(c);break;}done:unlock_vfs();return r;}
int vfs_mkdir(const char*p){return pathop(0,p,0,0,0,0);}
int vfs_delete(const char*p){return pathop(1,p,0,0,0,0);}
int vfs_rename(const char*a,const char*b){return pathop(2,a,b,0,0,0);}
int vfs_list(const char*p,char*out,int n){return pathop(3,p,0,out,n,0);}
int vfs_stat(const char*p,vfs_node_info_t*i){return pathop(4,p,0,0,0,i);}
int vfs_exists(const char*p){vfs_node_info_t i;return vfs_stat(p,&i)==0;}
int vfs_sync(void){return pathop(5,"/",0,0,0,0);}
