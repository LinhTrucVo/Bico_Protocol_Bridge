.. This about the template to be used in the project

Repository Map
##############
Each work product of the project has a template folder here, copy it and follow its structure.

..  list-table::
   :header-rows: 1
   :widths: 24 36 14 26

   * - Project folder
     - Content
     - Produced by
     - Template
   * - ``1_requirement/<Feature>/``
     - Software requirements
     - SWE.1
     - ``1_requirement``
   * - ``2_architecture/``
     - Software architecture
     - SWE.2
     - ``2_architecture``
   * - ``3_1_swComp/<package>/<comp>/``
     - Component requirements (``1_swcReq``, SWE.2), detailed design, code (SWE.3), unit tests (SWE.4)
     - SWE.2, SWE.3, SWE.4
     - ``3_1_swComp``
   * - ``3_2_thirdPartiesSwComp/``
     - Third-party components (read-only, no unit test)
     - \-
     - ``3_2_thirdPartiesSwComp``
   * - ``4_1_integrationTest/``
     - Software integration tests
     - SWE.5
     - ``4_1_integrationTest``
   * - ``4_2_qualificationTest/``
     - Software qualification tests
     - SWE.6
     - ``4_2_qualificationTest``
   * - ``5_buildEnviroment/``
     - Documentation generation, unit test build, Sphinx-Needs configuration
     - \-
     - ``5_buildEnviroment/README.md``
   * - ``7_x_*_workspace/``
     - Hardware workspaces, out of scope, see ``2_architecture`` chapter 2.2
     - Separate agent
     - \-
   * - ``_build/``
     - Generated output, never edit
     - Build scripts
     - \-

Documentation Rules
###################
- Documents are reStructuredText, diagrams are PlantUML.
- Each new folder has an ``index.rst``, included in the toctree of its parent ``index.rst``.
- Traceability uses the Sphinx-Needs types and links of ``5_buildEnviroment/docGen/aspice_config.py``.
  The ids, links and the step that writes each need are in the chapter Traceability of ``.agents/index.rst``.