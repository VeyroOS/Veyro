//
// Общий заголовок драйверов: подключает ВСЕ драйверы сразу.
// Чтобы подключить только один — включайте его локальный файл напрямую,
// например "driver/mouse/mouse.h".
//
#ifndef OS_DRIVER_H
#define OS_DRIVER_H

#include "io/io.h"
#include "ps2/ps2.h"
#include "keyboard/keyboard.h"
#include "mouse/mouse.h"
#include "memory/memory.h"
#include "runtime/c/runtime.h"
#include "timer/timer.h"
#include "rtc/rtc.h"
#include "thread/thread.h"

#endif //OS_DRIVER_H
