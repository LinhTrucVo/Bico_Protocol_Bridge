Software Qualification Test
###########################
.. Qualification test (SWE.6): the integrated software is verified against the software requirements of 1_requirement.
.. The test runs on the HIL (hardware in the loop). No HIL script exists yet, so a human executes each test case
.. and records the result in this file. Later the steps are automated and this file keeps the specification.
..
.. Rules:
..   - One chapter per feature of 1_requirement, same title as the feature.
..   - One sw_qualification_test per test case: the title is the test name, id SWQT_<FEATURE>_<NNN>.
..   - :verifies: lists the sw_req items the test case checks. Every sw_req has at least one test case.
..   - :verification_method: is test, or demonstration / inspection / analysis when a measurement is not possible.
..   - :verification_result: is one of not_run, passed, failed, blocked, not_applicable. A new test case is not_run.
..   - The body has: Precondition, Steps, Expected result, Execution record.
..   - The expected result repeats the :verification_criteria: of the verified sw_req, with the values to compare.
..   - Only the tester edits :verification_result: and the Execution record, never the other parts.
..
.. Execution (human, until the HIL script exists):
..   1. Build the software, flash the target, connect the HIL set-up of the Precondition.
..   2. Run the steps in order and compare the observation with the expected result.
..   3. Set :verification_result: to passed or failed, fill the Execution record.
..   4. A failed test case: add the observation to the Remark and report it to the user as a change request.
..   5. After a change of software or requirement, set :verification_result: back to not_run and run again.

These tests verify that the integrated software fulfils the software requirements of ``1_requirement``.

Result Status
*************
..  list-table::
   :header-rows: 1
   :widths: 20 80

   * - Status
     - Meaning
   * - ``not_run``
     - Not executed yet, or invalidated by a change.
   * - ``passed``
     - All steps done, the observation matches the expected result.
   * - ``failed``
     - At least one observation differs from the expected result.
   * - ``blocked``
     - Cannot be executed, e.g. the HIL set-up or a needed device is missing. State the reason in the Remark.
   * - ``not_applicable``
     - Does not apply to the tested variant. State the reason in the Remark.

Overview
********
..  needtable::
    :types: sw_qualification_test
    :columns: id, title, verifies, verification_method, verification_result
    :style: table

Feature Name 1
**************
Requirements of ``1_requirement/featureName1``.

..  sw_qualification_test:: <Test name, e.g. configureValidValue_valueApplied>
    :id: SWQT_FEATURENAME1_001
    :verifies: SWREQ_FEATURENAME1_001
    :verification_method: test
    :verification_result: not_run

    **Precondition:** <HIL set-up, software version, initial state of the device.>

    **Steps:**

    1. <Stimulus on the HIL, e.g. send command X over the serial interface.>
    2. <Next stimulus or measurement.>

    **Expected result:** <Observable result with value, unit and tolerance.>

    **Execution record:**

    ..  list-table::
       :widths: 20 80

       * - Tester
         -
       * - Date
         -
       * - Software version
         -
       * - HIL set-up
         -
       * - Remark
         -

..  sw_qualification_test:: <Test name, e.g. configureInvalidValue_rejected>
    :id: SWQT_FEATURENAME1_002
    :verifies: SWREQ_FEATURENAME1_002
    :verification_method: test
    :verification_result: not_run

    **Precondition:** <HIL set-up, software version, initial state of the device.>

    **Steps:**

    1. <Stimulus on the HIL.>
    2. <Next stimulus or measurement.>

    **Expected result:** <Observable result with value, unit and tolerance.>

    **Execution record:**

    ..  list-table::
       :widths: 20 80

       * - Tester
         -
       * - Date
         -
       * - Software version
         -
       * - HIL set-up
         -
       * - Remark
         -

Feature Name 2
**************
Requirements of ``1_requirement/featureName2``.

..  sw_qualification_test:: <Test name>
    :id: SWQT_FEATURENAME2_001
    :verifies: SWREQ_FEATURENAME2_001, SWREQ_FEATURENAME2_002
    :verification_method: test
    :verification_result: not_run

    **Precondition:** <HIL set-up, software version, initial state of the device.>

    **Steps:**

    1. <Stimulus on the HIL.>
    2. <Next stimulus or measurement.>

    **Expected result:** <Observable result with value, unit and tolerance.>

    **Execution record:**

    ..  list-table::
       :widths: 20 80

       * - Tester
         -
       * - Date
         -
       * - Software version
         -
       * - HIL set-up
         -
       * - Remark
         -
