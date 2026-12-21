# Драйверы и системное время

## Назначение

`src/main/system/driver/` содержит низкоуровневые операции ввода-вывода x86, часы, таймер и кооперативные потоки; подпапки `runtime/` предоставляют минимальные функции для freestanding-сборки.

## Ключевые точки входа

- [`driver.h`](../src/main/system/driver/driver.h) — общий заголовок драйверов; `io/io.h` предоставляет `inb`/`outb` и 16-/32-битные варианты.
- [`timer.h`](../src/main/system/driver/timer/timer.h): `INT_TIMER`, `timer_now_ms`, `timer_delay_us`, `timer_deadline_ms`, `timer_expired`.
- [`rtc.h`](../src/main/system/driver/rtc/rtc.h): `rtc_read` заполняет `rtc_time_t` из CMOS.
- [`thread.h`](../src/main/system/driver/thread/thread.h): `INT_THREAD`, `thread_create`, `thread_yield`, `thread_exit`, `thread_kill`.
- `runtime/c/runtime.h` объявляет реализации `memset`, `memcpy`, `memmove`, `memcmp`, необходимые компилятору при freestanding-сборке.

## Формат и контракты

- Таймер калибрует TSC по PIT; `timer_now_ms` возвращает миллисекунды, `timer_delay_us` — busy-wait в микросекундах. RTC возвращает часы, минуты и секунды в диапазонах 0–23 и 0–59; в QEMU часы по умолчанию работают в UTC.
- Планирование кооперативное: поток переключается в точках `thread_yield`, `time_sleep`, ожидания ввода и завершения. Поток без передачи управления блокирует остальные. Максимум — 8 потоков, включая основной с номером 0.
- Драйверный API привязан к x86 и прямому доступу к портам ввода-вывода; это код ядра, а не пользовательский API.

## Сборка и проверка

Из корня репозитория выполните `./build.sh`. Команда `thread-test` демонстрирует совместную работу основного и рабочего потоков; отдельного набора unit-тестов для драйверов нет.
