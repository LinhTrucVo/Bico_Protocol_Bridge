3rd-party Software Components
#############################
.. Integration of 3rd-party SW: software the project uses but does not develop.
.. It is the "3rd-party SW" block of chapter 5 in 2_architecture (proprietary and open source packages).
.. The project does not write requirements, detailed design or unit tests for it, it only integrates it:
.. selects a released version, checks the license, builds it, connects it to the components that use it
.. and documents the integration record below.

This holds the 3rd-party SW of chapter 5.3 Level 3, ``3rd-party SW``, in ``2_architecture``:
licensed middleware, customer-specific libraries and open source libraries.
The components represented here are just an example, the actual libraries depend on the specific project.

..  important::

    A 3rd-party library is integrated as delivered: its sources, headers and naming are not changed,
    see chapter 2 Constraints. It is not unit tested and not checked against MISRA C:2012.
    The project verifies it through the integration tests of the components that use it.

What Belongs Here
*****************
..  list-table::
   :header-rows: 1
   :widths: 30 35 35

   * - 3rd-party SW
     - Location
     - Example (chapter 5.3)
   * - Hardware independent library, licensed middleware, customer-specific library
     - ``3_2_thirdPartiesSwComp/<lib>``
     - ``SWARCH_LIC_MW``, ``SWARCH_CUST_LIB``, ``SWARCH_OSS_LIB`` (zlib)
   * - Vendor SDK, RTOS, MCU driver package
     - hardware workspace ``7_x_*_workspace``, not here
     - ``SWARCH_VENDOR_SDK`` (ESP-IDF GPIO driver)

A vendor SDK is only used by the HAL implementation, so it never appears in ``3_1_swComp`` or here.

Folder Structure
****************
One folder per library, named in lower camel case after the component name in chapter 5.3.

..  code-block:: text

    3_2_thirdPartiesSwComp/
    ├── index.rst                    # this page, toctree of the libraries
    └── <lib>/
        ├── index.rst                # integration record of the library
        ├── CMakeLists.txt           # library target, written by the project
        ├── LICENSE                  # original license file, unchanged
        ├── inc/                     # original public headers, unchanged
        ├── src/                     # original sources, or the pre-built lib<lib>.a
        └── patch/                   # only if a change is unavoidable, one .patch file per change

Only ``index.rst``, ``CMakeLists.txt`` and ``patch/`` are written by the project,
everything else is copied from the delivery.

Integration Steps
*****************
1. **Architecture.**
   The library has a ``sw_arch`` in chapter 5.3 ``3rd-party SW`` (SWE.2).
   ``:provides:`` lists only the functions the project uses, with the names of the library documentation.
   The using component lists them in its ``:requires:``.
2. **License check.**
   The license allows the use in the product (distribution, static linking, source disclosure).
   Copyleft licenses (GPL, LGPL with static linking) need the approval of the project lead before integration.
3. **Get the delivery.**
   Use a released version, never a development branch.

   - Open source: add a git submodule pinned to the release tag, or copy the release archive unchanged.
   - Proprietary: copy the delivered headers and sources or pre-built library unchanged.
   - A pre-built library must exist for each build: the device (cross compiler) and the host
     (Linux x86, unit and integration test build). Without a host build, the library is faked in all tests.
4. **Patches.**
   Avoid them. If a fix is unavoidable, keep the original files, put the change in ``patch/`` and list it in
   the integration record with its reason. Report the fix to the supplier.
5. **CMake target.**
   Write ``<lib>/CMakeLists.txt`` with one target named ``<lib>``:

   - sources: ``add_library(<lib> STATIC ...)``,
   - pre-built: ``add_library(<lib> STATIC IMPORTED)`` with ``IMPORTED_LOCATION`` ``src/lib<lib>.a``.

   Export ``inc`` as ``SYSTEM`` include directory, so its warnings do not fail the project build.
   Library compile options (defines, warning level) stay in this target and do not leak to the components.
6. **Use from a component.**
   Only the component whose ``sw_arch`` requires the library links it (``target_link_libraries``) and includes its headers.
   Include the 3rd-party header in the ``5_src`` unit, not in the public ``3_inc`` header,
   so 3rd-party types and names do not spread to the layers above.
   Convert 3rd-party types and return codes to the component types (``BPB_`` enum values) at this boundary.
7. **Registration.**
   Add the library folder to the device build next to the components in ``3_1_swComp/bicoProtocolBridgeSwComp.cmake``
   and its ``index.rst`` to the toctree of this page.
8. **Tests.**

   - Unit test of the using component: the library is replaced by an fff fake in ``6_test/gtest/fake``.
   - Integration test: the real library is linked when a host build exists, otherwise it is the faked boundary.
9. **Update.**
   A new version follows steps 2 to 8 again: read the change log, update the integration record,
   re-apply or drop the patches and re-run the unit and integration tests.

Integration Record
******************
Each ``<lib>/index.rst`` documents the integration, one ``swc`` need that refines the ``sw_arch`` of chapter 5.3.

..  code-block:: rst

    zlib
    ####

    ..  swc:: zlib
        :id: SWC_OSS_LIB
        :refines: SWARCH_OSS_LIB

        Open source compression library used by the system.

    ..  list-table::
       :header-rows: 1
       :widths: 30 70

       * - Item
         - Value
       * - Version
         - 1.3.1 (release tag ``v1.3.1``)
       * - Origin
         - https://github.com/madler/zlib, git submodule
       * - License
         - zlib, approved for static linking and distribution
       * - Delivery
         - sources, built by ``CMakeLists.txt``
       * - Host build
         - yes, linked in the integration test
       * - Used interfaces
         - ``deflateInit()``, ``deflate()``, ``deflateEnd()``, ``inflateInit()``, ``inflate()``, ``inflateEnd()``
       * - Used by
         - ``SWARCH_<COMP>`` of the component that requires it
       * - Configuration
         - compile definitions set in ``CMakeLists.txt``, e.g. ``Z_SOLO``
       * - Patches
         - none
       * - Known issues
         - errata or CVEs of this version that affect the project, or none

Libraries
*********
.. Add one line per library folder, e.g. zlib/index.rst.
