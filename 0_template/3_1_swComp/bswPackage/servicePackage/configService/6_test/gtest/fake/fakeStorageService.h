// fff fakes of the storage service API used by the config service.

#ifndef BPB_FAKESTORAGESERVICE_H
#define BPB_FAKESTORAGESERVICE_H

#include "fff.h"
#include "storageService.h"

DECLARE_FAKE_VALUE_FUNC(StorageService_Status_t, StorageService_readData, uint16_t, uint32_t *);
DECLARE_FAKE_VALUE_FUNC(StorageService_Status_t, StorageService_writeData, uint16_t, uint32_t);

#endif /* BPB_FAKESTORAGESERVICE_H */
