# Traffic Light Controller (`XNUCLEO-F103RB`)

STM32CubeIDE project for the **STM32F103RB** (`NUCLEO-F103RB`), implementing a 2-direction traffic light controller with cooperative task scheduling, I2C LCD display, DHT20 temperature/humidity sensing, and 4-button mode control.

## Project Modules

- `Core/Inc/scheduler.h`, `Core/Src/scheduler.c`: Cooperative task scheduler (`10 ms` tick via `TIM2`, supports periodic and one-shot tasks).
- `Core/Inc/software_timer.h`, `Core/Src/software_timer.c`: Software timer array (`MAX_TIMER = 10`) with `setTimer`, `clearTimer`, and `timer_run`.
- `Core/Inc/global.h`, `Core/Src/global.c`: Shared FSM states (`STATUS_AUTO_*`, `STATUS_MAN_*`, `STATUS_SET_*`), independent traffic durations (`red_time`, `amber_time`, `green_time`, `temp_time`), and sensor readings (`temperature`, `humidity`).
- `Core/Inc/fsm_automatic.h`, `Core/Src/fsm_automatic.c`: Automatic 4-phase traffic FSM with 1-second non-negative countdown updates and Button 1 transition to Manual mode from any phase.
- `Core/Inc/fsm_manual.h`, `Core/Src/fsm_manual.c`: Manual 4-phase traffic FSM supporting forward/backward phase stepping and direct return to Automatic mode.
- `Core/Inc/fsm_tuning.h`, `Core/Src/fsm_tuning.c`: Duration-Tuning FSM (`STATUS_SET_RED`, `STATUS_SET_AMBER`, `STATUS_SET_GREEN`) with 2 Hz LED blinking, pending buffer editing, and `red_time == amber_time + green_time` validation (`CONFIG SAVED!` or `INVALID: R!=G+A` + `PC9` alert LED).
- `Core/Inc/button.h`, `Core/Src/button.c`: Debounced 5-input button driver for `BTN_1` (`PA8`/D7), `BTN_2` (`PA9`/D8), `BTN_3` (`PC7`/D9), `BTN_4` (`PB6`/D10), and `BTN_USER` (`PC13`).
- `Core/Inc/traffic_light.h`, `Core/Src/traffic_light.c`: Traffic light GPIO driver controlling 2-bit encoded outputs `TL1_A/B` (`PB3`, `PB5`), `TL2_A/B` (`PB4`, `PB10`), and alert LED `LED_PC9`.
- `Core/Inc/dht20.h`, `Core/Src/dht20.c`: I2C1 DHT20 temperature and humidity sensor driver (`dht20_init`, `dht20_read`).
- `Core/Inc/lcd.h`, `Core/Src/lcd.c`: I2C1 LCD driver (auto-detects PCF8574 addresses including `0x21`) providing boot/notice banners, Automatic countdown view, Manual phase view, Tuning mode view, and periodic refresh (`lcd_update`).
- `Core/Src/main.c`: CubeMX peripheral initialization (`SystemClock_Config`, `MX_GPIO_Init`, `MX_I2C1_Init`, `MX_TIM2_Init`, `MX_USART2_UART_Init`), driver/FSM initialization, scheduler task registration, and `TIM2` interrupt callback.

## 4-Button Operation Guide

| Button | Pin / Header | Automatic Mode | Manual Mode | Setting Mode (`RED` / `AMBER` / `GREEN`) |
| --- | --- | --- | --- | --- |
| **Button 1** (`index 0`) | `PA8` / D7 | Switch to **Manual Mode** (preserving current phase) | Switch to **Tuning Mode** (`SET_RED`) | Cycle `SET_RED` -> `SET_AMBER` -> `SET_GREEN` -> validate `R == A + G` -> **Automatic Mode** |
| **Button 2** (`index 1`) | `PA9` / D8 | — | Next manual phase (`1 -> 2 -> 3 -> 4 -> 1`) | Increment `temp_time` (`1..99`, wraps `99 -> 1`) |
| **Button 3** (`index 2`) | `PC7` / D9 | — | Previous manual phase (`1 -> 4 -> 3 -> 2 -> 1`) | Decrement `temp_time` (`1..99`, wraps `1 -> 99`) |
| **Button 4** (`index 3`) | `PB6` / D10 | — | Return directly to **Automatic Mode** | Save `temp_time` to pending color duration (`pending_red` / `pending_amber` / `pending_green`) |
| **USER** (`index 4`) | `PC13` | — | Return directly to **Automatic Mode** (alias for Button 4) | Save `temp_time` to pending color duration (alias for Button 4) |

Note: When exiting `SET_GREEN` to **Automatic Mode**, the system validates `red_time == amber_time + green_time`. If valid, the new timings are applied (`CONFIG SAVED!`); if invalid, the previous valid timings are preserved, `LED_PC9` turns ON as an error indicator, and `INVALID: R!=G+A` is displayed for `1.5 s`.

## Build and Flash

1. Open or import `traffic_light` in **STM32CubeIDE** (workspace `/home/pam/Documents/school/stm32_workspace/XNUCLEO-F103RB`).
2. Select the `Debug` configuration (`STM32F103RBTx` / `STM32F103xB`, linker script `STM32F103RBTX_FLASH.ld`) and build the project (**Project -> Build Project**, or regenerate/build `Debug/traffic_light.elf` via STM32CubeIDE managed make).
3. Connect the `NUCLEO-F103RB` board over USB (ST-LINK) and run **Run -> Debug** or **Run -> Run** in STM32CubeIDE to flash `Debug/traffic_light.elf` to the microcontroller.
