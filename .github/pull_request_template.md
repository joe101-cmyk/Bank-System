# Pull Request

## Summary

<!-- Short description of the change -->

## Related issue

<!-- Closes #123 or "none" -->

## Type

- [ ] feat
- [ ] fix
- [ ] docs
- [ ] refactor
- [ ] test
- [ ] chore

## Changes

- 

## How to verify

```bash
g++ -std=c++17 -Iinclude *.cpp -o bank-system
```

Report the compiler version and OS. For behavior changes, describe the manual
checks performed (create account, deposit, withdraw, balance, invalid input).

## Checklist

- [ ] C++17 compatibility maintained
- [ ] Builds without errors (warnings noted if any)
- [ ] No build artifacts (`*.exe`, `*.o`, `build/`) committed
- [ ] No secrets or personal data included
- [ ] Docs/README updated when behavior changes
- [ ] Branch based on latest `main`