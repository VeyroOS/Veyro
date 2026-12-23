#include "fs_internal.h"

int fs_close(int fd){if(fd<0||fd>=FD_MAX||!fds[fd].used)return -1;fds[fd].used=0;return 0;}
