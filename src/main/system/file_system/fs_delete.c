#include "fs_internal.h"

int fs_delete(const char *path){
    dirent_t e;unsigned int par,l;unsigned short o;
    if(resolve(path,&e,&par,&l,&o,0)!=1)return -1;
    unsigned int c=ent_cluster(&e);
    if(e.attr&ATTR_DIR){
        char list[2];int n=fs_list(path,list,sizeof(list));if(n<0||n>0)return -1;
    }
    if(erase_entry(l,o)!=0)return -1;if(c)free_chain(c);return 0;
}
