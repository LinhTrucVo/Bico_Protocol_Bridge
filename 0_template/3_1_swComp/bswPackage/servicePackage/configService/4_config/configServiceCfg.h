// Build time configuration of the config service, see 2_design/configServiceCfg.rst.

#ifndef BPB_CONFIGSERVICECFG_H
#define BPB_CONFIGSERVICECFG_H

//============================================================================
// Parameter: channel mode, 0 = input, 1 = output
//============================================================================
#define BPB_CFG_SRV_CHANNEL_MODE_KEY            (0x0100U)
#define BPB_CFG_SRV_CHANNEL_MODE_MIN            (0U)
#define BPB_CFG_SRV_CHANNEL_MODE_MAX            (1U)
#define BPB_CFG_SRV_CHANNEL_MODE_DEFAULT        (0U)
// Pin whose direction follows the channel mode
#define BPB_CFG_SRV_CHANNEL_PIN                 (2U)

//============================================================================
// Parameter: response timeout in ms
//============================================================================
#define BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY        (0x0101U)
#define BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN        (10U)
#define BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX        (1000U)
#define BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT    (100U)

#endif /* BPB_CONFIGSERVICECFG_H */
