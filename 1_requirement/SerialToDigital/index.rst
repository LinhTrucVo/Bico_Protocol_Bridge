Serial To Digital I/O
#####################

Feature description
*******************
The Serial to Digital I/O feature enables a host connected over a serial interface to configure general-purpose digital pins, read digital input states, drive digital output levels, and generate configurable PWM signals for actuators, LEDs, and motors, with optional non-volatile persistence of pin and PWM settings across power cycles.

User benefits
*************
Users can control digital outputs (such as LEDs and relays), monitor digital inputs (such as buttons and limit switches), and generate precise PWM waveforms directly via serial commands without writing embedded firmware or adding external I/O expanders. This accelerates prototyping, hardware-in-the-loop testing, and system integration.

..  uml:: userBenefit.puml

Use case
********
1. The host connects to the device over the serial interface.
2. The host sends pin configuration commands to set each digital pin's direction and internal pull resistor, or configures a PWM channel with frequency, duty cycle, and resolution, and optionally saves the configuration to non-volatile memory.
3. The host sends serial read/write or PWM update commands to control connected actuators and observe digital input states in real time.

..  uml:: useCase.puml

Supported functions include:

- Digital I/O pin configuration (direction: input, push-pull output, open-drain output; internal bias: none, pull-up, pull-down; optional initial output level).
- Digital output state write (HIGH/LOW), single-command output toggle, and digital input state read.
- Digital input read pin state and edge-change event notification (rising, falling, or both edges) with configurable debounce.
- PWM output configuration (10 Hz to 50 kHz baseline, 0.0% to 100.0% duty cycle, >= 8-bit effective resolution) and glitch-free runtime updates.
- Active configuration read-back (including available pin and PWM channel counts), non-volatile persistence with safe high-impedance defaults, and factory reset.

Requirements
************

.. sw_req:: Digital I/O pin mode configuration
   :id: SWREQ_DIGITAL_001
   :priority: high
   :verification_method: test
   :verification_criteria: Sending a pin configuration command for any valid pin ID with direction (input, output push-pull, output open-drain), bias (none, pull-up, pull-down), and optional initial output level (LOW or HIGH for output modes) returns an OK response and sets the physical pin electrical state without transient glitches as verified with an oscilloscope or logic probe.

   The system shall accept serial configuration commands to independently configure each supported digital pin's direction (input, push-pull output, or open-drain output), internal resistor bias (none, pull-up, or pull-down), and initial output logic level (LOW or HIGH when configured as output).

.. sw_req:: Digital output signal write
   :id: SWREQ_DIGITAL_002
   :priority: critical
   :verification_method: test
   :verification_criteria: Sending a write HIGH or write LOW command to a pin configured as output drives the physical pin to the corresponding logic level within 1 ms and returns an OK status over serial; writing to an input-configured pin returns an error status without changing pin state.

   The system shall set a digital pin configured as an output to the logic level (HIGH or LOW) specified in a serial write command and return a confirmation status over the serial interface.

.. sw_req:: Digital input signal read
   :id: SWREQ_DIGITAL_003
   :priority: critical
   :verification_method: test
   :verification_criteria: Applying external logic HIGH and logic LOW levels to any input-configured pin and issuing a serial read command returns the matching logic level (HIGH or LOW) with 100% accuracy across 100 consecutive reads.

   The system shall sample the current logic level (HIGH or LOW) of a specified digital pin upon receiving a serial read command and return the measured state over the serial interface.

.. sw_req:: PWM output parameter configuration
   :id: SWREQ_DIGITAL_004
   :priority: high
   :verification_method: test
   :verification_criteria: Sending a PWM configuration command for any valid PWM channel with frequency (10 Hz to 50 kHz) and duty cycle (0.0% to 100.0% in 0.01% steps) returns an OK response, achieves at least 8-bit effective hardware duty resolution across the full baseline frequency range, and stores the active PWM parameters for that channel.

   The system shall accept serial configuration commands to set a PWM channel's frequency (10 Hz to 50 kHz baseline) and duty cycle (0.0% to 100.0% with 0.01% command granularity), providing at least 8-bit effective hardware duty-cycle resolution across the supported frequency range.

