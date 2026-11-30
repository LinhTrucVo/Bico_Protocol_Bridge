configService Software Component
################################

Introduction
************
.. This is the black-box description: what the component does and why it exists, for a reader who only wants an overview.
.. Write nothing about how it is built, that goes in 2_design/<comp>Comp.rst, section Design Overview.
.. Do not name a microcontroller, SDK or vendor API.

<Component name> is the <package> component of the <block> that <one sentence: what it does>.
Its purpose is to <why it exists: the problem it solves for the components above it>.

Responsibilities:

- <What the component does, one item per responsibility>
- <...>

Example (this component):

The config service is the service component of the BSW that owns the runtime parameters.
Its purpose is to give the applications one place to set and get parameters,
so they do not read and write the storage service themselves, see chapter 9.1 of the architecture.

Responsibilities:

- Validate a new parameter value against its limits.
- Store an accepted value through the storage service and keep a RAM copy.
- Return the current value from the RAM copy.
- Set the direction of the channel pin to the channel mode at startup.


References
**********
- Architecture: ``SWARCH_CFG_SRV`` (chapter 5.3), ``SWARCH_RT_FEATURENAME1_CONFIGURE`` (chapter 6.1.1)
- Crosscutting concepts: chapter 8.2 Error Handling, 8.7 Configuration Management, 8.9 Initialization

Requirements
************
..  toctree::
    :maxdepth: 1

    1_swcReq/configServiceReq.rst

Design Documentation
********************
..  toctree::
    :maxdepth: 1

    2_design/configServiceComp.rst
    2_design/configServiceCfg.rst
    2_design/configServiceUnit.rst

Unit Verification
*****************
..  toctree::
    :maxdepth: 1

    6_test/gtest/index.rst

Tools and Miscellaneous
***********************
..  toctree::
    :maxdepth: 1

    7_tools/index.rst
    8_misc/index.rst
