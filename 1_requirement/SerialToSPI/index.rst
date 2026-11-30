Serial To SPI
#############

Feature description
*******************
The Serial to SPI feature enables a host connected over a serial interface to configure an SPI peripheral and exchange data with external SPI devices (such as sensors, displays, and memory chips) in either Master or Slave role, with optional non-volatile persistence of bus settings across power cycles.

User benefits
*************
Users can connect a serial host to SPI peripherals without writing custom embedded firmware or adding dedicated protocol-converter hardware. Runtime configuration of clock speed, SPI mode, bit order, chip-select polarity, and duplex mode accelerates hardware bring-up, prototyping, and automated testing.

..  uml:: userBenefit.puml

Use case
********
1. The host connects to the device over the serial interface.
2. The host sends an SPI configuration command specifying clock speed, SPI mode, bit order, role (Master or Slave), chip-select polarity, and duplex mode, and optionally saves the configuration to non-volatile memory.
3. The host sends transmit/receive commands over the serial interface to exchange frames with the attached SPI peripheral and receives the corresponding SPI response data and status back over serial.

..  uml:: useCase.puml

Supported functions include:

- SPI parameter configuration: clock speed (100 kHz to 10 MHz baseline), SPI mode (0, 1, 2, 3), bit order (MSB/LSB first), role (Master/Slave), chip-select polarity, and 4-wire transfer mode (full-duplex, write-only, read-only).
- Multiple chip-select (CS) line selection per Master transfer for multi-device SPI buses.
- Active configuration read-back (including actual achieved clock frequency and supported CS count), non-volatile persistence across power cycles, and factory reset.
- Serial-to-SPI data transmission and SPI-to-Serial data reception with transfer timeout and fault reporting.

Requirements
************

.. sw_req:: SPI bus parameter configuration
   :id: SWREQ_SPI_001
   :priority: high
   :verification_method: test
   :verification_criteria: For each valid combination of requested clock speed (100 kHz to 10 MHz), SPI mode (0, 1, 2, 3), bit order (MSB-first, LSB-first), role (Master, Slave), CS polarity (active-low, active-high), and 4-wire transfer mode (full-duplex, write-only, read-only), the system selects the highest achievable clock frequency less than or equal to the requested speed, returns an OK response containing the actual achieved clock frequency, and applies the configured parameters on the next transfer as verified by a logic analyzer.

   The system shall accept serial configuration commands to set the 4-wire SPI clock speed (100 kHz to 10 MHz baseline, selecting the highest achievable clock less than or equal to the requested value and reporting the actual clock), SPI mode (0, 1, 2, or 3), bit order (MSB-first or LSB-first), role (Master or Slave), chip-select polarity (active-low or active-high), and transfer mode (full-duplex, write-only, or read-only).

.. sw_req:: SPI configuration parameter validation
   :id: SWREQ_SPI_002
   :priority: high
   :verification_method: test
   :verification_criteria: Sending any out-of-range clock speed, invalid SPI mode (> 3), or unsupported parameter combination returns a non-zero error status over serial and leaves the previously active SPI configuration unchanged.

   The system shall reject any SPI configuration command containing out-of-range or unsupported parameters with an explicit error response over the serial interface without modifying the active configuration.

.. sw_req:: SPI configuration persistence in non-volatile memory
   :id: SWREQ_SPI_003
   :priority: medium
   :verification_method: test
   :verification_criteria: After saving a valid SPI configuration and cycling power, the restored configuration matches all saved parameters; if non-volatile memory is blank or fails integrity verification, the system loads documented safe default parameters and reports a default-loaded status.

   The system shall store the active SPI configuration in non-volatile memory upon receiving a save command, automatically restore it on power-on or reset, and fall back to safe default parameters if stored data is absent or corrupted.

.. sw_req:: Serial-to-SPI data transmission in Master mode
   :id: SWREQ_SPI_004
   :priority: critical
   :verification_method: test
   :verification_criteria: Sending a Master write command with a 1-byte to 256-byte payload asserts the selected CS line with the configured polarity, clocks out the exact payload bytes in the configured SPI mode, bit order, and reported actual clock frequency (within ±2% tolerance), deasserts CS, and returns an OK status over serial.

   The system shall, when configured in Master mode, transmit payload bytes received in a serial write command onto the SPI bus using the active bus configuration, asserting and deasserting chip-select around the transaction.

.. sw_req:: SPI-to-Serial data reception and full-duplex transfer
   :id: SWREQ_SPI_005
   :priority: critical
   :verification_method: test
   :verification_criteria: In loopback or with a known SPI target response (1 to 256 bytes), the byte sequence returned over the serial interface matches the bytes sampled on MISO bit-for-bit in both full-duplex transfer and read-only operations.

   The system shall capture incoming SPI bytes during full-duplex transfers or read-only commands and return the received payload bytes to the host over the serial interface.

.. sw_req:: SPI Slave mode data exchange
   :id: SWREQ_SPI_006
   :priority: low
   :verification_method: test
   :verification_criteria: When driven by an external SPI Master with a 1-byte to 256-byte transaction, the Slave shifts out the preloaded transmit buffer on MISO and forwards the received MOSI bytes to the serial interface without byte loss.

   The system shall, when configured in Slave mode, respond to external SPI Master transactions using host-preloaded transmit data and forward received SPI frames to the host over the serial interface.

.. sw_req:: SPI transfer timeout and fault handling
   :id: SWREQ_SPI_007
   :priority: high
   :verification_method: test
   :verification_criteria: When a Slave transaction stalls or an underlying SPI transfer fails to complete within the configured timeout (1 ms to 10000 ms), the system aborts the transaction, returns a timeout or bus-error code over serial, and remains responsive to subsequent serial commands.

   The system shall abort any SPI transaction that fails to complete within a configurable timeout period (1 ms to 10000 ms), release the bus interface to an idle state, and report a distinct error status over the serial interface.

.. sw_req:: SPI multiple chip-select line selection
   :id: SWREQ_SPI_008
   :priority: high
   :verification_method: test
   :verification_criteria: Issuing Master transfers targeting at least two distinct CS line indices asserts only the selected CS line with its configured polarity while keeping all unselected CS lines inactive; specifying an out-of-range CS index returns an error code without initiating a bus transfer.

   The system shall support at least two independent chip-select lines in Master mode, allowing each transfer command to specify which chip-select line is asserted while all other chip-select lines remain inactive.

.. sw_req:: SPI configuration read-back and factory reset
   :id: SWREQ_SPI_009
   :priority: medium
   :verification_method: test
   :verification_criteria: Issuing a configuration query command returns the active SPI parameters, actual achieved clock speed, and supported CS line count; issuing a factory reset command restores documented safe defaults in active memory and non-volatile storage, verified both immediately and after a power cycle.

   The system shall provide serial commands to query the active SPI configuration and platform-supported limits (including actual achieved clock frequency and available CS lines) and to restore SPI settings to factory defaults in both active memory and non-volatile storage.