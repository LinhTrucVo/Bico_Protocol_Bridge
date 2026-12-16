Serial To Analog
################

Feature description
*******************
The Serial to Analog feature enables a host connected over a serial interface to configure multi-channel analog-to-digital conversion (ADC) parameters, acquire raw ADC counts on demand, continuously, or on threshold crossings, and persist channel configurations in non-volatile memory across power cycles.

User benefits
*************
Users can monitor analog sensors (such as temperature sensors, potentiometers, and voltage dividers) directly from a serial host without designing custom analog acquisition firmware. Exposing raw ADC counts with independent per-channel sampling rate, resolution, hardware/software averaging, and threshold triggering reduces development time and gives host applications full control over signal processing.

..  uml:: userBenefit.puml

Use case
********
1. The host connects to the device over the serial interface.
2. The host configures one or more analog input channels independently—setting sampling rate, resolution, averaging count, and trigger mode (on-demand, continuous, or threshold-based)—enables the desired channels, and optionally saves the configuration to non-volatile memory.
3. The host requests on-demand conversions or receives streamed/threshold-triggered raw ADC readings tagged with channel identifiers over the serial interface.

..  uml:: useCase.puml

Supported functions include:

- Independent per-channel analog input configuration: sampling rate (1 SPS to 10 kSPS baseline), resolution (8-bit, 10-bit, 12-bit), averaging mode (1, 4, 8, 16, 32 samples), and trigger mode (on-demand, continuous, threshold-based).
- Individual channel enable and disable control for multi-channel acquisition.
- Raw ADC count transmission over the serial interface (0–255 for 8-bit, 0–1023 for 10-bit, 0–4095 for 12-bit) and full-scale reference voltage (mV) query for host-side voltage conversion.
- Threshold monitoring using raw ADC counts with configurable hysteresis to prevent noisy-signal re-triggering.
- Active configuration read-back (including available channel count), non-volatile persistence across power cycles, and factory reset.

Requirements
************

.. sw_req:: Per-channel ADC parameter configuration
   :id: SWREQ_ANALOG_001
   :priority: high
   :verification_method: test
   :verification_criteria: Sending a channel configuration command with any supported sampling rate (1 SPS to 10 kSPS baseline), resolution (8, 10, or 12 bits), averaging count (1, 4, 8, 16, or 32 samples), and trigger mode (on-demand, continuous, or threshold) returns an OK response and applies the settings only to the targeted channel.

   The system shall accept serial configuration commands to independently configure each analog input channel's sampling rate (1 SPS to 10 kSPS baseline, scheduled per channel across multiplexed inputs as needed), resolution (8-bit, 10-bit, or 12-bit), sample averaging count (1, 4, 8, 16, or 32 samples), and trigger mode (on-demand, continuous, or threshold-based).

.. sw_req:: Individual analog channel enable and disable
   :id: SWREQ_ANALOG_002
   :priority: high
   :verification_method: test
   :verification_criteria: Enabling or disabling any individual channel returns an OK status, starts or stops acquisition on that channel, and does not interrupt or alter ongoing conversions on other enabled channels.

   The system shall allow each analog input channel to be independently enabled or disabled via serial command without disrupting active conversions on other channels.

.. sw_req:: On-demand raw ADC reading
   :id: SWREQ_ANALOG_003
   :priority: critical
   :verification_method: test
   :verification_criteria: Applying known reference voltages (0%, 50%, and 100% of full-scale input) to an enabled channel and issuing an on-demand read command returns raw ADC counts within the valid range (0 to 2^N - 1 for configured bit depth N) matching the expected ideal code within ±2 LSB (excluding external reference tolerance).

   The system shall, upon receiving an on-demand read command for an enabled channel, perform conversion using the channel's configured resolution and averaging count and transmit the raw ADC count (0 to 2^N - 1) over the serial interface.

