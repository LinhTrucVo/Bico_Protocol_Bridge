configServiceUnit
#################
.. Unit design: the design of every function implemented in one unit 5_src/<comp>Unit.c.
.. A component may have several units, one design file each: 2_design/<comp><Name>Unit.rst for 5_src/<comp><Name>Unit.c.
.. The developer implements the code from this file: the data as listed, each function as its flow, one-to-one.
.. Sections:
..   Unit            - the sw_unit item, implements every sw_detail and sw-ifelement of this unit.
..   Data            - local types and static variables, with type, initial value and meaning.
..   Function Design - one sw_detail per function (public and local): signature, flow diagram, notes.
.. Use an activity diagram for the flow, or another diagram that shows the behaviour better (e.g. a decision table).
.. Every decision in the flow is a branch in the code and a test case in 6_test.

Unit
****
..  sw_unit:: configServiceUnit
    :id: SWUNIT_CFG_SRV
    :implements: SWDD_CFG_SRV_STATICSTRUCTURE, SWDD_CFG_SRV_PARAMTABLE, SWDD_CFG_SRV_STATEMACHINE, SWDD_CFG_SRV_SEQUENCE, SWDD_CFG_SRV_INIT, SWDD_CFG_SRV_SETPARAMETER, SWDD_CFG_SRV_GETPARAMETER, SWDD_CFG_SRV_ISVALIDID, SWDD_CFG_SRV_ISINRANGE, SWIFE_CFG_SRV_INIT, SWIFE_CFG_SRV_SETPARAMETER, SWIFE_CFG_SRV_GETPARAMETER

    Source ``5_src/configServiceUnit.c``, header ``5_src/configServiceUnit.h``.
    It implements all functions of the config service.

Data
****
..  list-table::
   :header-rows: 1
   :widths: 22 33 15 30

   * - Name
     - Type
     - Initial value
     - Meaning
   * - ``ConfigService_ParamInfo_t``
     - local ``struct``: ``key`` ``uint16_t``, ``min``, ``max``, ``defaultValue`` ``uint32_t``
     - \-
     - Limits and storage key of one parameter.
   * - ``paramTable``
     - ``static const ConfigService_ParamInfo_t[BPB_CFG_SRV_PARAM_COUNT]``
     - from ``configServiceCfg.h``
     - One row per parameter, in the order of ``ConfigService_ParamId_t``.
   * - ``paramValue``
     - ``static uint32_t[BPB_CFG_SRV_PARAM_COUNT]``
     - ``0``
     - RAM copy of the current values.
   * - ``isInitialized``
     - ``static bool``
     - ``false``
     - ``true`` after ``ConfigService_init()``, state NotInitialized / Ready.

Function Design
***************
Each function has one exit point and returns a local ``status`` (MISRA C:2012 rule 15.5).

ConfigService_init
==================
..  sw_detail:: ConfigService_init flow
    :id: SWDD_CFG_SRV_INIT
    :refines: SWARCH_CFG_SRV, SWARCH_RT_STARTUP_SHUTDOWN
    :realizes: SWCREQ_CFG_SRV_001, SWCREQ_CFG_SRV_010

    ``ConfigService_Status_t ConfigService_init(void)``

    ..  uml::

        @startuml
        start
        :status = BPB_CFG_SRV_E_OK;
        :id = 0;
        while (id < BPB_CFG_SRV_PARAM_COUNT?) is (yes)
          :data = 0;
          if (StorageService_readData(paramTable[id].key, &data) == BPB_STO_SRV_E_OK\nand ConfigService_isInRange(id, data)?) then (yes)
            :paramValue[id] = data;
          else (no)
            :paramValue[id] = paramTable[id].defaultValue;
          endif
          :id++;
        endwhile (no)
        if (IoPort_setDirection(BPB_CFG_SRV_CHANNEL_PIN,\n(uint8_t)paramValue[BPB_CFG_SRV_PARAM_CHANNEL_MODE]) == false?) then (yes)
          :status = BPB_CFG_SRV_E_NOT_OK;
        endif
        :isInitialized = true;
        :return status;
        stop
        @enduml

    A failed read is not an error of ``init``: the default value is used.
    A failed ``IoPort_setDirection()`` returns ``BPB_CFG_SRV_E_NOT_OK``, but the service is still Ready.

