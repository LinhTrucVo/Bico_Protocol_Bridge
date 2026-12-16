Software Components
###################
This holds the detailed design (SWE.2), code and unit tests (SWE.3, SWE.4) of each component
of chapter 5.3 Level 3 in ``2_architecture``.
The folders follow the level 3 packages, one folder per component.
The components represented here are just an example, the actual components depend on the specific project.

..  important::

    ``bswPackage/servicePackage/configService`` is the reference component template and must be followed
    for every new component: copy its folder, then keep its file structure, naming, needs and traceability.
    The guidance comments in its files explain what to write in each section.

Folder Structure
****************
Each component is placed in the folder of the package that contains it in chapter 5.3.
A package nested in another package gets a sub-folder.

..  code-block:: text

    3_1_swComp/
    ├── index.rst
    ├── aswPackage/                  # level3/aswPackage, e.g. applicationController
    └── bswPackage/
        ├── servicePackage/          # level3/bswPackage/servicePackage, e.g. configService
        └── driverPackage/           # level3/bswPackage/driverPackage, e.g. ioDriver

Only ``configService`` is a real component of the template. ``aswPackage``, ``bswPackage``,
``servicePackage`` and ``driverPackage`` only show how component folders are nested in package folders,
the components named in the comments above do not exist in the template.

The HAL and 3rd-party SW of level 3 are not in this folder:
the HAL is implemented in the hardware workspace (``7_x_*_workspace``),
3rd-party SW is in ``3_2_thirdPartiesSwComp`` and is not unit tested.

The package and component folder names are not fixed by this page: they are the names of the packages and components
that the software architect defines in chapter 5 of ``2_architecture``.

HAL (Port) API
**************
Each component that accesses the hardware (the component directly above the HAL in chapter 5.3, e.g. a driver)
declares its own HAL (port) API in ``3_inc/<drv>Porting.h``.
It is the boundary of the hardware independent software:

- The functions are named ``<Drv>Port_<action>()`` and use standard C types only, e.g. GPIO: init/configure, read, write, toggle.
- The component calls only its own port API, never a vendor header, see chapter 2 Constraints.
- The hardware workspace implements the declaration, the project does not write the implementation.
- In the tests the port is replaced by a HAL fake (``6_test/gtest/fake`` of the component, ``4_1_integrationTest`` for the integration test).

Registration
************
A new component is registered in two shared files:

- the device build: ``3_1_swComp/bicoProtocolBridgeSwComp.cmake``,
- the unit test build: ``5_buildEnviroment/unitTestBuild/CMakeLists.txt``, one entry for its ``6_test/gtest``.

Its ``index.rst`` is added to the toctree of the parent package.

Component Structure
*******************
..  code-block:: text

    <comp>/
    ├── index.rst                    # component page, toctree of the documents below
    ├── CMakeLists.txt               # library target
    ├── 1_swcReq/<comp>Req.rst       # swc_req (SWE.2)
    ├── 2_design/
    │   ├── <comp>Comp.rst           # static structure, swc, sw-if, sw-ifelement, dynamic behaviour
    │   ├── <comp>Cfg.rst            # sw_detail of the configuration
    │   ├── <comp>Unit.rst           # sw_unit and the flow of each function (sw_detail), one file per unit
    │   ├── <comp>StaticStructure.puml
    │   ├── <comp>StateMachine.puml   # wrapped in a sw_detail in <comp>Comp.rst
    │   └── <comp>SequenceDiagram.puml  # wrapped in a sw_detail in <comp>Comp.rst
    ├── 3_inc/
    │   ├── <comp>.h                 # public API for the components above
    │   └── <drv>Porting.h           # HAL (port) API, for driver components only
    ├── 4_config/<comp>Cfg.h         # all macros: limits, defaults, feature switches
    ├── 5_src/<comp><Name>Unit.c, .h # implementation, one or more units
    ├── 6_test/gtest/
    │   ├── index.rst                # sw_unit_test
    │   ├── CMakeLists.txt           # one executable per test file
    │   ├── test<Comp><Name>.cpp     # one per unit <comp><Name>Unit.c
    │   ├── fake/                    # fff fakes of the components below (drivers: HAL fake and JSON data)
    │   ├── mock/                    # mock<Comp><Name>.c per unit: access to static data of the unit under test
    │   └── stub/                    # simple fixed-value replacements, when a fake is not needed
    ├── 7_tools/index.rst
    └── 8_misc/index.rst

