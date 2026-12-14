# Wire the chassis and finish the open bench work

The status date is Tue Dec 8. The Hiwonder chassis is here. The four TT motors came with it. Nothing in this record shows the motors wired. The rover has not driven. `Core/Src/servo.c` and `Core/Src/motor.c` are in the tree, and `main` calls both. `Core/Src/clock.c` is in the tree, and `main` does not call it. On Dec 1 the DFPlayer Mini played `mp3/0001.mp3`. The OLED showed `HI` the same day.

`P3_Spec.md` is still only a title. Use the P3 proposal for the hardware plan. That file is not in this repository.

## Parts on the bench

- Hiwonder chassis
- Four TT motors
- Two Nucleo boards
- VL53L1X
- OLED
- STEMMA cables
- TB6612
- SG92R
- microSD card
- Adafruit 1313, 8 Ω, 1 W
- DFPlayer Mini, DFRobot DFR0299, Mouser 426-DFR0299
- 1000 µF capacitors, KEMET ESH108M016AH2AA, 16 V, 105 °C, radial
- AA holder
- USB power bank

Use the AA holder, the USB power bank, or both for power.

## Follow these firmware limits

- Do not change the pin map.
- Do not change the function API.

1. Build one CubeIDE project.
2. Keep `SystemClock_Config` in `main.c`. Do not call `clock_init_80mhz`.
3. Keep `printf` on PA2 and on PA3.
4. Write the timers with registers.
5. Do not time the sample period with a delay loop.
6. Do not time the SG92R with a delay loop.

## What the firmware does on Dec 8

`SystemClock_Config` is the clock. HSI is 16 MHz. PLLM is 1. PLLN is 10. PLLR divides by 2. The CPU clock is 80 MHz. Both APB prescalers are 1, so TIM1 and TIM3 see 80 MHz. `HAL_RCC_ClockConfig` writes `SystemCoreClock` and reprograms SysTick.

`clock_init_80mhz` also reaches 80 MHz, with PLLM 2 and PLLN 20. It does not write `SystemCoreClock`. `SystemCoreClock` starts at 4,000,000 in `system_stm32l4xx.c`. Booting through `clock_init_80mhz` instead of `SystemClock_Config` makes `HAL_Delay` run 20 times too fast. Leave `clock.c` out of `main`.

After `MX_GPIO_Init`, `main` calls these functions in this order.

1. `console_init`
2. `i2c_init`, `oled_init`, and `oled_show_rest`
3. `audio_init`
4. `tof_init` and `i2c_scan`
5. `motor_init`, `servo_init`, and `rover_init`

`rover_init` drives both sides at 100 percent. The loop prints millimeters and calls `rover_on_sample`. Five samples from 235 mm to 520 mm print `trigger`, stop the motors, show the speaking face, run `servo_start_wave` once, and play one affirmation track chosen at random from the 5 rows on the card. The clip must finish, the hand must leave the band, and the band must stay clear for 500 ms before the rover drives again. A second hand during the clip does not play another track. There is no `motor.h` and no `servo.h`. The drive and servo prototypes are in `rover.c`. The hardware run of this path is not recorded.

### Driver pins

Right motors share MOTA. Left motors share MOTB. A positive percent is forward.

| Signal | Nucleo pin | Header | Breadboard row |
| --- | --- | --- | --- |
| PWMA, right speed, `TIM3->CCR1` | PA6 | D12 | a10 |
| AIN1 | PB3 | D3 | a8 |
| AIN2 | PB4 | D5 | a9 |
| PWMB, left speed, `TIM3->CCR2` | PA7 | D11 | a4 |
| BIN1 | PB10 | D6 | a6 |
| BIN2 | PC7 | D9 | a5 |
| STBY | PB6 | D10 | a7 |

Take the 3.3 V jumpers off a4, a5, a6, a7, a8, a9, and a10 before these Nucleo pins land on those rows. Right motor leads use j7, j8, h7, and h8. Left motor leads use j3, j4, h3, and h4. Leave those motor rows empty until the meter check is recorded.

`drive_set_speed` takes a left percent and a right percent. Each value is from -100 to 100. The duty is the absolute value times 4000, divided by 100. A positive percent sets that side's IN1 high and IN2 low. A negative percent swaps those two pins. Zero clears both pins and writes 0 to the compare register. `drive_stop` calls `drive_set_speed(0, 0)`. Each call prints `left` and `right` on USART2. `LEFT_SCALE` and `RIGHT_SCALE` are not in the tree.

`motor_init` writes 0 to both compare registers, then drives PB6 high. Keep the 10 kΩ pulldown from PB6 to ground. `PSC` is 0 and `ARR` is 3999, which is 20 kHz from the 80 MHz clock.

`servo_init` drives PA8, header D7, on TIM1 channel 1, alternate function 1. `PSC` is 79 and `ARR` is 19999. The tick is 1 µs and the period is 50 Hz. The first pulse is 1500 µs. `servo_set_pulse_us` clamps to 1000 through 2000. `servo_start_wave` steps from 1000 µs to 2000 µs in steps of 10 µs, one step every 20 ms, then clears the TIM1 update interrupt.

