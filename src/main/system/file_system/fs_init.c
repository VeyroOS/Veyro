#include "fs_internal.h"

int fs_init(void) {
    unsigned int bpb=0;
    mounted=0;
    if (!dev_read || !dev_write) return -1;
    /* Try a superfloppy BPB first, then the first MBR partition. */
    if (dev_read(0,secbuf,dev_ctx)!=0) return -1;
    if (secbuf[510]!=0x55 || secbuf[511]!=0xAA) return -1;
    if (rd16(secbuf+11)!=512) {
        unsigned int p=rd32(secbuf+454);
        if (!p || dev_read(p,secbuf,dev_ctx)!=0) return -1;
        if (secbuf[510]!=0x55 || secbuf[511]!=0xAA || rd16(secbuf+11)!=512) return -1;
        bpb=p;
    }
    part_lba=bpb;
    unsigned int spc=secbuf[13], reserved=rd16(secbuf+14), fats=secbuf[16];
    unsigned int fatsz=rd32(secbuf+36), total=rd16(secbuf+19);
    if (!total) total=rd32(secbuf+32);
    unsigned int root=rd32(secbuf+44);
    if (!spc || (spc&(spc-1)) || !reserved || !fats || !fatsz || root<2 || !total) return -1;
    unsigned int data_rel=reserved+fats*fatsz;
    if (data_rel>=total) return -1;
    unsigned int clusters=(total-data_rel)/spc;
    if (clusters<65525 || clusters>0x0FFFFFF5u) return -1; /* insist on FAT32 */
    sectors_per_cluster=spc; fat_sectors=fatsz; total_sectors=total;
    root_cluster=root; cluster_count=clusters;
    fat_lba=part_lba+reserved; data_lba=part_lba+data_rel;
    if (rdsec(fat_lba,secbuf)!=0) return -1;
    for (int i=0;i<FD_MAX;i++) fds[i].used=0;
    mounted=1; return 0;
}
