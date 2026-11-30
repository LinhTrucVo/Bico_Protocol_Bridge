//----------------------------------------------------------------------------
// Integration tests of the scope Feature Name 1, see 4_1_integrationTest/index.rst
//----------------------------------------------------------------------------

#include "gtest/gtest.h"

extern "C"
{
#include "configService.h"
#include "storageService.h"
#include "fakeIoPort.h"
}

DEFINE_FFF_GLOBALS;

//----------------------------------------------------------------------------
// Test fixture
//----------------------------------------------------------------------------
class IntegrationTestFeatureName1 : public ::testing::Test
{
protected:
    void SetUp() override
    {
        RESET_FAKE(IoPort_setDirection);
        FFF_RESET_HISTORY();
        IoPort_setDirection_fake.return_val = true;

        // Power on: the storage is empty.
        StorageService_init();
    }

    // Every scenario starts like the system: startup first (chapter 6.3).
    static void startUp()
    {
        ASSERT_EQ(BPB_CFG_SRV_E_OK, ConfigService_init());
    }

    static uint32_t getValue(ConfigService_ParamId_t id)
    {
        uint32_t value = 0U;
        EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_getParameter(id, &value));
        return value;
    }
};

//----------------------------------------------------------------------------
// Startup
//----------------------------------------------------------------------------
// SWIT_FEATURENAME1_001
TEST_F(IntegrationTestFeatureName1, startup_emptyStorage_defaultsAndPinDirectionApplied)
{
    startUp();

    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_MODE_DEFAULT, getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
    ASSERT_EQ(1U, IoPort_setDirection_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_PIN, IoPort_setDirection_fake.arg0_val);
    EXPECT_EQ(BPB_IO_PORT_DIR_INPUT, IoPort_setDirection_fake.arg1_val);
}

// SWIT_FEATURENAME1_002
TEST_F(IntegrationTestFeatureName1, startup_ioPortFails_errorAndDefaultsAvailable)
{
    IoPort_setDirection_fake.return_val = false;

    EXPECT_EQ(BPB_CFG_SRV_E_NOT_OK, ConfigService_init());

    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}

//----------------------------------------------------------------------------
// Configure parameters (chapter 6.1.1) and perform action (chapter 6.1.2)
//----------------------------------------------------------------------------
// SWIT_FEATURENAME1_003
TEST_F(IntegrationTestFeatureName1, configure_validValue_storedAndReturned)
{
    uint32_t stored = 0U;
    startUp();

    EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, 250U));

    EXPECT_EQ(250U, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
    EXPECT_EQ(BPB_STO_SRV_E_OK, StorageService_readData(BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY, &stored));
    EXPECT_EQ(250U, stored);
}

// SWIT_FEATURENAME1_004
TEST_F(IntegrationTestFeatureName1, configure_channelModeThenRestart_outputDirectionApplied)
{
    startUp();
    EXPECT_EQ(BPB_CFG_SRV_E_OK, ConfigService_setParameter(BPB_CFG_SRV_PARAM_CHANNEL_MODE, 1U));
    EXPECT_EQ(1U, IoPort_setDirection_fake.call_count);

    startUp();

    EXPECT_EQ(1U, getValue(BPB_CFG_SRV_PARAM_CHANNEL_MODE));
    ASSERT_EQ(2U, IoPort_setDirection_fake.call_count);
    EXPECT_EQ(BPB_CFG_SRV_CHANNEL_PIN, IoPort_setDirection_fake.arg0_val);
    EXPECT_EQ(BPB_IO_PORT_DIR_OUTPUT, IoPort_setDirection_fake.arg1_val);
}

// SWIT_FEATURENAME1_005
TEST_F(IntegrationTestFeatureName1, configure_invalidValue_rejectedAndNotStored)
{
    uint32_t stored = 0U;
    startUp();

    EXPECT_EQ(BPB_CFG_SRV_E_INVALID_PARAM,
              ConfigService_setParameter(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT, BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX + 1U));

    EXPECT_EQ(BPB_STO_SRV_E_NOT_OK, StorageService_readData(BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY, &stored));
    EXPECT_EQ(BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT, getValue(BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT));
}
