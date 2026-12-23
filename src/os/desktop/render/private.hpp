//
// Created by yt6441 on 23.12.2026.
//

#ifndef OS_PRIVATE_HPP
#define OS_PRIVATE_HPP
#include "../desktop.hpp"
extern "C" {
#include  "../../../main/system/screen/draw/draw.h"
}
#define Z_WALLPAPER 0
#define Z_BAR       10

void create_layers();

#endif //OS_PRIVATE_HPP
