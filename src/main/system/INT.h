//
// Created by yt6441 on 14.12.2026.
//

#ifndef OS_INT_KERNEL_H
#define OS_INT_KERNEL_H
#include <stdint.h>
#include "../../CONFIGURATION.h"
#ifdef __cplusplus
extern "C" {
#endif
void INT_KERNEL(uint32_t multiboot_addr);

#if (!DEFAULT_VIDEO_MODE)
    void DESKTOP_INT_DYN(void);
#endif

#ifdef __cplusplus
}
#endif
#endif //OS_INT_KERNEL_H