.. sw_req:: PWM signal generation and runtime update
   :id: SWREQ_DIGITAL_005
   :priority: high
   :verification_method: test
   :verification_criteria: Measured with an oscilloscope across 10%, 50%, and 90% duty cycles at 50 Hz, 1 kHz, and 20 kHz, the generated PWM signal matches the configured frequency within ±2% and duty cycle within ±0.5% (or ±1 hardware LSB), updates duty cycle at runtime without spurious pulses, and forces the output to a defined inactive level when disabled.

   The system shall generate a continuous PWM output signal matching the configured frequency and duty cycle when enabled, and shall support glitch-free runtime duty-cycle updates and clean disable (output forced to a defined inactive level).

.. sw_req:: Digital I/O and PWM configuration persistence and safe reset state
   :id: SWREQ_DIGITAL_006
   :priority: medium
   :verification_method: test
   :verification_criteria: After saving digital I/O and PWM configurations and cycling power, all saved pin modes and PWM settings are restored; pins without saved configuration or when non-volatile memory is blank/corrupted power up in high-impedance input mode with PWM disabled.

   The system shall store active digital I/O and PWM configurations in non-volatile memory upon receiving a save command, automatically restore them on power-on or reset, and initialize unconfigured or corrupted-NVM pins to a safe high-impedance input state with PWM disabled.

.. sw_req:: Pin and PWM parameter validation and mode conflict protection
   :id: SWREQ_DIGITAL_007
   :priority: high
   :verification_method: test
   :verification_criteria: Sending an out-of-range pin/channel ID, an out-of-range PWM frequency or duty cycle, or attempting to enable PWM on a pin currently locked to digital input/output without mode reconfiguration returns a distinct error code over serial and preserves the existing pin state.

   The system shall validate all digital I/O and PWM command parameters, prevent conflicting GPIO and PWM assignments on the same pin, and return an explicit error response over the serial interface for any invalid request without modifying active pin states.

.. sw_req:: Digital output toggle
   :id: SWREQ_DIGITAL_008
   :priority: medium
   :verification_method: test
   :verification_criteria: Sending a toggle command to an output-configured pin inverts its physical logic level within 1 ms and returns the resulting logic state (HIGH or LOW) over serial; sending a toggle command to an input-configured pin returns an error status without modifying the pin.

   The system shall invert the current logic level of a digital pin configured as an output upon receiving a serial toggle command and return the resulting logic level over the serial interface.

.. sw_req:: Digital input edge event notification
   :id: SWREQ_DIGITAL_009
   :priority: medium
   :verification_method: test
   :verification_criteria: Configuring an input pin for rising, falling, or both-edge notifications with a debounce interval (0 ms to 100 ms) transmits an asynchronous event frame containing the pin ID and new logic level within 10 ms after the debounce interval expires; glitches shorter than the debounce period do not trigger notifications.

   The system shall allow each digital input pin to be configured for asynchronous edge event reporting (disabled, rising edge, falling edge, or both edges) with a configurable debounce interval (0 ms to 100 ms), transmitting pin-change event frames over the serial interface upon valid transitions.

.. sw_req:: Digital I/O and PWM configuration read-back and factory reset
   :id: SWREQ_DIGITAL_010
   :priority: medium
   :verification_method: test
   :verification_criteria: Issuing a configuration query command returns the active pin modes, PWM settings, and platform-supported pin/PWM channel counts; issuing a factory reset command restores all pins to safe high-impedance input mode with PWM disabled in active memory and non-volatile storage, verified immediately and after a power cycle.

   The system shall provide serial commands to query active digital I/O and PWM configurations along with platform-supported pin and PWM channel counts, and to restore all digital I/O and PWM settings to safe high-impedance defaults in active memory and non-volatile storage.
