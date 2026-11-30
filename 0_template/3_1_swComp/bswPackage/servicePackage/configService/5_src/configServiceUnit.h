// Public types and functions of the config service unit, included by configService.h.

#ifndef BPB_CONFIGSERVICEUNIT_H
#define BPB_CONFIGSERVICEUNIT_H

//============================================================================
// Dependencies
//============================================================================
#include <stdint.h>
#include <stdbool.h>
#include "configServiceCfg.h"

//============================================================================
// Public Types
//============================================================================
typedef enum
{
    BPB_CFG_SRV_E_OK = 0,
    BPB_CFG_SRV_E_NOT_OK,
    BPB_CFG_SRV_E_INVALID_PARAM,
    BPB_CFG_SRV_E_NOT_INIT
} ConfigService_Status_t;

typedef enum
{
    BPB_CFG_SRV_PARAM_CHANNEL_MODE = 0,
    BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT,
    BPB_CFG_SRV_PARAM_COUNT
} ConfigService_ParamId_t;

//============================================================================
// Public Functions
//============================================================================
ConfigService_Status_t ConfigService_init(void);
ConfigService_Status_t ConfigService_setParameter(ConfigService_ParamId_t id, uint32_t value);
ConfigService_Status_t ConfigService_getParameter(ConfigService_ParamId_t id, uint32_t *pValue);

#endif /* BPB_CONFIGSERVICEUNIT_H */
