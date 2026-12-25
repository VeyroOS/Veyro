//
// Created by yt6441 on 14.12.2026.
//

#ifndef OS_ALL_H
#define OS_ALL_H

#include <stdint.h>
#include "../CONFIGURATION.h"

// Оборачиваем все C-заголовки в extern "C" для совместимости с C++
#ifdef __cplusplus
extern "C" {
#endif

#include "lang/c/lang.h"
#include "lang/c/private.h"
#include "system/system.h"
#include "system/private.h"
#include "system/driver/driver.h"
#include "system/terminal/terminal.h"
#include "../os/bin/terminal/input.h"
#include "../os/bin/bash/bash.h"
#include "system/screen/screen.h"
#include "../kernel.h"
#include "system/screen/private.h"
#include "system/screen/draw/draw.h"
#include "system/screen/fonts/font.h"
#include "../os/desktop/render/render_c.h"
#include "system/file_system/fs.h"

#ifdef __cplusplus
}
#endif

// C++ заголовки подключаем строго ПОСЛЕ закрытия extern "C"
#ifdef __cplusplus
#include "../os/desktop/desktop.hpp"
#endif

#endif //OS_ALL_H
