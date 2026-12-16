Chapter 2. Architecture Constraints
###################################

2.1. Technical Constraints
==========================
Describe the tools and technologies used in the project, including programming languages, frameworks, libraries, and any other technical dependencies.
Example: use git for version control, CMake for build management, and C/C++ as the programming language.

The software in ``3_1_swComp`` is hardware independent and works only above the HAL.
No vendor header (``esp_*``, ``driver/*``, ``Arduino.h``, ``freertos/*``, ``stm32*``, ...) is included anywhere in it.

2.2. Organizational Constraints
===============================
Describe the organizational rules: responsibilities, scope of work and read-only areas.

Example:

- Hardware workspaces (``7_x_*_workspace``) are out of scope: they are neither read nor written.
  Each has its own agent and instructions and implements the HAL (port) API declared by the drivers.
- Read-only: ``3_2_thirdPartiesSwComp``, the git submodules (``5_buildEnviroment/**/bico_*_docker``)
  and ``_build`` (generated output).

2.3. Conventions
================

2.3.1 Coding conventions 
========================
Describe the coding conventions and guidelines used in the project, including naming conventions, code formatting, and best practices.

Example:

- Every macro and enum value starts with the project prefix ``BPB_`` (Bico Protocol Bridge), followed by the component, e.g. ``BPB_CFG_SRV_E_OK``.
  The prefix avoids name clashes with vendor SDKs and other third-party code.
- Macros are defined only in the configuration header ``4_config/<comp>Cfg.h`` of the component.
- Include guards are ``BPB_<FILE>_H``.
- The naming of functions and types follows the component and interface names of chapter 5.3.
- Third-party code keeps its own naming style and is not renamed.

2.3.2 Dependency rule
=====================
Describe which building block may call which. The blocks and packages are those defined by the software architect in chapter 5.

Example:

- A component calls only the components of the building block directly below it, through their ``3_inc`` header, see chapter 5.3, 6 and 8.
- A component that accesses the hardware calls only its own HAL (port) API ``<Drv>Port_*``, the hardware workspace implements it, see ``3_1_swComp`` HAL (Port) API.

2.3.3 Version control
=====================
Describe the version control practices used in the project, branching strategy, commit message conventions, and any other relevant guidelines.
