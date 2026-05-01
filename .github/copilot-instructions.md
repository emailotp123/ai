# Copilot Instructions - Simple Lab Style

Use these rules when generating new code in this workspace.

## General Style

- Keep solutions simple, procedural, and beginner-friendly.
- Prefer C (or C++ only if file is .cpp), with standard headers only.
- Use global arrays/variables when it keeps the code simpler.
- Avoid advanced language features (classes, templates, STL-heavy usage).
- Keep functions short and focused.
- Use clear, plain names (e.g., `solve`, `printBoard`, `isSafe`).
- Keep comments minimal and only for non-obvious steps.

## Formatting

- K&R-style layout with braces on the next line.
- 4-space indentation.
- One statement per line.
- Leave blank lines between functions.

## Input/Output

- Use `printf/scanf` in C, `cout/cin` in C++.
- Keep prompts simple and direct.
- Print results step-by-step when demonstrating algorithms.

## Algorithm Approach

- Prefer straightforward loops and conditionals.
- Use small helper functions for repeated tasks.
- Use arrays for queues/stacks instead of complex data structures.
- If recursion is used, add a simple base case and clear backtrack.

## Constraints

- Avoid dynamic memory unless necessary.
- Avoid complex error handling; keep checks minimal and clear.
- Keep constants as `#define` or `const` at the top.