No record shows the multimeter check. No record shows the horn moving.

## Luis works on one Nucleo

The open boxes are the remaining sensor work.

### Open the I2C chain

| Signal | Nucleo pin | Header |
| --- | --- | --- |
| SCL | PB8 | D15 |
| SDA | PB9 | D14 |

- [x] Scan the bus.
- [x] Require address `0x29` from the VL53L1X.
- [x] Require address `0x3D` from the OLED.

The STEMMA boards already have pull-ups. Do not add pull-up resistors. The OLED answers at `0x3D` because SA0 is high.

### Read the VL53L1X

- [x] Wrap the ST VL53L1X ultra lite driver.
- [x] Print millimeters on USART2.
- [x] Turn long range on.
- [x] Move a hand toward the VL53L1X.
- [x] Confirm that the millimeters change.

### Show a line on the OLED

- [x] Call `oled_show_line` with one short string. The panel showed `HI` on Dec 1.
- [x] Draw the resting face in `oled_show_rest`. `main` calls it.
- [ ] Confirm the resting face on the panel.
- [ ] Show a speaking face while a clip plays.
- [x] Keep each spoken sentence in the mp3 file. The OLED does not print the sentence.

### Lock the tape-measure band

- [x] Record 20, 40, 60, 80, and 100 cm in `band.h`.
- [x] Ignore a reading under 80 mm. A hand against the VL53L1X left USART2 quiet on Dec 3.
- [x] Require 5 samples in a row before a trigger. The fifth in-band reading prints `trigger`.
- [x] Space those samples 50 ms apart. Counted gaps met 50 ms on Dec 3.

`STOP_NEAR_MM` is 235. `STOP_FAR_MM` is 520. Both values come from the recorded millimeters.

### Store the clips

- [x] Reserve 12 tracks in `affirmations.c`.
- [x] Store a track number on every row.
- [x] Store a spoken sentence on every row.
- [ ] Record track 2. `Audio/0003.mp3` through `Audio/0012.mp3` are recorded.
- [x] Copy `mp3/0001.mp3` onto the microSD card. The repo copy is `Audio/0001.mp3`.
- [ ] Copy the later tracks onto the card.
- [x] Log the `audio_play_track` bytes on USART2. The terminal showed `7E FF 06 12 00 00 01 FE E8 EF`.
- [x] Send those bytes on USART1. The Adafruit 1313 played track 1.

`main` calls `audio_init` and `audio_play_track(1)` at startup. On Dec 3 the Adafruit 1313 played track 1.

### Read BUSY from the DFPlayer Mini

- [ ] Connect PB5 to BUSY.
- [x] Read PB5 in `audio_is_busy`. A low pin means a clip is playing.
- [x] Return busy for 3 seconds while PB5 is not connected. On Dec 3, idle printed 0, and the busy digits stayed 1 for about 3 seconds, then turned to 0. PB5 is still open. The internal pull-up holds that pin high.

### Connect the DFPlayer Mini

- Do not power the DFPlayer Mini from the 3.3 V pin.
- PA9 and PA10 are not 5 V tolerant.
- Connect DFPlayer Mini TX to PA10 through a divider.

| Nucleo pin | Header | DFPlayer Mini pin |
| --- | --- | --- |
| PA9, USART1 TX | D8 | RX |
| PA10, USART1 RX | D2 | TX, through a divider |
| PB5 | D4 | BUSY |
| 5 V | +5V | VCC |
| GND | GND | GND |

The DFPlayer Mini holds BUSY low while a clip plays. `audio_is_busy` treats that low pin as busy.

For 5 V, use the Nucleo 5 V pin while USB is connected. The USB power bank is the other allowed source.

Point the capacitor stripe at GND. A stripe on VCC vents the can.

Put one 1000 µF capacitor across DFPlayer Mini VCC and GND. Keep the leads as short as the part allows. The other capacitors are spares. The capacitor maximum rating is 16 V. The VCC rail is 5 V.

The 1000 µF capacitor supplies the amplifier current spikes. Use the USB power bank when the DFPlayer Mini and the SG92R run together. The Nucleo USB 5 V pin cannot supply that current.

- Do not connect the Adafruit 1313 to a Nucleo pin.
- Do not connect either Adafruit 1313 wire to GND.
- Connect the Adafruit 1313 to SPK1 and to SPK2.
- Connect DFPlayer Mini GND to Nucleo GND.

The DFPlayer Mini can drive the Adafruit 1313.

Dec 1 wiring that played track 1:

- [x] Connect DFPlayer Mini VCC to Nucleo 5 V.
- [x] Connect DFPlayer Mini GND to Nucleo GND.
- [x] Put the 1000 µF capacitor across those pins. The short lead is on GND.
- [x] Connect PA9 to DFPlayer Mini RX.
- [x] Connect the Adafruit 1313 to SPK1 and to SPK2.
- [ ] Connect PA10 to DFPlayer Mini TX.
- [ ] Connect PB5 to BUSY.

## Andres works on one Nucleo

The chassis and the four TT motors are here. The servo and drive functions are in the tree. The bench checks below are still open.

### Drive the SG92R

- [ ] Connect the SG92R signal to PA8, header D7, on TIM1.
- [x] Set `PSC` to 79. `servo_init` does this.
- [x] Set `ARR` to 19999. `servo_init` does this.
- [x] Use a 50 Hz period.
- [x] Make the tick 1 µs.
- [x] Set the pulse from 1000 to 2000.
- [x] Sweep 1000 to 2000 in `servo_start_wave`. `main` calls it. The horn check is not recorded.
- [ ] Power the SG92R from 5 V.
- [ ] Do not power the SG92R from 3.3 V.

For SG92R power, use the Nucleo 5 V pin while USB is connected. The USB power bank is the other allowed source. Drive the signal wire at 3.3 V. The SG92R accepts a 3.3 V signal.

### Test the TB6612 with no motor

- Do not attach a motor.
- Do not short the outputs.
- Do not drive the outputs into a short.

- [ ] Take VMOT from the AA pack only.
- [ ] Take VCC from the Nucleo 3.3 V pin.
- [ ] Connect TB6612 GND to Nucleo GND.
- [ ] Put a 10 kΩ pulldown on STBY at PB6, header D10.
- [ ] Put PWM on PA6 and on PA7.
- [ ] Use 20 kHz for that PWM.
- [ ] Set `PSC` to 0.
- [ ] Set `ARR` to 3999.
- [ ] Use PB3, PB4, PB10, and PC7 as the direction pins.
- [ ] Measure AO1, AO2, BO1, and BO2 with a multimeter.
- [ ] Confirm that a direction change flips the polarity.
- [ ] Confirm that the duty cycle changes the voltage.
- [ ] Set STBY low.
- [ ] Confirm that AO1, AO2, BO1, and BO2 float.

### Write the drive functions

- [x] `drive_set_speed` sets the direction pins and the compare registers.
- [x] `drive_stop` calls `drive_set_speed(0, 0)`.
- [ ] With no motors attached, confirm the meter readings.
- [x] Print the left percent and the right percent on USART2. The line is `left %d right %d`.

## Run the Friday demo on one Nucleo

The Nov 20 demo did not run. `Core/Src/rover.c` now has the four states. The hardware run is not recorded. These checks are still open.

- [ ] When a hand enters the band, command the motors to stop.
- [ ] Watch the meter or the USART2 print for that stop.
- [ ] Show the speaking face on the OLED.
- [ ] Wave the SG92R once.
- [ ] Play the track on the DFPlayer Mini.
- [ ] Ignore a second hand wave while the clip plays.
- [ ] After the hand leaves, keep the band clear for about 500 ms.
- [ ] Allow a later entry to trigger again.
- [x] Call `audio_play_track`, `audio_is_busy`, and `drive_set_speed` from `rover.c`.
- [ ] Do not add a motor special case to `rover.c`.
- [ ] Change the driver for the wired motors.
- [ ] Do not change the state machine for the motors.
- [ ] If the DFPlayer Mini is absent, `audio_is_busy` may return busy for 3 seconds.
- [ ] Show the speaking face for those 3 seconds.

This diagram is the target. The program does not run it yet.

```mermaid
stateDiagram-v2
    [*] --> Cruise
    Cruise --> Speak: Five samples stay in the band
    Speak --> Occupied: BUSY or the 3 second timer ends
    Occupied --> Clearing: Distance leaves the band
    Clearing --> Cruise: Band stays clear through the cooldown
```

## Wire the motors on the chassis

The drive partner wires the chassis in this order.

1. Connect two motors in parallel on each TB6612 channel.
2. Give both motors on one side the same polarity.
3. Mount the boards.
4. Set `LEFT_SCALE` and `RIGHT_SCALE` on the floor.

If one side twitches, reverse one plug on that side.

- Do not start the IMU.
- Do not add a second distance sensor.
- Leave I2C free.
- Leave one USART free.

The P3 proposal requires I2C and one USART to stay free.

## Schedule after Nov 20

Mon Nov 23 and Tue Nov 24 are the last hardware days before Thanksgiving.

| When | Task | Status |
| --- | --- | --- |
| Mon Nov 23 and Tue Nov 24 | Tethered drive and stop test, or ranging, the SG92R, and one clip | No record in this repository |
| Week of Nov 30 | Untethered check, with VMOT on the AA pack and the Nucleo on the USB power bank | No record in this repository |
| Week of Dec 7 | Servo wave and drive calls are in `main`. Meter, horn, and the full run are not recorded. | Open |
| Dec 7 to Dec 11 | Demo lab | Open |
