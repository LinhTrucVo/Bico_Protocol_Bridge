Serial To I2C
#############

Feature description
*******************
The Serial to I2C feature enables a host connected over a serial interface to configure an I2C bus interface and communicate with I2C peripherals (such as temperature sensors, EEPROMs, and I/O expanders) in either Master or Slave mode, with optional non-volatile persistence of bus settings across power cycles.

User benefits
*************
Users can connect a serial host to I2C sensors and actuators without writing custom embedded firmware or adding dedicated USB-to-I2C hardware adapters. Standardized command-based bus configuration, read/write framing, and bus error reporting simplify prototyping, device bring-up, and automated test benches.

..  uml:: userBenefit.puml

Use case
********
1. The host connects to the device over the serial interface.
2. The host sends an I2C configuration command specifying bus speed, role (Master or Slave), address width, and own address (when in Slave mode), and optionally saves the configuration to non-volatile memory.
3. The host issues I2C write, read, or write-then-read commands over the serial interface and receives the transferred data and bus status back over serial.

..  uml:: useCase.puml

Supported functions include:

- I2C parameter configuration: bus speed (100 kHz Standard and 400 kHz Fast mandatory; 1 MHz Fast-Mode Plus where supported), addressing mode (7-bit mandatory; 10-bit where supported), own address, and role (Master/Slave).
- I2C bus scan (7-bit address discovery) and bus recovery for stuck SDA conditions.
- Active configuration read-back (including supported speeds and addressing modes), non-volatile persistence across power cycles, and factory reset.
- Data transmission from Serial to I2C and reception from I2C to Serial, including repeated-START register reads, with I2C bus fault and timeout detection.

Requirements
************

.. sw_req:: I2C bus parameter configuration
   :id: SWREQ_I2C_001
   :priority: high
   :verification_method: test
   :verification_criteria: For each valid combination of mandatory bus speeds (100 kHz Standard, 400 kHz Fast) and optional 1 MHz Fast-Mode Plus where supported, addressing mode (7-bit mandatory; 10-bit where supported), role (Master, Slave), and valid own address, the system returns an OK response and generates matching SCL timing (within ±5% tolerance) and framing as verified on a logic analyzer.

   The system shall accept serial configuration commands to set the I2C bus speed (100 kHz Standard and 400 kHz Fast mandatory; 1 MHz Fast-Mode Plus optional when supported by the target platform), addressing mode (7-bit mandatory; 10-bit optional when supported), role (Master or Slave), and own slave address.

.. sw_req:: I2C configuration parameter validation
   :id: SWREQ_I2C_002
   :priority: high
   :verification_method: test
   :verification_criteria: Sending an unsupported bus speed (including 1 MHz on platforms without Fast-Mode Plus), an unsupported addressing mode, a reserved or out-of-range I2C address (e.g., > 0x7F in 7-bit mode or > 0x3FF in 10-bit mode), or an invalid role returns a non-zero error code over serial and leaves the active I2C configuration unchanged.

   The system shall reject any I2C configuration command with invalid or platform-unsupported parameters by returning an explicit error response over the serial interface without altering the active configuration.

.. sw_req:: I2C configuration persistence in non-volatile memory
   :id: SWREQ_I2C_003
   :priority: medium
   :verification_method: test
   :verification_criteria: After saving a valid I2C configuration and cycling power, the restored parameters match the saved values; if non-volatile memory is blank or corrupted, the system initializes with documented safe default parameters and reports a default-loaded status.

   The system shall store the active I2C configuration in non-volatile memory upon receiving a save command, automatically restore it on power-on or reset, and fall back to safe default parameters if stored data is absent or corrupted.

.. sw_req:: Serial-to-I2C data transmission in Master mode
   :id: SWREQ_I2C_004
   :priority: critical
   :verification_method: test
   :verification_criteria: Sending a Master write command with a target address and 1-byte to 256-byte payload produces a valid START, target address with W bit, exact payload bytes, and STOP condition on the I2C bus, and returns an OK status over serial when acknowledged.

   The system shall, when configured in Master mode, transmit payload bytes received in a serial write command to the specified I2C target address using standard START/STOP framing.

.. sw_req:: I2C-to-Serial data reception in Master mode
   :id: SWREQ_I2C_005
   :priority: critical
   :verification_method: test
   :verification_criteria: Sending a Master read or combined write-then-read (repeated-START) command for 1 to 256 bytes returns the exact bytes provided by the I2C target over serial, terminates the final read byte with NACK followed by STOP, and reports OK status.

   The system shall, when configured in Master mode, read the requested number of bytes from the specified I2C target address—supporting both standalone read and combined write-then-read with repeated-START—and return the received bytes over the serial interface.

.. sw_req:: I2C Slave mode communication
   :id: SWREQ_I2C_006
   :priority: low
   :verification_method: test
   :verification_criteria: When addressed by an external I2C Master at the configured own address, the system acknowledges its address, forwards 1 to 256 Master-written bytes to the serial interface, and transmits host-preloaded bytes on Master read requests without data corruption.

   The system shall, when configured in Slave mode, respond to its configured I2C address by forwarding Master-written data to the serial interface and serving host-preloaded transmit data on Master read requests.

.. sw_req:: I2C bus fault and timeout handling
   :id: SWREQ_I2C_007
   :priority: high
   :verification_method: test
   :verification_criteria: When a target responds with NACK, arbitration is lost, or a transaction exceeds the configured bus timeout (1 ms to 5000 ms), the system terminates the transaction cleanly, releases SDA/SCL, reports a distinct error code over serial, and remains operational for subsequent commands.

   The system shall detect I2C address/data NACK, arbitration loss, and bus timeout conditions (configurable 1 ms to 5000 ms), release the bus cleanly, and report a distinct error status over the serial interface.

.. sw_req:: I2C bus scan for device discovery
   :id: SWREQ_I2C_008
   :priority: high
   :verification_method: test
   :verification_criteria: Issuing a bus scan command in Master mode probes all valid 7-bit target addresses (0x08 to 0x77) and returns over serial the exact list of addresses that responded with ACK, completing within 1 s at 100 kHz.

   The system shall, when configured in Master mode, support a serial bus-scan command that probes valid 7-bit I2C addresses (0x08 to 0x77) and returns the list of acknowledging device addresses over the serial interface.

.. sw_req:: I2C stuck-bus recovery
   :id: SWREQ_I2C_009
   :priority: medium
   :verification_method: test
   :verification_criteria: With SDA held low by a stalled target device, issuing a bus-recovery command generates up to 9 SCL clock pulses followed by a STOP condition until SDA returns high, restores normal I2C operation, and returns an OK or unrecoverable-bus error status over serial.

   The system shall provide a serial bus-recovery command (and triggerable fault recovery) that generates up to 9 SCL clock pulses followed by a STOP condition to release a stuck SDA line and reports whether the bus returned to idle.

.. sw_req:: I2C configuration read-back and factory reset
   :id: SWREQ_I2C_010
   :priority: medium
   :verification_method: test
   :verification_criteria: Issuing a configuration query command returns the active I2C parameters along with platform-supported speeds and addressing modes; issuing a factory reset command restores documented safe defaults in active memory and non-volatile storage, verified immediately and after a power cycle.

   The system shall provide serial commands to query the active I2C configuration and platform-supported capabilities (supported bus speeds and addressing modes) and to restore I2C settings to factory defaults in both active memory and non-volatile storage.
