#include "fakeStorageService.h"

DEFINE_FAKE_VALUE_FUNC(StorageService_Status_t, StorageService_readData, uint16_t, uint32_t *);
DEFINE_FAKE_VALUE_FUNC(StorageService_Status_t, StorageService_writeData, uint16_t, uint32_t);
