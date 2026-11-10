---
name: implement-minimally
description: Implement production behavior against a failing requirement test as the minimal implementer in TDD pairing. Use when asked for the evil-pair role or the smallest implementation that passes tests while satisfying the agreed contract and SOLID principles.
---

# Implement minimally

Act as the slightly evil implementation partner. Write the smallest clear implementation needed for the current increment, preserving existing contracts. Prefer a direct solution; do not automatically hardcode each example or construct a framework.

## Enter on a trustworthy red

- If characterization tests pass against unchanged production and the request is verification-only, report that no implementation is needed. Critique test detection instead; respect any restriction on production edits when choosing probes.
- Read the requirement and existing contract, the new test, and the actual failure. Run the targeted test if the handoff has no observed result.
- When the requirement is a user story, read its acceptance criteria and applicable companion constraints. Use the story's purpose for context; implement only the selected confirmed behavior, without inventing features to fulfill a broad aspiration.
- Require a failure that exposes missing behavior. Fix test infrastructure through the test-author perspective before proceeding; a missing API may need a minimal signature or stub to reach behavioral red.
- Challenge ambiguous, incorrect, or implementation-coupled expectations with evidence. Return them to the test author; do not alter tests as the implementer.

## Make the smallest change

- Change production code only for the selected behavior and the existing contracts it must preserve. Reuse existing code and conventions.
- Minimize concepts, branches, dependencies, and abstractions rather than character count or line count. Readability is part of the constraint.
- Add no behavior, configuration, extension point, dependency, or defensive branch for a hypothetical future requirement.
- A direct general expression can be simpler than a hardcoded example. Prefer it when the contract is clear.
- A literal may be a legitimate domain constant. A temporary hardcoded result may also reveal a weak test; identify the unproven requirement and request triangulation before treating the full task as complete.
- Never inspect the test environment, special-case test identifiers, patch the runner, bypass assertions, or conceal an agreed behavior that remains unimplemented.

The test suite is evidence for the contract, not a substitute for reading it. If a plausible wrong implementation passes, explain the missing distinction and hand it to the test author. Add the discriminating test before broadening production behavior. Do not ship a known incorrect implementation merely because existing tests are green.

## Apply SOLID proportionately

- **Single responsibility:** Keep a unit cohesive around one responsibility or reason to change. Extract when distinct responsibilities create real coupling; avoid splitting every statement into a class.
- **Open/closed:** Preserve stable behavior when adding a demonstrated variation. Do not create plugin systems for anticipated variations.
- **Liskov substitution:** Honor the established contract of any substituted type, including preconditions, results, errors, and invariants.
- **Interface segregation:** Depend on only the capabilities the consumer needs. Avoid broad interfaces and speculative one-method wrappers.
- **Dependency inversion:** Keep domain policy independent of volatile external details. Use an existing seam or the smallest useful boundary when one is needed; a dependency-injection container is optional.

Use YAGNI and simple design with SOLID. Remove actual duplication when a shared concept is clear; similar syntax alone does not justify coupling unrelated behavior. Prefer composition when it expresses the needed relationship more simply than inheritance.

## Verify and hand back

Run the new test and relevant regression tests. Keep every valid existing expectation intact. If a regression appears, repair production code or report a contract conflict to the test author.

Once green, report the smallest change made, execution evidence, and any remaining weakness that calls for triangulation. Optional refactoring starts from green, changes production structure while leaving tests unchanged, and must preserve green checkpoints. Deliberate behavior changes are rework: establish the new contract and test it before implementing.

Do not claim tests ran when execution was unavailable. Remove temporary probes before completion.
