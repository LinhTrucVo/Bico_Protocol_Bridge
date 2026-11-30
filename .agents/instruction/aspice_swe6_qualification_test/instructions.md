---
name: swe6-qualification-test
description: Use when the user asks for software qualification tests in 4_2_qualificationTest that verify the software requirements in 1_requirement (ASPICE SWE.6).
---

# SWE.6 Software Qualification Test

Read `AGENTS.md` first.

## Status: manual execution

The HIL (hardware-in-the-loop) environment and its test scripts are not available yet. Qualification tests are test cases written in `.rst`; a human executes them and records the result.

- Do not write test code or scripts.
- Never set `:verification_result:` to `passed`, `failed` or `blocked` and never fill an `Execution record`: only the human tester does. New and changed test cases are `not_run`.
- Follow the template `0_template/4_2_qualificationTest/index.rst` (rules and execution steps are in its header comment).

## Scope

- Do not read or write `7_1_esp32_workspace` or any `7_x_*` hardware workspace.
- Input: `1_requirement/<Feature>/index.rst` (`sw_req` and verification criteria).
- Output: `4_2_qualificationTest/index.rst`, need type `sw_qualification_test` with `:verifies:` to `sw_req`, ID `SWQT_<FEATURE>_<NNN>`. Every `sw_req` has at least one test case.
- When a `sw_req` changes, set the `:verification_result:` of its test cases back to `not_run`.
