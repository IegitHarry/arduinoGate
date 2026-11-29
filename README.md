#### Automated Dual-Servo Door Controller

An Arduino-based automated double-door controller driven by a non-blocking Finite State Machine (FSM). The system supports infrared (IR) remote control, motion-activated opening with dwell filtering, safety obstacle reversal, smooth servo sweeping, and an automatic courtesy light. 

#### Features

* **6-State Finite State Machine:** Smoothly manages Closed, Opening, Open, Closing, HalfOpen, and HalfClosed states with mid-travel interruption support.
* **Non-Blocking Architecture:** Uses millis() timers instead of delay() so IR decoding, motion sensing, servo stepping, and lighting run concurrently without blocking.
* **Smart Motion Detection:** 

  * **1-Second Dwell Filter:** Requires continuous motion for 1000 ms before opening from a closed state, preventing false triggers from passersby.
  * **Instant Safety Reverse:** Immediately reverses the doors back to Opening if motion is detected while Closing.
* **Half-Open Mode:** Supports opening the doors to 45° via remote control, distinguishing between HalfOpen (ignores motion sensor) and HalfClosed (allows motion sensor to trigger a full open).
* **Courtesy Light:** Automatically turns on whenever the doors are moving or motion is detected, staying lit for 5 seconds after motion stops.

#### Hardware & Pinout

PinComponentModeNotes
****D3****
IR ReceiverINPUTDecodes NEC remote commands
****D4****
Motion Sensor (PIR)INPUTActive HIGH when motion is detected
****D5****
Courtesy Light / LEDOUTPUTActive HIGH (use appropriate current-limiting resistor or relay/MOSFET)
****D6****
Right Door ServoPWM/Servo180° = Closed, 135° = Half-Open, 90° = Open
****D7****
Left Door ServoPWM/Servo0° = Closed, 45° = Half-Open, 90° = Open

**Power Note:** When building on physical hardware, power the two servo motors from an external 5V–6V supply (with a shared GND to the Arduino) rather than the Arduino's onboard 5V regulator. 

#### IR Remote Controls

The controller listens for standard NEC IR command bytes (ignoring repeat frames when buttons are held down): 

Command HexActionBehavior
**0x10**
**Open**Opens both doors to 90°
**0x11**
**Close**Closes both doors to 0° (can interrupt opening)
**0x12**
**Half-Open**Moves doors to 45° (HalfOpen from closed/opening; HalfClosed from open/closing)

#### Timing Parameters

* **Motion Dwell Time:** 1000 ms (1.0 second) continuous motion required to auto-open.
* **Servo Sweep Speed:** 1° every 20 ms (1.8 seconds for a full 90° swing).
* **Courtesy Light Hold-Off:** 5000 ms (5.0 seconds) after motion stops.

#### Dependencies

Install the following libraries via the **Arduino Library Manager**: 

1. **Servo** (built-in)
2. **IRremote** by shirriff, z3t0, ArminJo

#### Setup & Usage

1. Wire the components according to the **Hardware & Pinout** table above (or load the circuit in Tinkercad).
2. Install the **IRremote** library in the Arduino IDE.
3. Upload the .ino sketch to your Arduino board (Uno, Nano, or compatible).
4. If your remote uses different command codes, update 0x10, 0x11, and 0x12 inside readRemote().
