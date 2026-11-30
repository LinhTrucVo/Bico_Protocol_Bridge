//----------------------------------------------------------------------------
// Unit tests of the config service, see 6_test/gtest/index.rst
//----------------------------------------------------------------------------

#include "gtest/gtest.h"

extern "C"
{
#include "configService.h"
#include "fakeStorageService.h"
#include "fakeIoPort.h"
#include "mockConfigService.h"
}

DEFINE_FFF_GLOBALS;

//----------------------------------------------------------------------------
// Storage content returned by the readData fake
//----------------------------------------------------------------------------
static uint32_t storedChannelMode;
static uint32_t storedResponseTimeout;

static StorageService_Status_t readDataFromStorage(uint16_t key, uint32_t *pData)
{
    *pData = (key == BPB_CFG_SRV_CHANNEL_MODE_KEY) ? storedChannelMode : storedResponseTimeout;
    return BPB_STO_SRV_E_OK;
}

//----------------------------------------------------------------------------
// Test fixture
//----------------------------------------------------------------------------
class ConfigServiceTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        RESET_FAKE(StorageService_readData);
        RESET_FAKE(StorageService_writeData);
        RESET_FAKE(IoPort_setDirection);
        FFF_RESET_HISTORY();
        MockConfigService_reset();

        storedChannelMode = BPB_CFG_SRV_CHANNEL_MODE_DEFAULT;
        storedResponseTimeout = BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT;
        StorageService_readData_fake.custom_fake = readDataFromStorage;
        StorageService_writeData_fake.return_val = BPB_STO_SRV_E_OK;
        IoPort_setDirection_fake.return_val = true;
    }

    static uint32_t getValue(ConfigService_ParamId_t id)
    {
        uint32_t value = 0U;
        EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_getParameter(id, &value));
        return value;
    }
};

//----------------------------------------------------------------------------
// ConfigService_init
//----------------------------------------------------------------------------
// SWUT_CFG_SRV_INIT_001
TEST_F(ConfigServiceTest, init_storedValuesInRange_usesStoredValues)
{
    storedChannelMode = BPB_CFG_SRV_CHANNEL_MODE_MAX;
    storedResponseTimeout = 500U;

    EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_init());

    EXPECT_EQ(2U, StorageService_readData_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_KEY, StorageService_readData_fake.arg0_history[0]);
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY, StorageService_readData_fake.arg0_history[1]);
    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_MAX, getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE));
    EXPECT_EQ(500U, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

// SWUT_CFG_SRV_INIT_002
TEST_F(ConfigServiceTest, init_storageFails_usesDefaults)
{
    StorageService_readData_fake.custom_fake = nullptr;
    StorageService_readData_fake.return_val = BPB_STO_SRV_E_NOT_OK;

    EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_init());

    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_DEFAULT, getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

// SWUT_CFG_SRV_INIT_003
TEST_F(ConfigServiceTest, init_storedValuesOutOfRange_usesDefaults)
{
    storedChannelMode = BPB_CFG_SRV_CHANNEL_MODE_MAX + 1U;
    storedResponseTimeout = BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN - 1U;

    EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_init());

    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_DEFAULT, getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

// SWUT_CFG_SRV_INIT_004
TEST_F(ConfigServiceTest, init_storedChannelMode_setsPinDirectionAfterLoad)
{
    storedChannelMode = BPB_CFG_SRV_CHANNEL_MODE_MAX;

    EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_init());

    ASSERT_EQ(1U, IoPort_setDirection_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_PIN, IoPort_setDirection_fake.arg0_val);
    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_MAX, IoPort_setDirection_fake.arg1_val);
    EXPECT_EQ((void *)StorageService_readData, fff.call_history[0]);
    EXPECT_EQ((void *)IoPort_setDirection, fff.call_history[2]);
}

// SWUT_CFG_SRV_INIT_005
TEST_F(ConfigServiceTest, init_ioPortFails_returnsNotOkAndIsReady)
{
    IoPort_setDirection_fake.return_val = false;

    EXPECT_EQ(BPB_CFG_SRV_E_NOT_OK, ConfigService_init());

    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_DEFAULT, getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE));
}

