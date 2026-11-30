configService Component Design
##############################

Design Overview
***************
.. White-box summary in two or three sentences: the main design idea, for a reader who designs, codes or tests it.
.. Do not repeat the purpose, it is in index.rst. Structure, interfaces and behaviour are in the sections below.

Example (this component):

The RAM copy is loaded from the storage service at startup and updated after each successful set,
so a get request never accesses the storage.
At startup the channel mode is applied to the channel pin through the IO driver HAL.

Static Structure
****************
..  uml:: configServiceStaticStructure.puml

Interface Design
****************
..  swc:: configService
    :id: SWC_CFG_SRV
    :refines: SWARCH_CFG_SRV
    :realizes: SWCREQ_CFG_SRV_009, SWCREQ_CFG_SRV_011
    :provides: configService.h - initialize, set and get the runtime parameters.
    :requires: storageService.h - StorageService_readData(), StorageService_writeData(); ioDriverPorting.h - IoPort_setDirection().

..  sw-if:: configService.h
    :id: SWIF_CFG_SRV

    Public interface of the config service.

    ..  sw-ifelement:: ConfigService_init()
        :id: SWIFE_CFG_SRV_INIT
        :realizes: SWCREQ_CFG_SRV_006
        :arguments: return: ConfigService_Status_t;

        Loads every parameter from the storage service into the RAM copy,
        then sets the direction of the channel pin to the channel mode.

        **Arguments:** None.

        **Return values:**

        - ``BPB_CFG_SRV_E_OK``: parameters loaded, pin direction set.
          A parameter that cannot be read or is out of range gets its default value.
        - ``BPB_CFG_SRV_E_NOT_OK``: ``IoPort_setDirection()`` failed, the parameters are still available.

        **Restrictions:** Called once at startup, after the storage service is initialized (chapter 8.9).
        Not reentrant.

    ..  sw-ifelement:: ConfigService_setParameter()
        :id: SWIFE_CFG_SRV_SETPARAMETER
        :realizes: SWCREQ_CFG_SRV_007
        :arguments: return: ConfigService_Status_t; id: ConfigService_ParamId_t; value: uint32_t;

        Validates a new value, stores it and updates the RAM copy.

        **Arguments:**

        - **id**: ``BPB_CFG_SRV_PARAM_CHANNEL_MODE`` or ``BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT``.
        - **value**: within the limits of the parameter, see :need:`SWDD_CFG_SRV_PARAMTABLE`.

        **Return values:**

        - ``BPB_CFG_SRV_E_OK``: value stored and RAM copy updated.
        - ``BPB_CFG_SRV_E_INVALID_PARAM``: unknown id or value out of range, nothing changed.
        - ``BPB_CFG_SRV_E_NOT_OK``: the storage service failed, RAM copy unchanged.
        - ``BPB_CFG_SRV_E_NOT_INIT``: ``ConfigService_init()`` not called.

        **Restrictions:** Blocking until the storage service returns. Not reentrant.

    ..  sw-ifelement:: ConfigService_getParameter()
        :id: SWIFE_CFG_SRV_GETPARAMETER
        :realizes: SWCREQ_CFG_SRV_008
        :arguments: return: ConfigService_Status_t; id: ConfigService_ParamId_t; pValue: uint32_t*;

        Returns the current value of a parameter from the RAM copy.

        **Arguments:**

        - **id**: ``BPB_CFG_SRV_PARAM_CHANNEL_MODE`` or ``BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT``.
        - **pValue**: output, must not be ``NULL``.

        **Return values:**

        - ``BPB_CFG_SRV_E_OK``: ``*pValue`` holds the value.
        - ``BPB_CFG_SRV_E_INVALID_PARAM``: unknown id or ``pValue`` is ``NULL``, ``*pValue`` unchanged.
        - ``BPB_CFG_SRV_E_NOT_INIT``: ``ConfigService_init()`` not called.

        **Restrictions:** Non-blocking, does not access the storage service.

Dynamic Behaviour
*****************
.. The behaviour diagrams are part of the detailed design: each is a sw_detail that realizes the swc_req it shows
.. and is verified by a sw_unit_test (see 6_test/gtest/index.rst).

..  sw_detail:: Config service state machine
    :id: SWDD_CFG_SRV_STATEMACHINE
    :refines: SWARCH_CFG_SRV, SWARCH_RT_STARTUP_SHUTDOWN
    :realizes: SWCREQ_CFG_SRV_001, SWCREQ_CFG_SRV_005

    The service is in NotInitialized until ``ConfigService_init()`` is called, then in Ready.
    In NotInitialized every set and get request is rejected.

    ..  uml:: configServiceStateMachine.puml

..  sw_detail:: Config service sequence
    :id: SWDD_CFG_SRV_SEQUENCE
    :refines: SWARCH_CFG_SRV, SWARCH_RT_FEATURENAME1_CONFIGURE, SWARCH_RT_FEATURENAME1_ACTION
    :realizes: SWCREQ_CFG_SRV_001, SWCREQ_CFG_SRV_002, SWCREQ_CFG_SRV_003, SWCREQ_CFG_SRV_004, SWCREQ_CFG_SRV_010

    Calls between the application, the config service, the storage service and the IO driver HAL
    at startup, on a set request and on a get request.

    ..  uml:: configServiceSequenceDiagram.puml

Detailed Design
***************
The flow of each function is designed in the unit design :doc:`configServiceUnit`.

Design Choices
**************
..  list-table::
   :widths: 20 80

   * - Context
     - A get request comes with every peripheral command and must be fast.
   * - Alternatives
     - 1. Read the storage service on every get request.
       2. Keep a RAM copy, loaded at startup and updated on every successful set.
   * - Decision
     - Alternative 2.
   * - Rationale
     - A get request does not wait for the storage. The RAM copy costs 4 bytes per parameter.
