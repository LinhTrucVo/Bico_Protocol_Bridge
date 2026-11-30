configService Unit Verification
###############################
.. One test file per unit: 5_src/<comp><Name>Unit.c is tested in test<Comp><Name>.cpp with its own mock<Comp><Name>.c,
.. built as its own executable. The main unit <comp>Unit.c is tested in test<Comp>.cpp, and if the number of SW Unit larger than one,
.. test<Comp> also test the interactions between multiple SW Units.
.. One section per test file, then one sub-section per function, in the same order as the unit design.
.. One sw_unit_test per test case: the title is the test name in the test file, so each test can be found in both places.
.. Id SWUT_<COMP>_<FUNCTION>_<NNN>, the same id is written as a comment above the TEST_F.
.. :verifies: lists the sw_detail and sw-ifelement items the test case checks.

..  list-table::
   :header-rows: 1
   :widths: 30 30 20 20

   * - Unit
     - Test file
     - Mock
     - Fixture
   * - ``5_src/configServiceUnit.c``
     - ``testConfigService.cpp``
     - ``mockConfigService.c``
     - ``ConfigServiceTest``

..
   Test doubles: code that replaces what the unit under test depends on or hides, each kind in its own folder of 6_test/gtest.

   - Fake (fake/): replaces a function of another component that the unit calls. The test sets its return value
     or behaviour and checks how often and with which arguments it was called. Written with fff
     (DECLARE_FAKE_* / DEFINE_FAKE_*). For a driver, the HAL fake also reads the expected calls from JSON data.
     Example: fake/fakeStorageService.c fakes StorageService_readData() and StorageService_writeData(),
     fake/fakeIoPort.c fakes the HAL function IoPort_setDirection().
   - Mock (mock/): gives the test access to the inside of the unit under test. It includes 5_src/<comp>Unit.c and
     provides functions to read or reset its static data. It does not replace another component.
     Example: mock/mockConfigService.c, MockConfigService_reset() resets paramValue and isInitialized before each test.
   - Stub (stub/): the simplest replacement, a declaration or a function with a fixed result, no control and
     no check by the test. Used when the test only needs the code to compile or link.
     Example: none in this component, every header it needs exists.

testConfigService.cpp
*********************
Tests of the unit ``configServiceUnit.c``.

ConfigService_init
==================
..  sw_unit_test:: init_storedValuesInRange_usesStoredValues
    :id: SWUT_CFG_SRV_INIT_001
    :verifies: SWDD_CFG_SRV_INIT, SWIFE_CFG_SRV_INIT, SWDD_CFG_SRV_ISINRANGE, SWDD_CFG_SRV_SEQUENCE
    :verification_method: test
    :verification_result: not_run

    **Method:** equivalence partitioning.
    **Expected result:** the stored values are used, each key is read once, in table order.

..  sw_unit_test:: init_storageFails_usesDefaults
    :id: SWUT_CFG_SRV_INIT_002
    :verifies: SWDD_CFG_SRV_INIT, SWIFE_CFG_SRV_INIT, SWDD_CFG_SRV_PARAMTABLE
    :verification_method: test
    :verification_result: not_run

    **Method:** error guessing.
    **Expected result:** the default values are used, ``BPB_CFG_SRV_E_OK`` is returned.

..  sw_unit_test:: init_storedValuesOutOfRange_usesDefaults
    :id: SWUT_CFG_SRV_INIT_003
    :verifies: SWDD_CFG_SRV_INIT, SWDD_CFG_SRV_ISINRANGE, SWDD_CFG_SRV_PARAMTABLE
    :verification_method: test
    :verification_result: not_run

    **Method:** boundary value analysis, ``_MAX + 1`` and ``_MIN - 1``.
    **Expected result:** the default values are used.

..  sw_unit_test:: init_storedChannelMode_setsPinDirectionAfterLoad
    :id: SWUT_CFG_SRV_INIT_004
    :verifies: SWDD_CFG_SRV_INIT, SWIFE_CFG_SRV_INIT, SWDD_CFG_SRV_SEQUENCE
    :verification_method: test
    :verification_result: not_run

    **Method:** equivalence partitioning.
    **Expected result:** ``IoPort_setDirection()`` is called once with ``BPB_CFG_SRV_CHANNEL_PIN``
    and the loaded channel mode, after the parameters are read.

..  sw_unit_test:: init_ioPortFails_returnsNotOkAndIsReady
    :id: SWUT_CFG_SRV_INIT_005
    :verifies: SWDD_CFG_SRV_INIT, SWIFE_CFG_SRV_INIT, SWDD_CFG_SRV_STATEMACHINE
    :verification_method: test
    :verification_result: not_run

    **Method:** error guessing, the IO port fake returns ``false``.
    **Expected result:** ``BPB_CFG_SRV_E_NOT_OK``, the parameters can still be read.