//----------------------------------------------------------------------------
// ConfigService_setParameter
//----------------------------------------------------------------------------
// SWUT_CFG_SRV_SETPARAMETER_001
TEST_F(ConfigServiceTest, setParameter_beforeInit_returnsNotInit)
{
    EXPECT_EQ(BPB_CFG_SRV_E_NOT_INIT, ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, 500U));
    EXPECT_EQ(0U, StorageService_writeData_fake.call_count);
}

// SWUT_CFG_SRV_SETPARAMETER_002
TEST_F(ConfigServiceTest, setParameter_valueAtMinAndMax_storesAndReturnsOk)
{
    ConfigService_init();

    EXPECT_EQ(BPB_CFG_SRV_E_OK,
              ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));

    EXPECT_EQ(BPB_CFG_SRV_E_OK,
              ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));

    EXPECT_EQ(2U, StorageService_writeData_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY, StorageService_writeData_fake.arg0_val);
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX, StorageService_writeData_fake.arg1_val);
}

// SWUT_CFG_SRV_SETPARAMETER_003
TEST_F(ConfigServiceTest, setParameter_valueBelowMin_returnsInvalidParam)
{
    ConfigService_init();

    EXPECT_EQ(BPB_CFG_SRV_E_INVALID_PARAM,
              ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN - 1U));
    EXPECT_EQ(0U, StorageService_writeData_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

// SWUT_CFG_SRV_SETPARAMETER_004
TEST_F(ConfigServiceTest, setParameter_valueAboveMax_returnsInvalidParam)
{
    ConfigService_init();

    EXPECT_EQ(BPB_CFG_SRV_E_INVALID_PARAM,
              ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX + 1U));
    EXPECT_EQ(0U, StorageService_writeData_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

// SWUT_CFG_SRV_SETPARAMETER_005
TEST_F(ConfigServiceTest, setParameter_unknownId_returnsInvalidParam)
{
    ConfigService_init();

    EXPECT_EQ(BPB_CFG_SRV_E_INVALID_PARAM, ConfigService_setParameter(BPB_CFG_SRV_PARAM_COUNT, 0U));
    EXPECT_EQ(0U, StorageService_writeData_fake.call_count);
}

// SWUT_CFG_SRV_SETPARAMETER_006
TEST_F(ConfigServiceTest, setParameter_storageFails_returnsNotOkAndKeepsValue)
{
    ConfigService_init();
    StorageService_writeData_fake.return_val = BPB_STO_SRV_E_NOT_OK;

    EXPECT_EQ(BPB_CFG_SRV_E_NOT_OK, ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, 500U));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

//----------------------------------------------------------------------------
// ConfigService_getParameter
//----------------------------------------------------------------------------
// SWUT_CFG_SRV_GETPARAMETER_001
TEST_F(ConfigServiceTest, getParameter_beforeInit_returnsNotInit)
{
    uint32_t value = 0U;

    EXPECT_EQ(BPB_CFG_SRV_E_NOT_INIT, ConfigService_getParameter(BPB_CFG_SRV_PARAM_CHANNEL_MODE, &value));
}

// SWUT_CFG_SRV_GETPARAMETER_002
TEST_F(ConfigServiceTest, getParameter_nullPointer_returnsInvalidParam)
{
    ConfigService_init();

    EXPECT_EQ(BPB_CFG_SRV_E_INVALID_PARAM, ConfigService_getParameter(BPB_CFG_SRV_PARAM_CHANNEL_MODE, nullptr));
}

// SWUT_CFG_SRV_GETPARAMETER_003
TEST_F(ConfigServiceTest, getParameter_unknownId_returnsInvalidParamAndKeepsOutput)
{
    uint32_t value = 0xFFFFFFFFU;
    ConfigService_init();

    EXPECT_EQ(BPB_CFG_SRV_E_INVALID_PARAM, ConfigService_getParameter(BPB_CFG_SRV_PARAM_COUNT, &value));
    EXPECT_EQ(0xFFFFFFFFU, value);
}

// SWUT_CFG_SRV_GETPARAMETER_004
TEST_F(ConfigServiceTest, getParameter_afterInit_doesNotAccessStorage)
{
    ConfigService_init();
    const unsigned int readCount = StorageService_readData_fake.call_count;

    (void)getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE);

    EXPECT_EQ(readCount, StorageService_readData_fake.call_count);
}
