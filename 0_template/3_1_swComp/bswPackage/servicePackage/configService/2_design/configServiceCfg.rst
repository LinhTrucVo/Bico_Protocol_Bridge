configServiceCfg.h
##################
Build time configuration of the config service, in ``4_config/configServiceCfg.h``.
A hardware workspace may override these values.
All macros of the component are defined here and only here, see chapter 2.3.1 of the architecture.

..  sw_detail:: Config service parameter table
    :id: SWDD_CFG_SRV_PARAMTABLE
    :refines: SWARCH_CFG_SRV
    :realizes: SWCREQ_CFG_SRV_001, SWCREQ_CFG_SRV_002

    Each parameter has a storage key, a minimum, a maximum and a default value.

    ..  list-table::
       :header-rows: 1
       :widths: 30 20 12 12 12 14

       * - Parameter id
         - Key
         - Min
         - Max
         - Default
         - Unit
       * - ``BPB_CFG_SRV_PARAM_CHANNEL_MODE``
         - ``0x0100``
         - 0
         - 1
         - 0
         - 0 = input, 1 = output
       * - ``BPB_CFG_SRV_PARAM_RESPONSE_TIMEOUT``
         - ``0x0101``
         - 10
         - 1000
         - 100
         - ms

Macro Definition
****************
.. One block of four macros for each parameter, named BPB_<COMP>_<PARAMETER>_<KEY | MIN | MAX | DEFAULT>.
.. Describe what each macro means, its type and the rule it must follow.

Macros of each parameter ``<PARAMETER>``:

..  list-table::
   :header-rows: 1
   :widths: 30 15 55

   * - Macro
     - Type
     - Meaning and rule
   * - ``BPB_CFG_SRV_<PARAMETER>_KEY``
     - ``uint16_t``
     - Key under which the storage service stores the value.
       Must be unique for every parameter and must not be used by another component.
   * - ``BPB_CFG_SRV_<PARAMETER>_MIN``
     - ``uint32_t``
     - Lowest accepted value, also used to check the value read at startup.
   * - ``BPB_CFG_SRV_<PARAMETER>_MAX``
     - ``uint32_t``
     - Highest accepted value, also used to check the value read at startup.
       Must be equal to or higher than ``_MIN``.
   * - ``BPB_CFG_SRV_<PARAMETER>_DEFAULT``
     - ``uint32_t``
     - Value used when the storage cannot be read or holds a value outside ``_MIN`` to ``_MAX``.
       Must be within ``_MIN`` to ``_MAX``.

Example (this component):

..  list-table::
   :header-rows: 1
   :widths: 45 15 40

   * - Macro
     - Value
     - Meaning
   * - ``BPB_CFG_SRV_CHANNEL_MODE_KEY``
     - ``0x0100U``
     - storage key of the channel mode
   * - ``BPB_CFG_SRV_CHANNEL_MODE_MIN``
     - ``0U``
     - 0 = input
   * - ``BPB_CFG_SRV_CHANNEL_MODE_MAX``
     - ``1U``
     - 1 = output
   * - ``BPB_CFG_SRV_CHANNEL_MODE_DEFAULT``
     - ``0U``
     - start as input
   * - ``BPB_CFG_SRV_CHANNEL_PIN``
     - ``2U``
     - pin whose direction is set to the channel mode at startup
   * - ``BPB_CFG_SRV_RESPONSE_TIMEOUT_KEY``
     - ``0x0101U``
     - storage key of the response timeout
   * - ``BPB_CFG_SRV_RESPONSE_TIMEOUT_MIN``
     - ``10U``
     - shortest timeout in ms
   * - ``BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX``
     - ``1000U``
     - longest timeout in ms
   * - ``BPB_CFG_SRV_RESPONSE_TIMEOUT_DEFAULT``
     - ``100U``
     - default timeout in ms

How to Configure
****************
.. Tell the integrator what to change, in which file, and what must stay consistent.

Change a limit or a default:

1. Edit the value of the macro in ``4_config/configServiceCfg.h``, a constant with the ``U`` suffix.
2. Keep ``_MIN <= _DEFAULT <= _MAX``.
3. Rebuild. The unit tests use the same header, so they follow the new values.

Add a parameter:

1. Define the four macros ``_KEY``, ``_MIN``, ``_MAX`` and ``_DEFAULT`` in ``4_config/configServiceCfg.h``.
2. Add the parameter id ``BPB_CFG_SRV_PARAM_<PARAMETER>`` to ``ConfigService_ParamId_t`` in ``5_src/configServiceUnit.h``,
   before ``BPB_CFG_SRV_PARAM_COUNT``.
3. Add the row to ``paramTable`` in ``configServiceUnit.c`` in the same order as the ids.
4. Add the parameter to the table above and to the list of ids in ``ConfigService_setParameter()``
   and ``ConfigService_getParameter()`` in ``configServiceComp.rst``.

Override in a hardware workspace:

- The hardware workspace provides its own ``configServiceCfg.h`` earlier in the include path.
  It must define every macro of this table, with the same names.