ConfigService_setParameter
==========================
..  sw_unit_test:: setParameter_beforeInit_returnsNotInit
    :id: SWUT_CFG_SRV_SETPARAMETER_001
    :verifies: SWDD_CFG_SRV_SETPARAMETER, SWIFE_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_STATEMACHINE
    :verification_method: test
    :verification_result: not_run

    **Method:** state transition.
    **Expected result:** ``BPB_CFG_SRV_E_NOT_INIT``, the storage service is not called.

..  sw_unit_test:: setParameter_valueAtMinAndMax_storesAndReturnsOk
    :id: SWUT_CFG_SRV_SETPARAMETER_002
    :verifies: SWDD_CFG_SRV_SETPARAMETER, SWIFE_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_ISINRANGE, SWDD_CFG_SRV_PARAMTABLE, SWDD_CFG_SRV_SEQUENCE
    :verification_method: test
    :verification_result: not_run

    **Method:** boundary value analysis, ``_MIN`` and ``_MAX``.
    **Expected result:** ``BPB_CFG_SRV_E_OK``, key and value are written, the RAM copy holds the new value.

..  sw_unit_test:: setParameter_valueBelowMin_returnsInvalidParam
    :id: SWUT_CFG_SRV_SETPARAMETER_003
    :verifies: SWDD_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_ISINRANGE, SWDD_CFG_SRV_PARAMTABLE
    :verification_method: test
    :verification_result: not_run

    **Method:** boundary value analysis, ``_MIN - 1``.
    **Expected result:** ``BPB_CFG_SRV_E_INVALID_PARAM``, nothing written, value unchanged.

..  sw_unit_test:: setParameter_valueAboveMax_returnsInvalidParam
    :id: SWUT_CFG_SRV_SETPARAMETER_004
    :verifies: SWDD_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_ISINRANGE, SWDD_CFG_SRV_PARAMTABLE
    :verification_method: test
    :verification_result: not_run

    **Method:** boundary value analysis, ``_MAX + 1``.
    **Expected result:** ``BPB_CFG_SRV_E_INVALID_PARAM``, nothing written, value unchanged.

..  sw_unit_test:: setParameter_unknownId_returnsInvalidParam
    :id: SWUT_CFG_SRV_SETPARAMETER_005
    :verifies: SWDD_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_ISVALIDID
    :verification_method: test
    :verification_result: not_run

    **Method:** equivalence partitioning, id ``BPB_CFG_SRV_PARAM_COUNT``.
    **Expected result:** ``BPB_CFG_SRV_E_INVALID_PARAM``, the storage service is not called.

..  sw_unit_test:: setParameter_storageFails_returnsNotOkAndKeepsValue
    :id: SWUT_CFG_SRV_SETPARAMETER_006
    :verifies: SWDD_CFG_SRV_SETPARAMETER, SWIFE_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_SEQUENCE
    :verification_method: test
    :verification_result: not_run

    **Method:** error guessing, the storage fake returns ``BPB_STO_SRV_E_NOT_OK``.
    **Expected result:** ``BPB_CFG_SRV_E_NOT_OK``, the RAM copy is unchanged.

ConfigService_getParameter
==========================
..  sw_unit_test:: getParameter_beforeInit_returnsNotInit
    :id: SWUT_CFG_SRV_GETPARAMETER_001
    :verifies: SWDD_CFG_SRV_GETPARAMETER, SWIFE_CFG_SRV_GETPARAMETER, SWDD_CFG_SRV_STATEMACHINE
    :verification_method: test
    :verification_result: not_run

    **Method:** state transition.
    **Expected result:** ``BPB_CFG_SRV_E_NOT_INIT``.

..  sw_unit_test:: getParameter_nullPointer_returnsInvalidParam
    :id: SWUT_CFG_SRV_GETPARAMETER_002
    :verifies: SWDD_CFG_SRV_GETPARAMETER, SWIFE_CFG_SRV_GETPARAMETER
    :verification_method: test
    :verification_result: not_run

    **Method:** error guessing.
    **Expected result:** ``BPB_CFG_SRV_E_INVALID_PARAM``.

..  sw_unit_test:: getParameter_unknownId_returnsInvalidParamAndKeepsOutput
    :id: SWUT_CFG_SRV_GETPARAMETER_003
    :verifies: SWDD_CFG_SRV_GETPARAMETER, SWDD_CFG_SRV_ISVALIDID
    :verification_method: test
    :verification_result: not_run

    **Method:** equivalence partitioning, id ``BPB_CFG_SRV_PARAM_COUNT``.
    **Expected result:** ``BPB_CFG_SRV_E_INVALID_PARAM``, ``*pValue`` unchanged.

..  sw_unit_test:: getParameter_afterInit_doesNotAccessStorage
    :id: SWUT_CFG_SRV_GETPARAMETER_004
    :verifies: SWDD_CFG_SRV_GETPARAMETER, SWIFE_CFG_SRV_GETPARAMETER, SWDD_CFG_SRV_SEQUENCE
    :verification_method: test
    :verification_result: not_run

    **Method:** equivalence partitioning.
    **Expected result:** the value comes from the RAM copy, the storage service is not read.
