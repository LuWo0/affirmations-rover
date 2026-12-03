---
name: Work Without Chassis
overview: "The chassis has not arrived. The DFPlayer Mini and the 1000 µF capacitors are here, so the sensor partner can wire USART1, BUSY, the Adafruit 1313, and the supply capacitor. The drive partner still has no motors."
todos:
  - id: sensor-bench
    content: "Sensor partner now. I2C scan, VL53L1X millimeters, OLED face, tape-measure band, affirmation table, SD card files, and the DFPlayer Mini on USART1 with BUSY and the 1000 µF capacitor."
    status: pending
  - id: drive-bench
    content: "Drive partner now. Servo wave on TIM1, TB6612 output-voltage test with no motors, drive_set_speed, and drive_stop."
    status: pending
  - id: friday-merge
    content: "Friday Nov 20. One Nucleo runs the state machine from a real hand in front of the VL53L1X. Sound is real if the DFPlayer Mini is on that board. The wheel code stays a stub."
    status: pending
  - id: arrival-hour
    content: "First hour after the chassis arrives. Wire the motors and set the trim. Do not rewrite the state machine."
    status: pending
isProject: false
---

# Chassis is still out. The DFPlayer Mini is here.

Today is Thu Nov 19. The four TT motors ship with the Hiwonder chassis. That box has not arrived, so the rover cannot drive. The DFPlayer Mini is here. The part is DFRobot DFR0299, Mouser 426-DFR0299. The capacitors are KEMET ESH108M016AH2AA, 1000 µF, 16 V, 105 °C, radial. [P3_Spec.md](P3_Spec.md) is still only a title. This plan follows [P3_proposal.md](P3_proposal.md).

The parts here are both Nucleos, the VL53L1X, the SSD1306 OLED, the STEMMA cables, the TB6612, the SG92R, the microSD card, the Adafruit 1313 speaker, the DFPlayer Mini, the 1000 µF capacitors, and power. Power is the AA holder, the USB bank, or both. Connect the Adafruit 1313 to DFPlayer Mini SPK1 and SPK2. Do not wire the Adafruit 1313 to a Nucleo pin. Do not tie either Adafruit 1313 wire to ground. The Adafruit 1313 is 8 Ω and 1 W. The DFPlayer Mini can drive it.

Keep the pin map and the function API as they are. Build one CubeIDE project, copy the 80 MHz clock from P2, and keep printf on PA2 and PA3. Timers stay register-level. Do not use delay loops for the sample period or the SG92R.

## Do this now

Luis, on their own Nucleo. Do this before the Friday demo.

- [x] I2C1 on PB8, header D15, and PB9, header D14. Scan the bus. Pass is `0x29` for the VL53L1X and `0x3D` for the OLED on the same chain. The STEMMA boards already have pull-ups. This OLED answers at `0x3D` because SA0 is strapped high.
- [x] Wrap ST's VL53L1X ultra lite driver and print millimeters on USART2. Long range is on. A hand moving toward the VL53L1X is the test.
- [x] `oled_show_line` with one short string. That call proved the OLED answers.
- [ ] OLED face. The OLED shows a resting face while the rover drives. The OLED shows a speaking face while a clip plays. The spoken sentence stays in the mp3.
- [x] Tape-measure table at 20, 40, 60, 80, and 100 cm, in `band.h`. The printed millimeters set the limits. `STOP_NEAR_MM` is 235. `STOP_FAR_MM` is 520.
- [ ] Ignore readings under 80 mm. Require 5 samples in a row, 50 ms apart, before a trigger.
- [ ] `affirmations.c` holds 8 to 12 clips. Each clip has a track number and the spoken sentence.
- [ ] On a computer, format the microSD card as FAT32 and put `mp3/0001.mp3` onward on it.
- [ ] `audio_play_track` logs the DFPlayer Mini command bytes to USART2 and sends them on USART1.
- [ ] Wire the DFPlayer Mini. `audio_is_busy` reads PB5. Until that wire is connected, `audio_is_busy` returns busy for 3 seconds so the state machine can keep running.

Sensor partner wires the DFPlayer Mini like this.