.. sw_req:: Continuous multi-channel ADC acquisition and streaming
   :id: SWREQ_ANALOG_004
   :priority: high
   :verification_method: test
   :verification_criteria: With two or more channels enabled in continuous mode within the 1 SPS to 10 kSPS baseline, the system transmits channel-tagged raw ADC counts at each channel's configured sampling rate (within ±5% timing tolerance); if the configured aggregate rate exceeds serial transmission bandwidth, the system reports an overrun/dropped-sample status flag rather than silently corrupting frames.

   The system shall continuously sample all enabled channels configured in continuous mode at their configured sampling rates (within the 1 SPS to 10 kSPS baseline), transmit channel-tagged raw ADC counts over the serial interface, and report a buffer-overrun indicator if sample production exceeds serial throughput.

.. sw_req:: Threshold-triggered ADC sampling with hysteresis
   :id: SWREQ_ANALOG_005
   :priority: medium
   :verification_method: test
   :verification_criteria: Configuring lower and/or upper raw ADC count thresholds and a non-negative hysteresis band (in raw ADC counts) on a channel and sweeping the analog input across the threshold triggers a single threshold-event frame containing the channel ID and raw ADC count; small oscillations within the hysteresis band do not re-trigger events until the signal exits the hysteresis region.

   The system shall support configuring lower and/or upper raw ADC count thresholds and a hysteresis band (in raw ADC counts) per channel, triggering sampling and serial transmission of the raw ADC count whenever the channel's measured value crosses a configured threshold outside the hysteresis deadband.

.. sw_req:: Multi-channel isolation and crosstalk limits
   :id: SWREQ_ANALOG_006
   :priority: medium
   :verification_method: test
   :verification_criteria: With low-impedance signal sources (<= 10 kOhm), driving channel A with a full-scale step input while channel B is held at mid-scale produces a measured deviation on channel B of no more than ±2 LSB at 12-bit resolution during multi-channel scanning.

   The system shall schedule multi-channel ADC sampling with sufficient multiplexer settling time between channel switches so that channel-to-channel crosstalk does not exceed ±2 LSB at 12-bit resolution for source impedances up to 10 kOhm.

.. sw_req:: ADC configuration persistence in non-volatile memory
   :id: SWREQ_ANALOG_007
   :priority: medium
   :verification_method: test
   :verification_criteria: After saving per-channel ADC configurations and cycling power, all saved channel parameters and enable states are restored; if non-volatile memory is blank or corrupted, the system loads documented safe default parameters with all channels disabled and reports a default-loaded status.

   The system shall store active per-channel ADC configurations in non-volatile memory upon receiving a save command, automatically restore them on power-on or reset, and fall back to safe defaults (all channels disabled) if stored data is absent or corrupted.

.. sw_req:: ADC parameter validation and error handling
   :id: SWREQ_ANALOG_008
   :priority: high
   :verification_method: test
   :verification_criteria: Sending an invalid channel ID, unsupported resolution/averaging/sampling rate, invalid threshold or hysteresis range (lower >= upper when both enabled), or an on-demand read for a disabled channel returns a distinct non-zero error code over serial without modifying active channel configurations.

   The system shall validate all ADC configuration and read commands and return an explicit error response over the serial interface for invalid channel identifiers, out-of-range parameters, or read requests targeting disabled channels without altering active configurations.

.. sw_req:: ADC full-scale reference and input range query
   :id: SWREQ_ANALOG_009
   :priority: high
   :verification_method: test
   :verification_criteria: Issuing a channel range query command returns the channel's nominal full-scale input voltage in millivolts (mV) and maximum raw count (2^N - 1) matching the active resolution and attenuation/range setting; on platforms supporting programmable input attenuation, changing the range updates the reported full-scale voltage accordingly.

   The system shall provide a serial command to query each analog channel's nominal full-scale input voltage (in mV) and maximum raw ADC count—and optionally select input attenuation where supported by the target platform—enabling, so that the host-side can perform conversion from raw counts to engineering voltage units.

.. sw_req:: ADC configuration read-back and factory reset
   :id: SWREQ_ANALOG_010
   :priority: medium
   :verification_method: test
   :verification_criteria: Issuing a configuration query command returns the active per-channel ADC settings and platform-supported channel count; issuing a factory reset command restores safe defaults (all channels disabled) in active memory and non-volatile storage, verified immediately and after a power cycle.

   The system shall provide serial commands to query active per-channel ADC configurations and platform-supported channel count, and to restore all ADC settings to safe defaults (all channels disabled) in both active memory and non-volatile storage.
