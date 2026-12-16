<!--
Task report template of LEADER. Copy to .agents/.taskLogs/<ticket id>.md and fill in.
Keep every heading; write "none" when a section is empty.
Use need IDs and commit hashes, do not copy file contents, logs or diffs.
Delete this comment in the copy.
-->
# Task report: <ticket id> - <title>

| Item | Value |
|---|---|
| Status | COMPLETE / STOPPED AT <gate> / BLOCKED |
| Branch | ticket/<ticket id> |
| Date | <yyyy-mm-dd> |
| Final commit | <hash> |

## Decisions needed

- <question - who decides - what is blocked>

## Summary

<2-4 sentences: what was requested, what was delivered, what was not.>

## Gates

| Gate | Result | Commit | Rounds | Note |
|---|---|---|---|---|
| G1 requirements | passed / failed / not reached | <hash> | <n> | |
| G2 architecture | | | | |
| G3 interfaces frozen | | | | |
| G4 units verified | | | | |
| G5 integrated | | | | |

## Changes

| Need type | Added | Changed | Removed |
|---|---|---|---|
| `sw_req` | | | |
| `swc_req` | | | |
| `sw_arch` | | | |
| `swc`, `sw-if`, `sw-ifelement` | | | |
| `sw_detail`, `sw_unit` | | | |
| `sw_unit_test`, `sw_integration_test` | | | |

Components touched: <list>

## Verification

| Check | Result |
|---|---|
| Unit tests | <passed>/<total> |
| Integration tests | <passed>/<total> |
| Coverage (line / branch) | <component: x % / y %> |
| Sphinx-Needs warnings | <count>, new: <list> |

## Interface changes

- `*Porting.h` changed: yes / no. If yes: <file - change - reason>.

## Findings and fixes

| Gate | Finding | Raised by | Fixed by | Result |
|---|---|---|---|---|
| | | | | |

## Deviations and open issues

- MISRA deviations: <file:line - rule - reason>
- Shared file requests not granted: <file - change>
- SWE.6 qualification tests: written / not started
- Open issues: <list>

## Agents and models

| Agent | Tasks run | Model |
|---|---|---|
| LEADER | | |
| ARCHITECT | | |
| DESIGNER | | |
| CODER | | |
| INTEGRATOR | | |
