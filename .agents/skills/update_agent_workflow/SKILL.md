---
name: update_agent_workflow
description: "Use when the user asks to change, update, add or remove anything in the Bico Protocol Bridge agent workflow: AGENTS.md, .agents/instruction/*, .agents/index.rst or its puml diagrams, gates, roles, traceability (Sphinx-Needs types and links), or the agents in .agents/agentsConfig and .github/agents. Propagates the change to every related file so the workflow stays consistent."
---

# Update the agent workflow

The agents are built from the common instructions in `.agents/instruction/` and the common rules in `AGENTS.md`.
When one of them changes, every file that restates it must change in the same task.

Do not read or write `7_x_*` hardware workspaces or `_build`.

## Terminology

The files in `.agents/instruction/` are called **instruction** (never "skill"). They are given to an agent by explicit path, not picked by the model.

## Where each fact lives

| Changed | Also update |
|---|---|
| `.agents/instruction/<step>/instructions.md` (inputs, outputs, need type, link, ID, done criteria) | Traceability table in `.agents/index.rst`; `.agents/sweTraceability.puml`; `5_buildEnviroment/docGen/aspice_config.py` (`needs_links`, `needs_warnings`, comment block); other instructions that reference it; agent files that cite it |
| SWE.3 interface design needs (`swc`, `sw-if`, `sw-ifelement`) | `.agents/instruction/aspice_swe3_detailed_design_unit_construction/instructions.md`; `.agents/instruction/aspice_swe4_unit_verificationion/instructions.md`; each component's `2_design/<comp>Comp.rst`; `.agents/index.rst`; ARCHITECT, DESIGNER and CODER agent files |
| SWE.2 component requirement need (`swc_req`), derivation and design realization links | SWE.2/SWE.3/SWE.4 instructions; `aspice_config.py`; `.agents/index.rst`; `.agents/sweTraceability.puml`; ARCHITECT, DESIGNER and LEADER agent files |
| `AGENTS.md` (pointer table: which job refers to which file) | The files it points to (`0_template/**`, `.agents/index.rst`, `.agents/instruction/*`, `5_buildEnviroment/README.md`). Rules, scope, conventions, repository map and team table live there, never in `AGENTS.md`. Update `Constraints` and `Tasks` of the agent files if they repeat them |
| Scope rules, repository map, conventions (naming, dependency rule, HAL port API, registration, documentation) | `0_template/index.rst`, `0_template/2_architecture/2_constraints/index.rst`, `0_template/3_1_swComp/index.rst`; `AGENTS.md` pointer table if a job moves to another file; `Constraints` and `Tasks` of the agent files; `README.md` if it repeats them |
| LEADER report (content, location `.agents/.taskLogs/`) | `.agents/.taskLogs/taskLogTemplate.md` (the format); `.agents/agentsConfig/leader.md` (Constraints, Workflow, Report); `.agents/index.rst` (Agent team, How to start); `workflowGates.puml` |
| Gates, roles, who writes or reviews what | `.agents/index.rst` (Agent team, Gates, Delegated task); `agentTeam.puml`, `workflowGates.puml`, `taskSequence.puml`; `.agents/agentsConfig/leader.md` and the agent definitions of the roles involved |
| Agent definition in `.agents/agentsConfig/<name>.md` (description, constraints, tasks, checklist, report format) | The GitHub Copilot wrapper `.github/agents/<name>.agent.md`: `description` identical, body only points to the `agentsConfig` file. Platform settings (`tools`, `agents`, ...) stay in the wrapper |
| Skill in `.agents/skills/<name>/SKILL.md` (name, description) | Nothing else: GitHub Copilot reads `.agents/skills` directly, there is no wrapper |
| Need types, IDs, links | `aspice_config.py` (keep the section that derives `needs_extra_options` and `needs_extra_links` for the pinned sphinx_needs 5.1.0); instruction of the step; `.agents/index.rst`; `sweTraceability.puml` |
| Build or verification commands, coverage limit | `5_buildEnviroment/README.md` (commands, pass criteria); `.agents/index.rst` (G4, G5, Builds); `integrator.md` in `.agents/agentsConfig`; `.github/workflows/ci.yml` |

## Steps

1. State the requested change in one sentence and list the rows of the table above that apply.
2. Update the source of truth first (the instruction or `AGENTS.md`), then each dependent file from the table.
3. Search for every old term, ID or link name across `AGENTS.md`, `.agents`, `.github/agents`, `agents_plan.md` and `5_buildEnviroment/docGen`, and fix remaining hits.
4. Keep the `.github/agents` wrappers thin: they reference the `.agents/agentsConfig` file and do not restate its content.
5. Ask user if anything conflicted or not clear.
6. Report the changed files and anything that needs a user decision.

## Do not

- Leave a table, diagram or agent file with the old behaviour.
- Add content to a wrapper in `.github/agents` that is not in the file it points to.
- Change instructions or agents beyond what the user asked for.
