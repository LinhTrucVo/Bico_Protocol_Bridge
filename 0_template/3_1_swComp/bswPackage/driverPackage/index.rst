BSW - Driver
############
.. Template: this package folder only shows the nesting, it has no component. See configService for a complete component.
.. ioDriver/3_inc/ioDriverPorting.h is only the HAL (port) header of the IO driver, called by configService as an example.

Driver components of ``level3/bswPackage/driverPackage``, e.g. com, IO, storage driver.
A driver reaches the hardware only through the HAL (port) API it declares itself.

Add one folder per component with the structure of ``../servicePackage/configService``, with these differences:

- ``3_inc/<drv>Porting.h`` declares the HAL (port) API ``<Drv>Port_<action>()``, standard C types only.
  The hardware workspace implements it, not this folder.
- ``:requires:`` of the ``swc`` is ``<drv>Porting.h``.
- ``6_test/gtest/fake/fake<Drv>Port.cpp`` fakes the HAL with JSON data in ``fake/data/<Suite>_<Case>.json``.

..  toctree::
    :maxdepth: 1

..  Example entry: ioDriver/index.rst
