// Public interface of the storage service: 32 bit values stored under a 16 bit key.

#ifndef BPB_STORAGESERVICE_H
#define BPB_STORAGESERVICE_H

#include <stdint.h>

typedef enum
{
    BPB_STO_SRV_E_OK = 0,
    BPB_STO_SRV_E_NOT_OK
} StorageService_Status_t;

// Erases every key. Called once at startup, before the components that use the storage service.
void StorageService_init(void);
// Returns BPB_STO_SRV_E_NOT_OK if the key was never written or pData is NULL.
StorageService_Status_t StorageService_readData(uint16_t key, uint32_t *pData);
// Returns BPB_STO_SRV_E_NOT_OK if the key is new and no entry is free.
StorageService_Status_t StorageService_writeData(uint16_t key, uint32_t data);

#endif /* BPB_STORAGESERVICE_H */
