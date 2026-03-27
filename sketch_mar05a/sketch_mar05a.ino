from machine import Pin, PWM
import time

# Configuration
PWM_PIN = 15
STOP_PULSE = 1500  # Microseconds
MIN_PULSE = 1100
MAX_PULSE = 1900

# Initialize PWM at 50Hz
pwm = PWM(Pin(PWM_PIN))
pwm.freq(50)

def set_pulse(us):
    # Convert microseconds to 16-bit duty cycle
    duty = int((us / 20000) * 65535)
    pwm.duty_u16(duty)

# 1. Initialization/Arming
print("Arming ESC...")
set_pulse(STOP_PULSE)
time.sleep(5)  # Wait for ESC to beep/initialize

# 2. Test Sequence
print("Spinning Forward...")
set_pulse(1600)
time.sleep(2)

print("Stopping...")
set_pulse(STOP_PULSE)
