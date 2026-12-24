# Pixhawk 2WD hoverboard rover

This branch defaults to `PIXHAWK_2WD` for the tested STM32F103RC controller.
The FS-i6X drives the FS-iA10B, which sends PPM to Pixhawk1 running ArduRover
4.7.3. Two PWM signals drive the hoverboard. No ESP32 is required.

| Device | Image | How to install |
|---|---|---|
| Hoverboard STM32 | [Verified 25% binary](pixhawk/hoverboard-25.bin) | ST-Link over SWD |
| Pixhawk1, 2 MB | [ArduRover 4.7.3](pixhawk/ardurover-4.7.3-Pixhawk1.apj) | QGroundControl custom firmware |

The STM32 uses speed control, with a maximum straight command of 25% and
an in-place turn command of 12.5% per wheel. These are command limits,
not measured speeds. On curves the faster wheel is reduced. A stationary
wheel stays stationary. See [scaling and input guard](Inc/pixhawk2wd.h).
The [controller configuration](Inc/config.h) enables odometry, disables the
buzzer and disables idle shutdown. PWM does not return odometry to Pixhawk.

## Rebuild and verify

On Linux with Python 3, a C compiler and Git, run from the repository root.

```bash
git clone --branch rc_2wd_pixhawk https://github.com/Robotisim/hoverboard_firmware.git
cd hoverboard_firmware
python3 -m venv .venv
source .venv/bin/activate
python -m pip install platformio==6.1.19 pymavlink
./pixhawk/verify.sh
```

The script checks both image hashes, runs the PWM and iBUS host tests,
builds the PWM firmware and compares it byte for byte with the flashed
image. It does not access hardware. Toolchain versions are pinned in
[platformio.ini](platformio.ini). The Pixhawk image comes from the
[official versioned build](https://firmware.ardupilot.org/Rover/stable-4.7.3/Pixhawk1/ardurover.apj).
[ArduPilot source and license](https://github.com/ArduPilot/ardupilot/tree/d9c5097c3d8333435712ffed86bca8ce00c4bb46)
correspond to the bundled Rover image. Do not use it on a 1 MB board.

## Flash with drive power disconnected

Disconnect the traction battery, buck supply and PWM wires. Back up both
boards first. Confirm the STM32 model and pad labels before connecting
SWDIO, SWCLK, common ground and the appropriate 3.3 V supply/reference
for your probe. Avoid simultaneous supplies. See the [ST-Link connector](docs/st_link_connect.jpeg)
and [board pads](docs/st_link_connectb.jpeg).

```bash
pio run -e PIXHAWK_2WD -t upload
```

Disconnect ST-Link before restoring power. Flash the APJ separately through
QGroundControl's Firmware page with the Pixhawk connected over USB.
For the older ROS 2 serial build explicitly select `pio run -e VARIANT_USART`.
The [direct receiver build](docs/FS_I6X_2WD.md) uses `FS_I6X_2WD`.

## Wiring on the tested chassis

| From | To |
|---|---|
| FS-iA10B PPM/CH1 signal, + and ground | Pixhawk RC IN S, + and − |
| MAIN OUT 1 signal, function 73 | Right harness PB11, former RX, physical left wheel |
| MAIN OUT 2 signal, function 74 | Right harness PB10, former TX, physical right wheel |
| MAIN OUT ground | Controller ground |

These assignments reflect the measured wiring **after the signal swap**.
Verify wheel identity on each chassis. Leave the left harness unused.
See the [connection photo](docs/flight_controller_connection.jpeg) and
[Pixhawk labels](docs/pictures/Pixhawk_with_legend.jpg). Verify pin labels
and voltage compatibility. Never feed the raw sideboard supply or traction
battery into Pixhawk. Use a compatible regulated power module and follow
[Pixhawk power guidance](https://ardupilot.org/copter/docs/common-powering-the-pixhawk.html).

## Configure and test

1. Enable PPM on the FS-i6X. Use the spring-centered right stick for CH1
   steering and CH2 forward/reverse. Assign SWA to CH5 and start low.
   Set receiver failsafe to centered drive and steering, CH5 low. Avoid
   hold-last settings. Verify radio loss on the bench.
2. With drive power off, load [the Rover parameters](pixhawk/rover-main12.param)
   in QGroundControl and reboot. Calibrate accelerometers, compass and
   radio on this vehicle. Verify CH1 and CH2 center near 1500 µs and that
   the mapping survived reboot. The profile deliberately excludes sensor
   calibration and receiver-specific endpoints. Select Manual mode.
3. The original bench setup disabled compass use because of magnetic
   interference. [Optional Manual-only settings](pixhawk/manual-no-compass.param)
   reproduce that choice. Keep a backup, resolve interference, restore
   compass use and recalibrate before navigation. Leave arming checks on.
4. Close QGroundControl and run `python pixhawk/check_rc.py` while disarmed
   to inspect receiver inputs and commanded MAIN 1/2. This cannot confirm
   physical wheel movement. Stop it before reconnecting QGroundControl.
5. Secure both wheels off the ground with a battery cutoff in reach. Check
   motor phase and Hall plugs. Start with SWA low, sticks centered and
   safety engaged. Restore power, release safety and allow both signals to
   remain at 1500 ±30 µs for at least 500 ms. Switch SWA high to arm.
   Test tiny inputs, wheel direction, SWA disarm and radio loss before driving.
   Cut power if a wheel stalls or hums. Missing either PWM signal for 100 ms
   disables drive on the next loop. Wheels may coast.
