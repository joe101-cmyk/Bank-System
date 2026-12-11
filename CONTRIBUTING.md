# Contributing to Bank System

Thanks for improving this educational C++ project.

## Ground rules

- Keep changes focused and C++17-compatible.
- Do not commit binaries (`*.exe`, `*.o`, `build/`) or data files containing real information.
- Do not commit secrets or personal data.
- Match the existing style and naming conventions.

## Development

1. Fork/branch: `feature/<slug>`, `fix/<slug>`, `docs/<slug>`, `hotfix/<slug>`.
2. Build:

   ```bash
   g++ -std=c++17 -Iinclude *.cpp -o bank-system
   ```

3. Run manually and verify the behavior you changed.
4. Commit with Conventional Commits:
   `feat: add deposit confirmation`, `fix: reject zero-amount withdrawals`,
   `docs: document build steps`.
5. Open a PR with a summary and test notes.

## Pull requests

- Describe the change, why, and how to verify.
- Reference an issue when applicable.
- Keep the diff small and reviewable.
- Ensure CI (compile) passes.

## Code style

- Clear names, small functions, consistent indentation.
- Validate user input; fail safely.
- Keep domain logic separate from console/screen code where practical.