Naming Convention
*****************
Names come from the component and interface names in chapter 5.3.
``<COMP>`` is the short upper case name of the ``sw_arch`` id, e.g. ``CFG_SRV`` from ``SWARCH_CFG_SRV``.

..  list-table::
   :header-rows: 1
   :widths: 25 35 40

   * - Item
     - Rule
     - Example
   * - Component folder
     - lower camel case of the component name
     - ``configService``
   * - Public function
     - ``<Comp>_<action>()``, same name as the interface in chapter 5.3
     - ``ConfigService_setParameter()``
   * - Local function
     - ``static``, ``<Comp>_<action>()``
     - ``ConfigService_isInRange()``
   * - HAL (port) function
     - ``<Drv>Port_<action>()``, declared in ``3_inc/<drv>Porting.h``
     - ``IoPort_setDirection()``
   * - Type
     - ``<Comp>_<Name>_t``
     - ``ConfigService_Status_t``
   * - Macro, enum value
     - ``BPB_<COMP>_<NAME>``, macros only in ``4_config``
     - ``BPB_CFG_SRV_E_OK``, ``BPB_CFG_SRV_RESPONSE_TIMEOUT_MAX``
   * - Include guard
     - ``BPB_<FILE>_H``
     - ``BPB_CONFIGSERVICECFG_H``
   * - Test case
     - ``TEST_F(<Comp>Test, <function>_<condition>_<expectedResult>)``
     - ``setParameter_valueAboveMax_returnsInvalidParam``

Traceability
************
Need types and links are defined in ``5_buildEnviroment/docGen/aspice_config.py``.

..  list-table::
   :header-rows: 1
   :widths: 18 30 22 30

   * - Need type
     - Id
     - Written in
     - Links
   * - ``swc_req``
     - ``SWCREQ_<COMP>_<NNN>``
     - ``1_swcReq``
     - ``:derives:`` ``SWREQ_``
   * - ``swc``
     - ``SWC_<COMP>``
     - ``2_design/<comp>Comp.rst``
     - ``:refines:`` ``SWARCH_<COMP>``, ``:realizes:`` ``SWCREQ_`` of the required interfaces
   * - ``sw-if``
     - ``SWIF_<COMP>``
     - ``2_design/<comp>Comp.rst``
     - contains the ``sw-ifelement`` items
   * - ``sw-ifelement``
     - ``SWIFE_<COMP>_<FUNCTION>``
     - ``2_design/<comp>Comp.rst``
     - one per public function, ``:realizes:`` ``SWCREQ_`` of the provided interface
   * - ``sw_detail``
     - ``SWDD_<COMP>_<ITEM>``
     - ``2_design``
     - ``:refines:`` ``SWARCH_``, ``:realizes:`` ``SWCREQ_``
   * - ``sw_unit``
     - ``SWUNIT_<COMP>``
     - ``2_design/<comp>Unit.rst``
     - ``:implements:`` ``SWDD_``, ``SWIFE_``
   * - ``sw_unit_test``
     - ``SWUT_<COMP>_<FUNCTION>_<NNN>``, title = test case name
     - ``6_test/gtest/index.rst``
     - ``:verifies:`` ``SWDD_``, ``SWIFE_``; the id is a comment above the ``TEST_F``

Components
**********
..  toctree::
    :maxdepth: 2

    aswPackage/index.rst
    bswPackage/index.rst
