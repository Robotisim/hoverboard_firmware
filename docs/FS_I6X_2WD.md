# Direct two-wheel drive with FS-i6X and FS-iA10B

Build with `pio run -e FS_I6X_2WD`. Plain `pio run` still builds the ROS 2
UART firmware. Always specify the environment when uploading.
Run the host checks with
`cc -Wall -Wextra -Werror -IInc tests/rc2wd_test.c -o /tmp/rc2wd && /tmp/rc2wd`.

## Wiring

Disconnect the battery and programmer before rewiring. Remove the ESP.
Use the receiver's i-BUS SERVO output in iBUS mode (115200 8N1).
Connect signal to the right harness STM32 RX (PB11, formerly driven by ESP TX)
and ground to controller ground. Confirm pin identity and voltage compatibility
before connection. Insulate TX and the harness supply separately. Use a regulated
5 V receiver supply with common ground. Leave the left harness unused.

## Radio and first test

1. Bind the transmitter. Use a clean airplane model, Mode 2, no mixes, centered
   trims, normal endpoints. Check CH1 horizontal and CH2 vertical on the
   spring-centered right stick. CH3 is ignored.
2. Assign CH5 to a two-position switch such as SWA. Verify low (about 1000)
   and high (about 2000) on the channel display. Start low.
3. Set receiver failsafe for CH1 and CH2 to center and CH5 to midpoint
   (1500, lockout) if supported. Never use hold-last. If midpoint is unavailable,
   use CH5 low and return the physical switch low before restoring the link.
   With low failsafe, reconnecting high could re-enable drive after neutral.
   A receiver repeating live-looking commands cannot be detected by a packet timer.
4. Secure both wheels clear of the ground and keep a physical battery cutoff
   accessible. With the stick centered, hold low for one second, then switch
   directly high. Check small forward, reverse and steering commands. Correct
   channel direction before ground use. The mixer scales each wheel to at most
   50 command units. This is not a measured speed or torque limit.
5. Confirm low disables drive. Test transmitter loss, reconnection and loss of
   iBUS packets separately. Drive must stay disabled until intentional rearming.
   If it restarts or continues to drive, cut power and do not use on the ground.
   Missing valid frames for 100 ms disables drive on the next control loop.
   Disabled wheels can coast. The switch is not a physical emergency stop.