- PA9, USART1 TX, header D8, goes to the DFPlayer Mini RX. That pin is 3.3 V. The DFPlayer Mini accepts 3.3 V.
- PA10, USART1 RX, header D2, comes from the DFPlayer Mini TX through a divider. PA9 and PA10 are not 5 V tolerant.
- PB5, header D4, goes to BUSY. BUSY stays high while a clip is playing.
- DFPlayer Mini VCC comes from 5 V. Use the Nucleo 5 V pin while USB is plugged in, or use the power bank. Do not use the 3.3 V pin.
- Put one ESH108M016AH2AA across the DFPlayer Mini VCC and GND, as close to those two pins as the leads allow. The stripe goes to GND. 16 V is the capacitor's maximum rating. This rail is 5 V. The other capacitors are spares. The stripe on VCC vents the can.
- Connect the Adafruit 1313 to SPK1 and SPK2. Tie DFPlayer Mini GND to Nucleo GND.
- The capacitor covers the amplifier current spikes. A loud clip and the SG92R draw more current than the Nucleo USB 5 V pin supplies. Use the power bank for that load.

Andres, on their own Nucleo. The motors are still missing.

- [ ] Servo on PA8, header D7, using TIM1. Set `PSC` to 79 and `ARR` to 19999. That is 50 Hz with a 1 µs tick. The pulse runs from 1000 to 2000. `servo_start_wave` sweeps that range from the timer. Power the SG92R from 5 V. Use the Nucleo 5 V pin while USB is plugged in, or use the power bank. Do not power the SG92R from 3.3 V. The signal wire is 3.3 V. The SG92R accepts that.
- [ ] TB6612 with no motor attached. VMOT comes from the AA pack only. VCC comes from the Nucleo 3.3 V pin. Tie the grounds together. Put a 10 kΩ pulldown on STBY, which is PB6, header D10. PWM is on PA6 and PA7 at 20 kHz. Set `PSC` to 0 and `ARR` to 3999. Direction pins are PB3, PB4, PB10, and PC7. The pass is a multimeter on AO1 and AO2, and on BO1 and BO2. Direction flips the polarity. Duty changes the voltage. STBY low makes both outputs float. Do not short the outputs. Do not command them into a dead short.
- [ ] `drive_set_speed` and `drive_stop` are functions, not stubs. With no motors they only change those pins. Printf the left and right percent on USART2 so the state machine is visible.

Friday Nov 20, on one Nucleo. This demo runs before the rover is finished.

- [ ] A hand enters the calibrated band. Command the motors to stop. Watch the meter or the printf. The OLED shows the speaking face. The SG92R waves once. The DFPlayer Mini plays that track. A second hand wave during the clip does not start another clip.
- [ ] The hand leaves. The band stays clear for about 500 ms. A later entry can trigger again.
- [ ] `rover.c` calls `audio_play_track`, `audio_is_busy`, and `drive_set_speed`. `rover.c` has no special case for the missing chassis. Connecting the motors later changes the driver. It does not change the state machine.
- [ ] If the DFPlayer Mini is not on this Nucleo yet, `audio_is_busy` may still return busy for 3 seconds. The OLED shows the speaking face for those 3 seconds too.

```mermaid
stateDiagram-v2
    [*] --> Cruise
    Cruise --> Speak: fiveSamplesInBand
    Speak --> Occupied: busyPinOrStandInDone
    Occupied --> Clearing: distanceLeftBand
    Clearing --> Cruise: bandClearAndCooldownDone
```

## Parked until the chassis shows up

On chassis day, the drive partner uses the first hour to wire two motors in parallel on each TB6612 channel, with the same direction on a side. Then mount the boards. Then set `LEFT_SCALE` and `RIGHT_SCALE` on the floor. If a side twitches, one plug is backward.

Do not start the IMU or a second distance sensor. Leave I2C and a spare USART free, as the proposal said.

## After this week

Mon Nov 23 and Tue Nov 24 are the last hardware days before Thanksgiving. If the chassis is here, run the tethered drive and stop test. If it is not here, use those days on ranging noise, the SG92R sweep, and a full clip on the DFPlayer Mini.

The week of Nov 30 is the untethered check. The AA pack powers VMOT only. The power bank powers the Nucleo. Run one full interaction, with sound. The week of Dec 7 is rehearsal. Each partner shows their own part, then the rover does one full run. Demo lab is Dec 7 to Dec 11.
