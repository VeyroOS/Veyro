#ifndef FS_INTERNAL_H
#define FS_INTERNAL_H
#include "fs.h"
#define SECTOR_SIZE 512
#define FD_MAX 16
#define FAT_EOC 0x0FFFFFF8u
#define FAT_MASK 0x0FFFFFFFu
#define ATTR_DIR 0x10
#define ATTR_VOLUME 0x08
#define ATTR_LFN 0x0F
typedef struct __attribute__((packed)) {
    unsigned char name[11], attr, ntres, crt_time_tenth;
    unsigned short crt_time, crt_date, acc_date, cluster_hi;
    unsigned short wrt_time, wrt_date, cluster_lo;
    unsigned int size;
} dirent_t;
typedef struct {
    int used, flags;
    unsigned int first, size, pos, parent_lba;
    unsigned short entry_off;
    unsigned char attr;
} fd_t;
extern fs_block_read_fn dev_read;
extern fs_block_write_fn dev_write;
extern void *dev_ctx;
extern unsigned int part_lba, fat_lba, data_lba, total_sectors, fat_sectors;
extern unsigned int root_cluster, cluster_count, sectors_per_cluster;
extern int mounted;
extern fd_t fds[FD_MAX];
extern unsigned char secbuf[SECTOR_SIZE];
void *fs_memcpy(void *dst, const void *src, unsigned int n);
void *fs_memset(void *dst, int value, unsigned int n);
int fs_memcmp(const void *a, const void *b, unsigned int n);
const char *fs_strchr(const char *s, int c);
unsigned short rd16(const unsigned char *p);
unsigned int rd32(const unsigned char *p);
void wr16(unsigned char *p,unsigned short v);
void wr32(unsigned char *p,unsigned int v);
int rdsec(unsigned int lba, unsigned char *b);
int wrsec(unsigned int lba, const unsigned char *b);
unsigned int cl_lba(unsigned int c);
int valid_cluster(unsigned int c);
int fat_get(unsigned int c,unsigned int *v);
int fat_set(unsigned int c,unsigned int v);
int next_cluster(unsigned int c,unsigned int *n);
unsigned int alloc_cluster(void);
void free_chain(unsigned int c);
int cluster_sector(unsigned int first,unsigned int index,unsigned int *lba);
int name83(const char *s,unsigned char out[11]);
int dir_find(unsigned int dir,const unsigned char nm[11],dirent_t *e,unsigned int *elba,unsigned short *eoff);
int resolve(const char *path,dirent_t *e,unsigned int *parent,unsigned int *elba,unsigned short *eoff,unsigned char want_parent);
int dir_slot(unsigned int dir,unsigned int *lba,unsigned short *off);
int put_entry(unsigned int dir,const dirent_t *e,unsigned int *l,unsigned short *o);
unsigned int ent_cluster(const dirent_t *e);
void set_ent_cluster(dirent_t *e,unsigned int c);
int erase_entry(unsigned int l,unsigned short o);
int parent_of(const char *path,unsigned int *parent,unsigned char nm[11]);
const char *skip_slash(const char *p);
#endif
