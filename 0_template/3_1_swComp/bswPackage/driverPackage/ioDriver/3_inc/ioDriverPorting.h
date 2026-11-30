// HAL (port) API of the IO driver, implemented by the hardware workspace with the vendor SDK.
// Template: only this header of the IO driver exists, configService calls it directly as an example of a HAL call.

#ifndef BPB_IODRIVERPORTING_H
#define BPB_IODRIVERPORTING_H

#include <stdbool.h>
#include <stdint.h>

#define BPB_IO_PORT_DIR_INPUT     (0U)
#define BPB_IO_PORT_DIR_OUTPUT    (1U)

// direction: BPB_IO_PORT_DIR_INPUT or BPB_IO_PORT_DIR_OUTPUT. Returns false on a hardware failure.
bool IoPort_setDirection(uint8_t pin, uint8_t direction);

#endif /* BPB_IODRIVERPORTING_H */
