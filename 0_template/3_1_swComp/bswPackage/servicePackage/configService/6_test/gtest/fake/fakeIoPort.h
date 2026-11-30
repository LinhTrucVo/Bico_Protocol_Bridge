// fff fake of the IO driver HAL (port) API used by the config service.

#ifndef BPB_FAKEIOPORT_H
#define BPB_FAKEIOPORT_H

#include "fff.h"
#include "ioDriverPorting.h"

DECLARE_FAKE_VALUE_FUNC(bool, IoPort_setDirection, uint8_t, uint8_t);

#endif /* BPB_FAKEIOPORT_H */
