#ifndef VEYRO_EXT2_H
#define VEYRO_EXT2_H
#include "../fs.h"
typedef struct { fs_block_read_fn read; fs_block_write_fn write; void *ctx; unsigned int part_lba; } ext2_device_t;
int ext2_mount(ext2_device_t *dev);
int ext2_read_path(ext2_device_t *dev,const char *path,unsigned int offset,void *buf,unsigned int size,unsigned int *read_count);
int ext2_stat_path(ext2_device_t *dev,const char *path,unsigned int *size,unsigned int *inode,unsigned char *type);
int ext2_list_path(ext2_device_t *dev,const char *path,char *out,int max);
int ext2_sync(ext2_device_t *dev);
#endif
