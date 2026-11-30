storageService Software Component
#################################
.. Template: a minimal real component, so the integration test (4_1_integrationTest) runs real code down to the HAL.
.. It has only 3_inc, 4_config and 5_src. A project component has every folder of ../configService.

The storage service is the service component of the BSW that stores 32 bit values under a 16 bit key.
Its purpose is to give the other services one interface to the non-volatile data, see ``SWARCH_STO_SRV``.

Template simplification: the values are kept in a RAM table of ``BPB_STO_SRV_ENTRY_COUNT`` entries
(``4_config/storageServiceCfg.h``) and ``StorageService_init()`` erases them.
In a project the storage service writes them through the storage driver.

..  list-table::
   :header-rows: 1
   :widths: 40 60

   * - Function
     - Behaviour
   * - ``StorageService_init()``
     - Erases every key.
   * - ``StorageService_readData(key, pData)``
     - ``BPB_STO_SRV_E_OK`` and the value, or ``BPB_STO_SRV_E_NOT_OK`` if the key was never written.
   * - ``StorageService_writeData(key, data)``
     - ``BPB_STO_SRV_E_OK``, or ``BPB_STO_SRV_E_NOT_OK`` if the key is new and the table is full.
