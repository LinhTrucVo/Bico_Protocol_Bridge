Software Integration Test
#########################
.. Integration test (SWE.5): the real components of 3_1_swComp are built together and tested through their public API.
.. It verifies that the integrated components follow the architecture (chapter 5.3 interfaces, chapter 6 runtime view)
.. and the detailed design. Unit tests (6_test of each component) test one unit alone, with its neighbours faked.
..
.. Rules:
..   - Real sources of every integrated component, no mock (no access to static data): only the public API is used.
..   - Only code outside of 3_1_swComp is faked: the HAL (implemented in the hardware workspace) and 3rd-party code.
..     In a project: fake<Drv>Port.cpp with JSON data. The template fakes IoPort_setDirection() with fff in gtest/fake.
..   - Independent of the unit tests: only 3_inc, 4_config and 5_src of the components are used, never their 6_test.
..   - One test file per architecture scope: gtest/integrationTest<Scope>.cpp, a scope is a feature or a runtime scenario of chapter 6.
..   - Each scenario starts with the startup, like the system (chapter 6.3).
..   - One sw_integration_test per test case: the title is the test name, id SWIT_<SCOPE>_<NNN>,
..     the same id is written as a comment above the TEST_F.
..   - :verifies: lists the sw_arch items (components and runtime scenarios) the test case checks.
..   - The body names the criteria below it covers, the scenario and the expected result.
..
.. Build: gtest/CMakeLists.txt, one executable with all integrated sources, test files and boundary fakes.

These tests verify that the components of ``3_1_swComp``, built together, work as designed in the architecture.

Integration Criteria
********************
Each test case covers one or more of these criteria.

..  list-table::
   :header-rows: 1
   :widths: 8 25 67

   * - #
     - Criterion
     - What is checked
   * - 1
     - Interface compatibility
     - Components communicate using the interfaces of chapter 5.3, with the expected arguments.
   * - 2
     - Data exchange
     - Data passes between components without corruption, loss or unexpected change.
   * - 3
     - Functional behaviour
     - The integrated components produce the expected result for each use case.
   * - 4
     - Interaction sequence
     - Operations run in the order of the runtime view and follow the expected state transitions.
   * - 5
     - Error handling
     - Errors, invalid input, timeouts and failures of the components below are handled as designed.

Scopes
******
..  list-table::
   :header-rows: 1
   :widths: 25 35 40

   * - Scope
     - Test file
     - Integrated components
   * - Feature Name 1
     - ``integrationTestFeatureName1.cpp``
     - config service, storage service, boundary: IO driver HAL ``IoPort_setDirection()`` (fake)

Feature Name 1
**************
Scenarios of chapter 6.1.1 (configure parameters), 6.1.2 (perform action) and 6.3 (startup).
Fixture ``IntegrationTestFeatureName1``.

..  sw_integration_test:: startup_emptyStorage_defaultsAndPinDirectionApplied
    :id: SWIT_FEATURENAME1_001
    :verifies: SWARCH_CFG_SRV, SWARCH_STO_SRV, SWARCH_RT_STARTUP_SHUTDOWN
    :verification_method: test
    :verification_result: not_run

    **Criteria:** 1, 3, 4.
    **Scenario:** startup with an empty storage.
    **Expected result:** the defaults are available, the channel pin is set once to input through the IO HAL.

..  sw_integration_test:: startup_ioPortFails_errorAndDefaultsAvailable
    :id: SWIT_FEATURENAME1_002
    :verifies: SWARCH_CFG_SRV, SWARCH_RT_STARTUP_SHUTDOWN
    :verification_method: test
    :verification_result: not_run

    **Criteria:** 5.
    **Scenario:** startup while the IO HAL fails.
    **Expected result:** error status, the parameters are still available.

..  sw_integration_test:: configure_validValue_storedAndReturned
    :id: SWIT_FEATURENAME1_003
    :verifies: SWARCH_CFG_SRV, SWARCH_STO_SRV, SWARCH_RT_FEATURENAME1_CONFIGURE, SWARCH_RT_FEATURENAME1_ACTION
    :verification_method: test
    :verification_result: not_run

    **Criteria:** 1, 2, 3.
    **Scenario:** startup, configure a valid value, then read it for an action.
    **Expected result:** the value is returned unchanged and the storage service holds it under its key.

..  sw_integration_test:: configure_channelModeThenRestart_outputDirectionApplied
    :id: SWIT_FEATURENAME1_004
    :verifies: SWARCH_CFG_SRV, SWARCH_STO_SRV, SWARCH_RT_FEATURENAME1_CONFIGURE, SWARCH_RT_STARTUP_SHUTDOWN
    :verification_method: test
    :verification_result: not_run

    **Criteria:** 2, 3, 4.
    **Scenario:** startup, configure the channel mode output, restart the config service.
    **Expected result:** the set does not call the IO HAL, the restart reloads the value and sets the channel pin to output.

..  sw_integration_test:: configure_invalidValue_rejectedAndNotStored
    :id: SWIT_FEATURENAME1_005
    :verifies: SWARCH_CFG_SRV, SWARCH_STO_SRV, SWARCH_RT_FEATURENAME1_CONFIGURE
    :verification_method: test
    :verification_result: not_run

    **Criteria:** 1, 5.
    **Scenario:** startup, configure a value above the maximum.
    **Expected result:** invalid parameter status, the storage service holds nothing for the key, the default is kept.
