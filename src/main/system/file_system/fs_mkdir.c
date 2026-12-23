#include "fs_internal.h"

int fs_mkdir(const char *path){
    unsigned int par,l;unsigned short o;unsigned char nm[11];if(parent_of(path,&par,nm)!=0)return -1;
    dirent_t old;if(dir_find(par,nm,&old,0,0)!=0)return -1;
    unsigned int c=alloc_cluster();if(!c)return -1;
    unsigned char b[512]={0};dirent_t *dot=(dirent_t*)b,*dd=(dirent_t*)(b+32);
    fs_memset(dot->name,' ',11);dot->name[0]='.';dot->attr=ATTR_DIR;set_ent_cluster(dot,c);
    fs_memset(dd->name,' ',11);dd->name[0]='.';dd->name[1]='.';dd->attr=ATTR_DIR;set_ent_cluster(dd,par);
    if(wrsec(cl_lba(c),b)!=0){fat_set(c,0);return -1;}
    dirent_t e;fs_memset(&e,0,sizeof(e));fs_memcpy(e.name,nm,11);e.attr=ATTR_DIR;set_ent_cluster(&e,c);
    if(put_entry(par,&e,&l,&o)!=0){fat_set(c,0);return -1;}return 0;
}
