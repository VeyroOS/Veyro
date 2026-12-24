#include "fs_internal.h"
int fs_sync(void) { return mounted ? 0 : -1; }
