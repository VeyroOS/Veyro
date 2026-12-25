#ifndef VEYRO_VFS_H
#define VEYRO_VFS_H
#include "../fs.h"
#define VFS_MAX_BACKENDS 4
#define VFS_MAX_FDS 32
#define VFS_PATH_MAX 256
#define VFS_LINK_DEPTH 8
typedef struct vfs_node_info { unsigned int size; unsigned int inode; unsigned char type; unsigned char attributes; } vfs_node_info_t;
typedef struct vfs_backend {
 const char *name;
 int (*mount)(void *ctx);
 int (*open)(void *ctx,const char *path,int flags,void **handle);
 int (*read)(void *ctx,void *handle,void *buf,int size);
 int (*write)(void *ctx,void *handle,const void *buf,int size);
 int (*close)(void *ctx,void *handle);
 int (*mkdir)(void *ctx,const char *path);
 int (*remove)(void *ctx,const char *path);
 int (*rename)(void *ctx,const char *oldp,const char *newp);
 int (*list)(void *ctx,const char *path,char *out,int max);
 int (*stat)(void *ctx,const char *path,vfs_node_info_t *info);
 int (*sync)(void *ctx);
} vfs_backend_t;
int vfs_register(const vfs_backend_t *ops,void *ctx);
int vfs_mount(const char *backend);
int vfs_set_namespace(const char *client_root,const char *system_root);
int vfs_set_privileged(int enabled);
int vfs_open(const char *path,int flags);
int vfs_read(int fd,void *buf,int size);
int vfs_write(int fd,const void *buf,int size);
int vfs_close(int fd);
int vfs_mkdir(const char *path);
int vfs_delete(const char *path);
int vfs_rename(const char *oldp,const char *newp);
int vfs_list(const char *path,char *out,int max);
int vfs_stat(const char *path,vfs_node_info_t *info);
int vfs_exists(const char *path);
int vfs_sync(void);
int vfs_chdir(const char *path);
int vfs_getcwd(char *out,int max);
int vfs_readlink(const char *path,char *out,int max);
int vfs_symlink(const char *target, const char *linkpath);

#endif
