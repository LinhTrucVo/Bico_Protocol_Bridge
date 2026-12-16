# Bico Protocol Bridge - Agent Instructions

## Purpose

The device receives commands over a serial interface and controls peripherals (Analog, Digital I/O, PWM, I2C, SPI, NVM).
Development follows ASPICE 4.0 SWE.1 to SWE.6.
This file only says where to look. The rules and the how-to are in the files below, do not restate them here.

## Before any work

Read `0_template/2_architecture/2_constraints/index.rst` (chapter 2): scope (hardware workspaces `7_x_*` are out of scope, work only above the HAL), read-only folders, dependency rule, naming prefix.

## Where to look

| To do | Refer to |
|---|---|
| Know which folder holds which work product, and its template | `0_template/index.rst` (Repository Map) |
| Process a ticket (change request given in the chat): agents, gates, shared files, change detection, change rule | `.agents/index.rst`; the agent definitions are in `.agents/agentsConfig/`, start with **LEADER** |
| Do a SWE step: inputs, outputs, need types, links, done criteria | `.agents/instruction/<step>/instructions.md`; step overview in `.agents/index.rst` (Traceability) |
| Write software requirements (SWE.1) | `0_template/1_requirement` |
| Write the architecture (SWE.2) | `0_template/2_architecture/index.rst` (arc42 chapters) |
| Naming (`BPB_` prefix), coding conventions, dependency rule between building blocks, version control | `0_template/2_architecture/2_constraints/index.rst` (chapter 2.3) |
| Create or change a component: folder structure, file names, naming, traceability ids, registration | `0_template/3_1_swComp/index.rst` and the reference component `configService` |
| Declare the HAL (port) API of a driver | `0_template/3_1_swComp/index.rst` (HAL (Port) API) |
| Integrate a 3rd-party library | `0_template/3_2_thirdPartiesSwComp/index.rst` |
| Write integration tests (SWE.5) | `0_template/4_1_integrationTest/index.rst` |
| Write qualification tests (SWE.6) | `0_template/4_2_qualificationTest/index.rst` |
| Write documentation (reStructuredText, PlantUML, toctree) | `0_template/index.rst` (Documentation Rules) |
| Build, run tests, check coverage and warnings | `5_buildEnviroment/README.md` |
| Change the agent workflow itself | skill `update_agent_workflow` |
