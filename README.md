# Affirmations rover

The firmware drives a Nucleo-L476RG rover until a hand stays inside a measured distance band. It then stops, waves a servo, shows a speaking face, and plays one affirmation.

The target is an STM32L476RG. This repository is an STM32CubeIDE project. `Drivers/` is not in git.

## What the rover does

On boot, `rover_init` starts Cruise. Both motors run at 99 percent.

`main` polls the VL53L1X at address `0x29`. A reading under 80 mm is dropped. Every other reading is printed on USART2 and passed to `rover_on_sample`. That function drops a sample that arrives sooner than 50 ms after the previous one.

Five samples in a row from 235 mm to 520 mm, including both ends, leave Cruise. The distance limits are `STOP_NEAR_MM` and `STOP_FAR_MM` in `Core/Inc/band.h`.

1. Cruise. Both motors run at 99 percent. Five in-band samples enter Speak.
2. Speak. The motors stop. The OLED shows the speaking face. The servo waves once. `affirmation_pick` chooses one of tracks 1 through 5. Only Cruise can start a clip.
3. Occupied. The clip has ended and the hand is still in the band. The rover stays stopped until the hand leaves.
4. Clearing. The band must stay empty for 500 ms. The rover then returns to Cruise. A hand that returns during those 500 ms sends the rover back to Occupied.

`audio_is_busy` is true while PB5 is low. It stays true for 3 seconds after `audio_play_track` when PB5 is high. Speak waits until busy is false, then moves to Occupied or Clearing.

```mermaid
stateDiagram-v2
    [*] --> Cruise
    Cruise --> Speak: Five samples stay in the band
    Speak --> Occupied: Clip ends and the hand is still in the band
    Speak --> Clearing: Clip ends and the hand has left
    Occupied --> Clearing: Hand leaves the band
    Clearing --> Occupied: Hand returns
    Clearing --> Cruise: Band stays clear for 500 ms
```

## Hardware

The CPU clock is 80 MHz. HSI is 16 MHz, PLLM is 1, PLLN is 10, and PLLR divides by 2. Both APB prescalers are 1, so TIM1 and TIM3 see 80 MHz. `main` calls `SystemClock_Config`. It does not call `clock_init_80mhz` in `Core/Src/clock.c`.

USART2 transmit on PA2 is the debug console, at 115200 baud. The USART2 receiver is not enabled.

- NUCLEO-L476RG
- Hiwonder chassis and four TT motors
- TB6612 motor driver
- SG92R servo
- VL53L1X in distance mode 2 (long range)
- 128 by 64 OLED at I2C address `0x3D`
- DFPlayer Mini
- Adafruit 1313 speaker on the DFPlayer speaker pins
- microSD card

Do not power the DFPlayer Mini from the 3.3 V pin. Connect the speaker to the DFPlayer speaker pins, not to a Nucleo pin.

## Pins

| Signal | Pin | Peripheral |
| --- | --- | --- |
| Right speed | PA6 | TIM3 channel 1, 20 kHz |
| Right direction | PB3, PB4 | GPIO |
| Left speed | PA7 | TIM3 channel 2, 20 kHz |
| Left direction | PB10, PC7 | GPIO |
| Driver standby | PB6 | GPIO, driven high in `motor_init` |
| Servo | PA8 | TIM1 channel 1, 50 Hz |
| DFPlayer data | PA9 | USART1 TX, 9600 baud |
| DFPlayer BUSY | PB5 | GPIO input with pull-up. Low means a clip is playing |
| I2C SCL | PB8 | I2C1 |
| I2C SDA | PB9 | I2C1 |
| Console TX | PA2 | USART2, 115200 baud, transmit only |

`TIM3` uses prescaler 0 and auto-reload 3999. `TIM1` uses prescaler 79 and auto-reload 19999, so each tick is 1 µs. `servo_start_wave` starts at 1000 µs and adds 10 µs on each timer update until 2000 µs.

The two right motors share one TB6612 channel. The two left motors share the other. A positive percent drives that side forward. `drive_set_speed` takes a left percent and a right percent. Each value is from -100 to 100.

The firmware transmits on USART1. It does not enable the USART1 receiver.

## How the firmware is split

| File | Role |
| --- | --- |
| `Core/Src/main.c` | Clock, bring-up, and the ranging loop |
| `Core/Src/clock.c` | Unused. `main` does not call it |
| `Core/Src/rover.c` | Cruise, Speak, Occupied, and Clearing |
| `Core/Src/motor.c` | TB6612 PWM and direction |
| `Core/Src/servo.c` | Servo pulse and the one-shot wave |
| `Core/Src/tof.c` | VL53L1X init and distance mode 2 |
| `Core/Src/oled.c` | Resting face and speaking face |
| `Core/Src/audio.c` | DFPlayer command frames and BUSY |
| `Core/Src/affirmations.c` | Spoken lines. The table has 12 rows. The picker uses the first 5 |
| `Core/Inc/band.h` | Distance band and the 50 ms sample gap |

## Build and flash

Install STM32CubeIDE and the pack STM32Cube FW_L4 V1.18.2. The pack name is `ProjectManager.FirmwarePackage` in `affirmations-rover.ioc`.

Do not run Generate Code. The includes in `Core/Src/main.c` sit outside the USER CODE markers. The `while` loop is not inside the marker pair CubeIDE writes. Generate Code would replace that custom code.

`Drivers/` is not in git. The `.ioc` enables no middleware, so there is no `Middlewares/` tree. Copy `Drivers` from the installed STM32Cube FW_L4 V1.18.2 pack into this project. The Debug build includes `Drivers/STM32L4xx_HAL_Driver`, `Drivers/BSP/STM32L4xx_Nucleo`, and `Drivers/CMSIS`.

1. Open this project in STM32CubeIDE.
2. Copy that `Drivers` tree in if the folder is missing.
3. Build the Debug configuration and flash the Nucleo.

Leave `Drivers/` and `Debug/` untracked.

## Put the clips on the card

`affirmation_pick` selects one of the first five rows. Those rows are tracks 1 through 5. The files in this repo are `Audio/0001.mp3` through `Audio/0005.mp3`.

Copy those five files onto the microSD card as `mp3/0001.mp3` through `mp3/0005.mp3`. The DFPlayer plays a track number from that folder.

## Authors

[Luis Woo](https://github.com/LuWo0) and [Andres Benitez](https://github.com/Andresben).
