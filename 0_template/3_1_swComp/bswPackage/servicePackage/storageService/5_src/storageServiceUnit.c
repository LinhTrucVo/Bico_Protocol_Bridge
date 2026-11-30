// Implementation of the storage service.
// Template: the values are kept in a RAM table. In a project they are written through the storage driver.

#include <stdbool.h>
#include <stddef.h>
#include "storageService.h"
#include "storageServiceCfg.h"

typedef struct
{
    bool used;
    uint16_t key;
    uint32_t data;
} StorageService_Entry_t;

static StorageService_Entry_t entry[BPB_STO_SRV_ENTRY_COUNT];

static StorageService_Entry_t *StorageService_findEntry(uint16_t key);

void StorageService_init(void)
{
    uint32_t i;

    for (i = 0U; i < BPB_STO_SRV_ENTRY_COUNT; i++)
    {
        entry[i].used = false;
        entry[i].key = 0U;
        entry[i].data = 0U;
    }
}

StorageService_Status_t StorageService_readData(uint16_t key, uint32_t *pData)
{
    StorageService_Status_t status = BPB_STO_SRV_E_NOT_OK;
    const StorageService_Entry_t *pEntry = StorageService_findEntry(key);

    if ((pEntry != NULL) && (pData != NULL))
    {
        *pData = pEntry->data;
        status = BPB_STO_SRV_E_OK;
    }

    return status;
}

StorageService_Status_t StorageService_writeData(uint16_t key, uint32_t data)
{
    StorageService_Status_t status = BPB_STO_SRV_E_NOT_OK;
    StorageService_Entry_t *pEntry = StorageService_findEntry(key);
    uint32_t i;

    for (i = 0U; (pEntry == NULL) && (i < BPB_STO_SRV_ENTRY_COUNT); i++)
    {
        if (!entry[i].used)
        {
            pEntry = &entry[i];
        }
    }

    if (pEntry != NULL)
    {
        pEntry->used = true;
        pEntry->key = key;
        pEntry->data = data;
        status = BPB_STO_SRV_E_OK;
    }

    return status;
}

static StorageService_Entry_t *StorageService_findEntry(uint16_t key)
{
    StorageService_Entry_t *pEntry = NULL;
    uint32_t i;

    for (i = 0U; (pEntry == NULL) && (i < BPB_STO_SRV_ENTRY_COUNT); i++)
    {
        if (entry[i].used && (entry[i].key == key))
        {
            pEntry = &entry[i];
        }
    }

    return pEntry;
}
