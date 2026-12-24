"""Display RC inputs and reported outputs on a disarmed USB Pixhawk."""
from glob import glob
from pymavlink import mavutil

def main():
    ports = glob('/dev/serial/by-id/usb-ArduPilot_Pixhawk1_*-if00')
    if len(ports) != 1:
        raise SystemExit('Connect one Pixhawk1 over USB and close other ground stations.')
    link = mavutil.mavlink_connection(ports[0])
    heartbeat = link.wait_heartbeat(timeout=6)
    if not heartbeat or heartbeat.type != mavutil.mavlink.MAV_TYPE_GROUND_ROVER:
        raise SystemExit('No Rover heartbeat.')
    if heartbeat.base_mode & mavutil.mavlink.MAV_MODE_FLAG_SAFETY_ARMED:
        raise SystemExit('Disarm first.')
    link.mav.request_data_stream_send(link.target_system, link.target_component,
                                      mavutil.mavlink.MAV_DATA_STREAM_RC_CHANNELS, 5, 1)
    outputs = 'waiting'
    while True:
        msg = link.recv_match(type=['RC_CHANNELS', 'SERVO_OUTPUT_RAW', 'HEARTBEAT'],
                              blocking=True, timeout=5)
        if msg is None:
            raise SystemExit('Telemetry timed out.')
        if msg.get_type() == 'SERVO_OUTPUT_RAW' and msg.port == 0:
            outputs = f'{msg.servo1_raw}/{msg.servo2_raw}'
        elif msg.get_type() == 'RC_CHANNELS':
            inputs = ' '.join(str(getattr(msg, f'chan{i}_raw'))
                              for i in range(1, min(msg.chancount, 8) + 1))
            print(f'{link.flightmode} | CH1–8: {inputs or "no RC"} | OUT1/2: {outputs}', flush=True)

if __name__ == '__main__':
    try:
        main()
    except KeyboardInterrupt:
        pass
