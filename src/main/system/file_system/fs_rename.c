#include "fs_internal.h"

int fs_rename(const char *oldp,const char *newp){
    dirent_t e;unsigned int oldpar,oldl,newpar,newl;unsigned short oldo,newo;unsigned char nm[11];
    if(resolve(oldp,&e,&oldpar,&oldl,&oldo,0)!=1||parent_of(newp,&newpar,nm)!=0)return -1;
    if(dir_find(newpar,nm,0,0,0)!=0)return -1;
    fs_memcpy(e.name,nm,11);
    if(put_entry(newpar,&e,&newl,&newo)!=0)return -1;
    /* При переносе каталога обновляем его запись "..". */
    if((e.attr&ATTR_DIR) && oldpar!=newpar) {
        unsigned int child=ent_cluster(&e);
        if(!valid_cluster(child) || rdsec(cl_lba(child),secbuf)!=0) {
            erase_entry(newl,newo); return -1;
        }
        dirent_t *dotdot=(dirent_t*)(void*)(secbuf+32);
        if(dotdot->name[0]!='.' || dotdot->name[1]!='.') {
            erase_entry(newl,newo); return -1;
        }
        set_ent_cluster(dotdot,newpar);
        if(wrsec(cl_lba(child),secbuf)!=0) {
            erase_entry(newl,newo); return -1;
        }
    }
    return erase_entry(oldl,oldo);
}