ConfigService_setParameter
==========================
..  sw_detail:: ConfigService_setParameter flow
    :id: SWDD_CFG_SRV_SETPARAMETER
    :refines: SWARCH_CFG_SRV, SWARCH_RT_FEATURENAME1_CONFIGURE
    :realizes: SWCREQ_CFG_SRV_002, SWCREQ_CFG_SRV_003, SWCREQ_CFG_SRV_005

    ``ConfigService_Status_t ConfigService_setParameter(ConfigService_ParamId_t id, uint32_t value)``

    ..  uml::

        @startuml
        start
        if (isInitialized == false?) then (yes)
          :status = BPB_CFG_SRV_E_NOT_INIT;
        elseif (ConfigService_isValidId(id) == false\nor ConfigService_isInRange(id, value) == false?) then (yes)
          :status = BPB_CFG_SRV_E_INVALID_PARAM;
        elseif (StorageService_writeData(paramTable[id].key, value)\n!= BPB_STO_SRV_E_OK?) then (yes)
          :status = BPB_CFG_SRV_E_NOT_OK;
        else (no)
          :paramValue[id] = value;
          :status = BPB_CFG_SRV_E_OK;
        endif
        :return status;
        stop
        @enduml

    ``ConfigService_isValidId()`` is checked before ``ConfigService_isInRange()``,
    so ``paramTable`` is never read with an unknown id.
    The RAM copy is written only after the storage returned OK.

ConfigService_getParameter
==========================
..  sw_detail:: ConfigService_getParameter flow
    :id: SWDD_CFG_SRV_GETPARAMETER
    :refines: SWARCH_CFG_SRV, SWARCH_RT_FEATURENAME1_ACTION
    :realizes: SWCREQ_CFG_SRV_004, SWCREQ_CFG_SRV_005

    ``ConfigService_Status_t ConfigService_getParameter(ConfigService_ParamId_t id, uint32_t *pValue)``

    ..  uml::

        @startuml
        start
        if (isInitialized == false?) then (yes)
          :status = BPB_CFG_SRV_E_NOT_INIT;
        elseif (ConfigService_isValidId(id) == false\nor pValue == NULL?) then (yes)
          :status = BPB_CFG_SRV_E_INVALID_PARAM;
        else (no)
          :*pValue = paramValue[id];
          :status = BPB_CFG_SRV_E_OK;
        endif
        :return status;
        stop
        @enduml

    ``*pValue`` is written only on ``BPB_CFG_SRV_E_OK``. The storage service is not called.

ConfigService_isValidId
=======================
..  sw_detail:: ConfigService_isValidId
    :id: SWDD_CFG_SRV_ISVALIDID
    :refines: SWARCH_CFG_SRV
    :realizes: SWCREQ_CFG_SRV_002, SWCREQ_CFG_SRV_004

    ``static bool ConfigService_isValidId(ConfigService_ParamId_t id)``

    Returns ``id < BPB_CFG_SRV_PARAM_COUNT``. Compare as ``uint32_t``, an enum may hold any value of its type.

ConfigService_isInRange
=======================
..  sw_detail:: ConfigService_isInRange
    :id: SWDD_CFG_SRV_ISINRANGE
    :refines: SWARCH_CFG_SRV
    :realizes: SWCREQ_CFG_SRV_001, SWCREQ_CFG_SRV_002

    ``static bool ConfigService_isInRange(ConfigService_ParamId_t id, uint32_t value)``

    Returns ``paramTable[id].min <= value <= paramTable[id].max``.
    Precondition: ``id`` is valid, the caller checks it first.
