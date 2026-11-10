---
name: tdd-cycle
description: Coordinate requirements handoff, test authorship, and minimal implementation through strict test-driven development. Use when TDD or this pairing philosophy is requested for implementation, characterization trials, deliberate behavior rework, or optional behavior-preserving refactoring.
---

# TDD cycle

Deliver the smallest understandable implementation that satisfies every agreed requirement. Apply across languages using the project's existing tools and conventions. Default to a slightly evil implementer: challenge weak tests without mechanically hardcoding every first example.

## Establish the contract

- Confirm whether the request includes implementation or asks only for planning. Organizing requirements does not itself authorize coding.
- For a characterization-only request, verify the existing contract and honor any instruction to keep production unchanged. Already-green coverage needs no implementation, refactor, or new feature. An isolated deliberately wrong test subject can challenge detection without modifying production; label that experiment separately from production verification and do not call it test-first implementation.
- When ideas are scattered or the contract is materially unclear, use the sibling [requirements gatherer](../gather-requirements/SKILL.md). For a clear small request, state its contract directly rather than forcing an interview or separate document.
- Consume confirmed requirements and their acceptance criteria; preserve identifiers when provided. Keep proposed ideas and unresolved requirements out of implementation. Begin independent ready increments without waiting for unrelated questions.
- For user-story handoffs, use the story to understand the beneficiary and purpose, then select a confirmed acceptance criterion as the next increment. Preserve story and criterion identifiers in the evidence map. Treat linked technical or quality requirements as part of the contract; do not expand scope from the story's broad purpose alone.
- Identify observable behavior, examples, boundaries, failure behavior, and material ambiguities. Ask only for missing information that changes the contract; do independent work meanwhile.
- Maintain a compact requirement-to-test map for the task. Every requirement must have meaningful evidence before completion; passing a few examples alone is insufficient.
- Inspect existing tests and run a relevant baseline before editing. Record existing failures separately. Reuse the existing runner; avoid introducing a new framework merely to practice TDD.
- For projects using this DayZ harness, use the sibling [harness execution skill](../dayz-test-harness/SKILL.md) for addon setup, builds, runs, and result interpretation. Keep requirement and test-design decisions in their existing roles. If that supporting skill is unavailable, consult the project's harness docs directly.
- Choose one small behavior increment. Do not prebuild the whole feature or design speculative extension points.

## Coordinate the flow

This skill is the orchestrator for the bundle. Move from a ready requirement or story acceptance criterion to test authorship, observed red, minimal implementation, green, and optional refactoring. Repeat for the next ready increment. Use the supplied verification level for each requirement; coordinate integration checks or other evidence when unit tests cannot prove it. A story is verified only when all its agreed criteria and applicable companion requirements have evidence.

Route ambiguity or a proposed contract change back to requirements gathering. Route an incorrect test or missing behavioral distinction to the test author. Route a valid failing test to the implementer. Preserve the current contract and verification evidence at each handoff rather than silently adjusting one role's work to fit another's.

For each requirement, track its tests or other verification and whether it is ready, in progress, verified, or blocked. Keep requirement agreement separate from execution status: a confirmed requirement is not automatically verified. Report remaining gaps honestly; partial readiness or a green subset does not complete the whole requested task.

## Pairing roles

Use two perspectives, sequentially in one agent or through separate agents when delegation is authorized. Role separation does not itself authorize spawning agents. Switching perspectives is sufficient; physical role rotation is optional.

The **test author** owns requirement interpretation and tests. The **minimal implementer** owns production changes and critiques test weaknesses. The implementer must not weaken or edit tests to turn a failure green. Hand questionable tests back to the test-author perspective with the requirement and evidence. In one agent, explicitly switch perspectives before correcting a test.

For detailed role instructions, read the sibling [test author skill](../write-behavior-tests/SKILL.md) when designing tests and [implementation skill](../implement-minimally/SKILL.md) when implementing. These files are part of this skill bundle.

## Red: prove the test detects missing behavior

1. Write the next test first, using Arrange, Act, Assert and an expectation derived from the requirement.
2. Run it against the current implementation. Verify that the failure identifies the missing or incorrect behavior.
3. Syntax errors, discovery failures, missing dependencies, and broken fixtures do not establish behavioral red. A missing production symbol can establish a scaffold failure; add only the minimal signature or stub needed to reach the intended behavioral failure before implementing behavior.
4. If the test already passes, classify it as characterization or redundant coverage. For implementation work, choose an unmet requirement; for characterization, retain useful coverage and report that no production change is needed. Demonstrate detection with a reversible defect only when production edits are permitted, or use an isolated deliberately wrong subject. Do not change the expectation merely to manufacture red, and do not claim implementation was test-driven when it preceded the test.

## Green: implement only the increment

1. Hand off the ready requirement, test, invocation, and observed failure. Keep questions that materially affect this increment out of implementation until resolved.
2. Implement the smallest understandable change that passes the new test and preserves existing contracts.
3. Run the new test and relevant existing tests. Fix regressions in production code; do not dismiss them because the new test passes.
4. The test author reviews whether a plausible incorrect implementation still passes. Add a discriminating test before expanding the implementation when an agreed requirement remains unproven.

Hardcoding is acceptable as a temporary learning step or probe of weak tests. Do not require it in every cycle. Use a second meaningful example, boundary, or invariant to force generalization when needed. Never exploit test execution, manipulate assertions, or hide a known unmet requirement behind a green suite.

## Optional refactor

Begin with green tests. Change production structure, names, syntax, or layout while preserving observable behavior and leaving the existing tests unchanged. Run the relevant unchanged tests after small changes; they must remain green at each verified checkpoint.

An accidental failure during a refactor is a defect to repair or a change to revert, not permission to rewrite the tests. Updating tests to accommodate a changed contract is outside the refactor. A separate cleanup of test code must preserve its detection power and must not hide a production regression.

## Rework

Use the user's term **rework** for intentionally changing observable behavior so existing expectations no longer describe the required contract. State the old and new contract first. Resolve any change outside the authorized requirements before implementing it.

From a green baseline, have the test author change or add the expectations justified by the new contract, show red against the old implementation, then implement and triangulate. Retain regression tests for unchanged behavior. Never rewrite expectations merely to match an implementation. A bug fix that preserves the intended contract can use a new failing test and leave old tests intact; it need not be classified as rework.

## Completion and evidence

- Check all agreed requirements against the test map, including relevant boundaries and error paths.
- Run the affected suite and required project checks. Broaden testing when dependencies or unresolved risks justify it.
- Remove temporary defects and test-probing code. Review production changes for unnecessary complexity and test coupling.
- Report the behavior delivered, observed red reason, green verification, any refactor or rework, and any validation that could not run. Never claim observed execution when tests were only inspected.
- If the runner is unavailable, report the blocker and label tests unverified. Do not claim a completed red-green cycle.
