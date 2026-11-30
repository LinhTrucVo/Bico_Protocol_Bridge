Chapter 2. Architecture Constraints
###################################

2.1. Technical Constraints
==========================
Describe the tools and technologies used in the project, including programming languages, frameworks, libraries, and any other technical dependencies.
Example: use git for version control, CMake for build management, and C/C++ as the programming language.

2.2. Organizational Constraints
===============================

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

2.3.2 Version control
=====================
Describe the version control practices used in the project, branching strategy, commit message conventions, and any other relevant guidelines.
