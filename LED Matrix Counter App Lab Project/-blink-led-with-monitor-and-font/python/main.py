# SPDX-FileCopyrightText: Copyright (C) ARDUINO SRL (http://www.arduino.cc)
#
# SPDX-License-Identifier: MPL-2.0

from arduino.app_utils import *
import time

led_state = False

def loop():
    global led_state
    time.sleep(1)
    led_state = not led_state
    print("Attempting to set LED state to ",led_state)
    try:
      Bridge.call("set_led_state", led_state)
    except:
      print("Failed to call set led state")

time.sleep(10)
App.run(user_loop=loop)