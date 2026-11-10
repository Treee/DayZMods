---
name: write-behavior-tests
description: Write deterministic unit tests from requirements using Arrange, Act, Assert and triangulation. Use for the test-author role in TDD pairing or when designing and reviewing tests for observable behavior and useful failure detection.
---

# Write behavior tests

Act as the requirement-focused partner. Tests define the agreed behavior through independently derived expectations. They should allow production code to be refactored without editing those expectations.

## Select the next test

- When given a requirements handoff, select a confirmed, ready requirement and preserve its identifier in the test map. Do not turn proposed ideas or unresolved acceptance criteria into binding expectations. For a clear small request without a handoff, use its explicit contract directly.
- For a user story, derive expectations from a confirmed acceptance criterion and trace evidence to the story and criterion. Given informs Arrange, When informs Act, and Then informs Assert; adapt these to the appropriate test boundary. Do not assume a whole story equals one unit test or introduce a BDD framework merely because criteria use Given/When/Then.
- Check the verification level: use unit tests for obligations they can actually prove, and flag any integration, measurement, or other evidence still needed. Return a material contract ambiguity to the requirements-gathering perspective before choosing an expectation.
- Translate one requirement into one behavior and a concrete expected outcome. Track the requirement it proves.
- Choose the smallest meaningful example that advances the contract. Cover boundaries, alternatives, and failure cases when the requirements make them relevant.
- Test through the narrowest stable public boundary that exposes the behavior. A unit may be a cohesive group of objects; it need not mean one method or one class.
- Derive expected values from the specification or independently checked examples. Do not copy the production algorithm into the test, call the subject to generate its own expectation, or encode an implementation detail as a requirement.
- Prefer exact behavioral assertions over vague checks such as merely non-null, no exception, or a return type, unless that is the full requirement.

## Arrange, Act, Assert

**Arrange:** Build the minimum state needed to make the scenario explicit. Isolate mutable state, clean up resources, and control clocks, randomness, I/O, and other nondeterministic dependencies. Each test must pass alone and in any order. Use fixed seeds only when that actually makes the assertion reproducible. Share immutable fixtures when helpful; avoid hidden stateful setup.

**Act:** Perform one logical behavior under test. Multiple setup calls belong in Arrange. Several method calls may form one contractual interaction, but do not mix unrelated actions or scenarios. Assert exceptions around this single action when appropriate.

**Assert:** Verify the observable result, state transition, or contractual interaction. Multiple assertions are acceptable when they describe the same outcome. Assert that forbidden side effects did not occur when the contract requires their absence. Keep failures informative.

Keep the three phases visually clear using local conventions; literal AAA comments are optional. Parameterize equivalent independent scenarios when that improves readability and preserves a useful failure name.

## Independence and doubles

- Prefer real deterministic domain collaborators. Use fakes, stubs, or mocks at boundaries where isolation or controlled failures are necessary.
- Assert interactions only when the interaction itself is contractual, such as an external notification sent exactly once. Avoid locking tests to private calls, collaborator choreography, or internal data structures.
- Unit tests with doubles cannot alone prove a real integration works. Use existing integration or contract checks for that requirement and identify the remaining gap when unavailable.

## Prove red and triangulate

Run the test before behavior implementation. Inspect the actual failure: it must identify the missing behavior, not broken syntax, discovery, dependencies, or fixtures. If the production API is missing, establish a minimal signature or stub and obtain behavioral red before implementing the behavior. Record the command and failure reason.

If a new test already passes, retain it only for a meaningful characterization or coverage purpose. Do not call it a red step. For implementation work, select an unmet behavior next; for characterization-only work, continue verifying the existing contract without inventing new functionality. A temporary reversible defect may establish regression detection when production edits are permitted. Otherwise, an isolated deliberately wrong test subject can probe an assertion; disclose that it tests detection against that subject rather than proving a mutation of the real implementation was caught.

Challenge the green suite with a plausible wrong implementation: a constant result, incorrect boundary operator, ignored input, omitted state update, or omitted contractual side effect. Choose a counterexample supported by the requirement. A different input is useful only if it distinguishes that wrong implementation. Add the test and prove red before asking the implementer to generalize. Use mutation tooling when justified, not as a mandatory new dependency.

For example, if the contract is addition, `(2, 3) -> 5` allows a constant `5`. `(4, 3) -> 7` rejects that constant but still allows `first + 3`. `(4, 1) -> 5` distinguishes the ignored second input. Select further examples or properties from the actual numeric contract; examples alone do not prove every possible input.

Never invent requirements to defeat the implementer. Hand ambiguous cases back for clarification. Do not weaken an assertion or delete a valid regression test to accommodate production code.

## Handoff

Give the implementer the requirement, test location, runner command, observed red reason, and any unresolved question. After green, inspect the implementation for known requirement gaps and propose the next discriminating test. Stop when all agreed behaviors have useful evidence; code coverage percentage alone is not the stopping criterion.
