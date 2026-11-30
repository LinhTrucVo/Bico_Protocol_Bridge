// Implementation of the config service, see 2_design/configServiceComp.rst.

//============================================================================
// Dependencies
//============================================================================
#include <stddef.h>
#include "configService.h"
#include "storageService.h"
#include "ioDriverPorting.h"

//============================================================================
// Local Types
//============================================================================
typedef struct
{
    uint16_t key;
    uint32_t min;
    uint32_t max;
    uint32_t defaultValue;
} ConfigService_ParamInfo_t;

//============================================================================
// Variables
//============================================================================
static const ConfigService_ParamInfo_t paramTable[BPB_CFG_SRV_PARAM_COUNT] =
{
    { BPB_CFG_SRV_CHANNEL_MODE_KEY, BPB_CFG_SRV_CHANNEL_MODE_MIN,
      BPB_CFG_SRV_CHANNEL_MODE_MAX, BPB_CFG_SRV_CHANNEL_MODE_DEFAULT },
    { BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY, BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN,
      BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX, BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT }
};

static uint32_t paramValue[BPB_CFG_SRV_PARAM_COUNT];
static bool isInitialized = false;

//============================================================================
// Local Function Prototypes
//============================================================================
static bool ConfigService_isValidId(ConfigService_ParamId_t id);
static bool ConfigService_isInRange(ConfigService_ParamId_t id, uint32_t value);

//============================================================================
// Public Function Implementations
//============================================================================
ConfigService_Status_t ConfigService_init(void)
{
    ConfigService_Status_t status = BPB_CFG_SRV_E_OK;
    uint32_t id;
    uint32_t data;

    for (id = 0U; id < (uint32_t)BPB_CFG_SRV_PARAM_COUNT; id++)
    {
        data = 0U;
        if ((StorageService_readData(paramTable[id].key, &data) == BPB_STO_SRV_E_OK) &&
            ConfigService_isInRange((ConfigService_ParamId_t)id, data))
        {
            paramValue[id] = data;
        }
        else
        {
            paramValue[id] = paramTable[id].defaultValue;
        }
    }

    if (!IoPort_setDirection(BPB_CFG_SRV_CHANNEL_PIN, (uint8_t)paramValue[BPB_CFG_SRV_PARAM_CHANNEL_MODE]))
    {
        status = BPB_CFG_SRV_E_NOT_OK;
    }

    isInitialized = true;
    return status;
}

ConfigService_Status_t ConfigService_setParameter(ConfigService_ParamId_t id, uint32_t value)
{
    ConfigService_Status_t status;

    if (!isInitialized)
    {
        status = BPB_CFG_SRV_E_NOT_INIT;
    }
    else if (!ConfigService_isValidId(id) || !ConfigService_isInRange(id, value))
    {
        status = BPB_CFG_SRV_E_INVALID_PARAM;
    }
    else if (StorageService_writeData(paramTable[id].key, value) != BPB_STO_SRV_E_OK)
    {
        status = BPB_CFG_SRV_E_NOT_OK;
    }
    else
    {
        paramValue[id] = value;
        status = BPB_CFG_SRV_E_OK;
    }

    return status;
}

ConfigService_Status_t ConfigService_getParameter(ConfigService_ParamId_t id, uint32_t *pValue)
{
    ConfigService_Status_t status;

    if (!isInitialized)
    {
        status = BPB_CFG_SRV_E_NOT_INIT;
    }
    else if (!ConfigService_isValidId(id) || (pValue == NULL))
    {
        status = BPB_CFG_SRV_E_INVALID_PARAM;
    }
    else
    {
        *pValue = paramValue[id];
        status = BPB_CFG_SRV_E_OK;
    }

    return status;
}

//============================================================================
// Local Function Implementations
//============================================================================
static bool ConfigService_isValidId(ConfigService_ParamId_t id)
{
    return ((uint32_t)id < (uint32_t)BPB_CFG_SRV_PARAM_COUNT);
}

static bool ConfigService_isInRange(ConfigService_ParamId_t id, uint32_t value)
{
    return ((value >= paramTable[id].min) && (value <= paramTable[id].max));
}
