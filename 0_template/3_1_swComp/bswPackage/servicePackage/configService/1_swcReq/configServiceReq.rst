Config Service Component Requirements
#####################################
Requirements allocated to the config service ``SWARCH_CFG_SRV``, derived from the software requirements.
They have two groups: the behaviour of the component, and the interfaces it provides and requires.
The interface design (``swc``, ``sw-ifelement``) realizes the interface requirements,
the detailed design (``sw_detail``) realizes the behaviour requirements.

Behaviour
*********

..  swc_req:: Config service loads the parameters at startup
    :id: SWCREQ_CFG_SRV_001
    :derives: SWREQ_FEATURENAME1_001

    At initialization, the config service shall read every parameter through the storage service.
    If the read fails or the value is outside the valid range of the parameter,
    the config service shall use the default value of that parameter.

..  swc_req:: Config service validates a new parameter value
    :id: SWCREQ_CFG_SRV_002
    :derives: SWREQ_FEATURENAME1_001

    The config service shall accept a new value only if the parameter id is known
    and the value is within the minimum and maximum of that parameter.
    Otherwise it shall return an invalid parameter status and keep the current value.

..  swc_req:: Config service stores an accepted value
    :id: SWCREQ_CFG_SRV_003
    :derives: SWREQ_FEATURENAME1_001

    The config service shall store an accepted value through the storage service
    and update its RAM copy only if the storage service returns success.
    If the storage service fails, it shall return an error status and keep the current value.

..  swc_req:: Config service returns a parameter value
    :id: SWCREQ_CFG_SRV_004
    :derives: SWREQ_FEATURENAME1_002

    The config service shall return the current value of a known parameter from its RAM copy,
    without accessing the storage service.

..  swc_req:: Config service rejects calls before initialization
    :id: SWCREQ_CFG_SRV_005
    :derives: SWREQ_FEATURENAME1_001, SWREQ_FEATURENAME1_002

    The config service shall return a not initialized status for every set or get request
    received before the initialization is done.

..  swc_req:: Config service applies the channel mode at startup
    :id: SWCREQ_CFG_SRV_010
    :derives: SWREQ_FEATURENAME1_002

    At initialization, after loading the parameters, the config service shall set the direction of the channel pin
    to the channel mode. If the IO driver HAL fails, it shall return an error status, the parameters stay available.
    A channel mode set later is applied at the next initialization.

Interfaces
**********
.. One swc_req for each interface the component provides and for the interfaces it requires.
.. Name the function, its purpose and its arguments and return type. Details of ranges are in the interface design.

..  swc_req:: Config service provides an initialization interface
    :id: SWCREQ_CFG_SRV_006
    :derives: SWREQ_FEATURENAME1_001

    The config service shall provide ``ConfigService_init()`` without arguments, returning ``ConfigService_Status_t``,
    to load the parameters at startup.

..  swc_req:: Config service provides a set parameter interface
    :id: SWCREQ_CFG_SRV_007
    :derives: SWREQ_FEATURENAME1_001

    The config service shall provide ``ConfigService_setParameter(id, value)`` with the parameter id
    and the new value, returning ``ConfigService_Status_t``.

..  swc_req:: Config service provides a get parameter interface
    :id: SWCREQ_CFG_SRV_008
    :derives: SWREQ_FEATURENAME1_002

    The config service shall provide ``ConfigService_getParameter(id, pValue)`` with the parameter id
    and a pointer for the value, returning ``ConfigService_Status_t``.

..  swc_req:: Config service uses the storage service
    :id: SWCREQ_CFG_SRV_009
    :derives: SWREQ_FEATURENAME1_001

    The config service shall access the non-volatile memory only through ``StorageService_readData()``
    and ``StorageService_writeData()`` of the storage service.

..  swc_req:: Config service uses the IO driver HAL
    :id: SWCREQ_CFG_SRV_011
    :derives: SWREQ_FEATURENAME1_002

    The config service shall set the channel pin direction through ``IoPort_setDirection()``
    of the IO driver HAL (port) API.
