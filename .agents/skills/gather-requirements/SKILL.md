---
name: gather-requirements
description: Organize scattered ideas, feature requests, and corrections into discrete user stories with testable acceptance criteria and focused questions. Use before test design when the behavioral contract is unclear, or for requirements-only planning and interviews.
---

# Gather requirements

Turn the user's ideas into the smallest useful behavioral contract, expressed as user stories and acceptance criteria. Preserve their intent and distinguish what they requested from what you inferred. This skill gathers and clarifies requirements; it does not authorize implementation or require a formal sign-off ceremony.

## Extract and classify

- Read the available conversation and relevant project context before asking questions. Summarize the intended outcome in plain language.
- Separate required behavior, explicit constraints, optional ideas, implementation suggestions, and open questions. An exploratory statement such as "maybe" does not automatically become a requirement.
- Preserve explicit technical choices as constraints. For suggestions, capture the underlying purpose without prematurely committing to an architecture.
- Treat existing code and tests as evidence of current behavior, not proof of desired behavior. Identify conflicts with the user's requested outcome.
- Record excluded scope only when explicitly stated or needed to resolve a real ambiguity. Do not invent extra features, prohibitions, error behavior, or compatibility commitments.

## Form discrete user stories

Give each story a stable identifier such as `R-001` and a short outcome-focused title. Preserve existing requirement identifiers when converting their language to stories. Use:

> As a [specific user or stakeholder], I want [capability or outcome], so that [value or purpose].

Use the user's vocabulary and actual beneficiaries. Do not invent a persona or business benefit, use "the system" as a fictional user, or substitute a code task such as "create a class" for a user outcome. Mark uncertain role or purpose as proposed or unresolved. Ask about it when it changes scope; a missing narrative detail need not block otherwise unambiguous, authorized behavior.

Keep each story focused on one useful outcome with independently assessable acceptance criteria. Split separate outcomes into separate stories. Prefer a small usable slice of behavior over separate database, service, and UI stories. A broad aspiration is a parent goal until it can be decomposed into ready stories; do not implement its unspecified implications.

For each story record:

- **Story:** The role, desired capability, and purpose in the form above.
- **Source and status:** A short paraphrase of the supporting user statement or project contract. Mark `confirmed`, `proposed`, or `unresolved`. Explicit, unambiguous user instructions can be confirmed without asking again. Inferences and recommendations remain proposed until adopted; unanswered material ambiguities remain unresolved.
- **Acceptance criteria:** Concrete observable outcomes in Given/When/Then form, with representative examples and relevant boundaries or failure cases. Derive these from the contract; label an illustrative example that depends on an undecided rule as proposed. Give criteria identifiers such as `AC-01` within the story when multiple criteria need traceability.
- **Verification:** Unit, integration, contract, end-to-end, measurement, or manual verification, chosen according to the actual obligation. Split verification across levels when needed. Never promise that mocked unit tests prove a real integration.
- **Dependencies or open questions:** Include only those that affect this story. Preserve user-specified priority; otherwise identify a suggested order as a suggestion.

Write **Given** as relevant initial conditions, **When** as one logical action or event, and **Then** as the observable outcome. Use additional clauses for related conditions or consequences. Avoid private implementation details and vague assertions such as "works correctly." Include concrete values when the agreed contract supports them. This is a language convention; it does not require Gherkin files or a BDD framework.

Keep technical constraints, cross-cutting quality requirements, and necessary enabling work as explicit companion records linked to affected stories. Give independently verifiable obligations stable identifiers and verification criteria. Do not force these into fictional user stories or drop them because they do not fit the sentence template. Label enabling tasks as implementation work, not user value.

Keep the record proportional to the task. A small change can use a few lines in chat; use the project's existing requirements document for sustained work when appropriate. Do not create a tracking system or duplicate the same contract across files.

Acceptance criteria are a contract, not a test implementation. Given/When/Then describes behavior; Arrange/Act/Assert structures executable tests. Test design belongs to the test-author role. One story or criterion may need several tests at different levels; one test can provide evidence for several closely related obligations.

## Interview for material gaps

- Prioritize contradictions, missing outcomes, unclear boundaries, and scope choices that would produce materially different code or tests.
- Ask a small batch of focused questions in language the user understands. Offer concrete options when helpful, explaining a tradeoff without selecting a product rule for them.
- Ask about error paths, permissions, concurrency, persistence, or performance only when the actual feature makes them relevant. Avoid a universal checklist that expands a small request.
- Convert vague qualities such as "fast" into measurable acceptance criteria only when they matter. Ask for the meaningful limit or state a proposed measurement; do not invent a number and call it agreed.
- Continue organizing and inspecting independent work while awaiting answers. Keep dependent requirements unresolved; elapsed time and silence do not confirm a proposed contract.
- Reuse answers already provided. Clear authorized requirements can proceed without waiting for unrelated open questions. Do not repeatedly ask the user to approve the whole document.

Stop interviewing when the next useful increment has an unambiguous observable outcome and its material dependencies are resolved. Remaining optional ideas may stay in a separate proposed list. Avoid seeking certainty about hypothetical future features.

## Handoff

Provide a compact contract containing:

1. The desired outcome and the scope authorized so far, including whether the request is planning-only or includes implementation.
2. Confirmed user stories and companion requirements with their identifiers, acceptance criteria, sources, and verification levels.
3. Proposed ideas and unresolved questions, clearly separate from implementable requirements.
4. The smallest ready increment and any dependencies. Mark a suggested sequence as such.

A story increment is ready for test design when its behavioral contract is confirmed, its outcome is observable through acceptance criteria, and no unresolved question materially changes that increment. Keep any proposed narrative wording visible as such. Companion requirements must also have a confirmed, verifiable contract before implementation. Readiness does not mean implementation or verification is complete.

For implementation requests, hand the ready contract to the sibling [TDD cycle skill](../tdd-cycle/SKILL.md). For requirements-only requests, finish with the organized contract and questions; do not begin coding. This skill must also work independently of the other skills.

When new information changes the contract, preserve identifiers for unchanged obligations, mark replaced or withdrawn obligations, and state the behavior difference. Add newly discovered requirements through the same clarification process. Do not rewrite the contract simply because an implementation or test was inconvenient.
