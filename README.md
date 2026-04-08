# ESP-NOW Button → LED

Three separate PlatformIO projects.

## Structure
```
sender/       - reads button on GPIO4, sends state via ESP-NOW
receiver/     - receives state, controls onboard LED on GPIO2
mac-checker/  - flash to any ESP32 to print its MAC address
```

## Setup
1. Flash `mac-checker` to your receiver ESP32, copy the MAC from Serial Monitor
2. Update `receiverMAC` in `sender/src/main.cpp` with that MAC
3. Flash `receiver` to the receiver board
4. Flash `sender` to the sender board

## Wiring (sender)
- Button between GPIO4 and GND (uses INPUT_PULLUP)
