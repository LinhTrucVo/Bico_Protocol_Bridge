#include "mockConfigService.h"

// Included to reach the static data of the unit under test.
#include "configServiceUnit.c"

void MockConfigService_reset(void)
{
    uint32_t id;

    for (id = 0U; id < (uint32_t)BPB_CFG_SRV_PARAM_COUNT; id++)
    {
        paramValue[id] = 0U;
    }
    isInitialized = false;
}
