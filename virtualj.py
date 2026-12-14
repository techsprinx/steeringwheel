
import serial
import pyvjoy
import time

esp = serial.Serial("COM6", 115200, timeout=1)
joy = pyvjoy.VJoyDevice(1)

print("Steering controller connected!")

time.sleep(2)
esp.reset_input_buffer()

while True:
    try:
        data = esp.readline().decode().strip()

        if not data:
            continue

        value = int(data)

        value = max(0, min(32767, value))

        joy.set_axis(
            pyvjoy.HID_USAGE_X,
            value
        )

        print("Steering:", value)

    except ValueError:
        continue

    except KeyboardInterrupt:
        break

esp.close()
