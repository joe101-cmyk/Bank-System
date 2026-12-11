# Bank System (Basic)

A console-based C++ banking demo that models the essentials of account
management: creating accounts, depositing, withdrawing, checking balances, and
administrative/management screens. It is an educational OOP project — classes,
encapsulation, file-backed persistence and a text menu — rather than a
production banking system.

---

## Features

- Create accounts with basic validation.
- Deposit and withdraw funds with balance/minimum-balance rules.
- Check account balance.
- Employee/admin management screens (`AdminManager`, `EmployeeManager`,
  `ClientManager`).
- Persistent counters (`lastClientId.txt`, `lastEmployeeId.txt`,
  `lastAdminId.txt`) so IDs continue across runs.
- File/data helpers and a parser for console input.

> This is a learning project. Password/account handling and persistence are
> intentionally simple and are **not** suitable for real money or sensitive
> data without a security review.

---

## Technology stack

| Layer      | Choice                                                   |
| --------- | -------------------------------------------------------- |
| Language   | C++17 (OOP: classes, inheritance, polymorphism)           |
| UI         | Console / text menu                                      |
| Persistence| Plain-text data files                                    |
| Build      | g++ / MSVC (C++17)                                       |

---

## Project structure

```
Bank-System/
├── include/            Headers for every domain class
│   ├── Admin.h
│   ├── AdminManager.h
│   ├── Client.h
│   ├── ClientManager.h
│   ├── DataSourceInterface.h
│   ├── Employee.h
│   ├── EmployeeManager.h
│   ├── FileManager.h
│   ├── FilesHelper.h
│   ├── Parser.h
│   ├── Person.h
│   ├── Screens.h
│   └── Validator.h
├── Admin.cpp           Admin domain logic
├── AdminManager.cpp    Admin management screens
├── Client.cpp          Client domain logic
├── ClientManager.cpp   Client management screens
├── Employee.cpp        Employee domain logic
├── EmployeeManager.cpp Employee management screens
├── FileManager.cpp     File persistence helpers
├── FilesHelper.cpp     Generic file helpers
├── Parser.cpp          Input parsing
├── Person.cpp          Person domain logic
├── Screens.cpp         Console screens/menu
├── Validator.cpp       Validation rules
├── DataSourceInterface.cpp Data source abstraction
├── lastClientId.txt    Client ID counter
├── lastEmployeeId.txt  Employee ID counter
├── lastAdminId.txt     Admin ID counter
├── BankSystem.exe      Prebuilt Windows binary (tracked artifact)
└── README.md
```

> `BankSystem.exe` and `EXAM.CPP`/`EXAM.pdf` are leftover exam/build artifacts.
> They are not needed to build from source and should be removed from tracking
> (see the improvement roadmap).

---

## Prerequisites

- A C++17 compiler: g++ (MinGW/GCC/Clang) or MSVC 2019+.
- On Windows, MinGW-w64 g++ is the quickest path.

---

## Build

From the repository root:

### Linux / macOS (GCC or Clang)

```bash
g++ -std=c++17 -Iinclude *.cpp -o bank-system
```

### Windows (MinGW g++)

```bash
g++ -std=c++17 -Iinclude *.cpp -o BankSystem.exe
```

### Windows (MSVC, from a Developer Command Prompt)

```bat
cl /std:c++17 /Iinclude /EHsc *.cpp
```

The build uses headers from `include/` and implementation files in the root.

---

## Run

Linux / macOS:

```bash
./bank-system
```

Windows:

```bat
BankSystem.exe
```

Follow the on-screen menu to create a user/account, deposit, withdraw, or check
a balance. Administrative screens are available through the menu.

### Data files

The application keeps ID counters in plain-text files at the project root:

- `lastClientId.txt`
- `lastEmployeeId.txt`
- `lastAdminId.txt`

Back them up if you care about ID continuity. Deleting them resets counters.

---

## Testing

There is no automated test suite. Verify manually:

1. Build the project without compiler errors.
2. Create a client and an employee/admin.
3. Deposit a positive amount, then withdraw more than the balance — the
   operation should be rejected.
4. Restart the app and confirm the ID counters are read.

---

## Continuous integration

GitHub Actions compiles the project with `g++ -std=c++17` on every push and pull
request (`.github/workflows/ci.yml`). The workflow builds but does not execute
the interactive console.

---

## Contributing

1. Create a branch: `feature/<slug>`, `fix/<slug>`, `docs/<slug>`, `hotfix/<slug>`.
2. Make minimal, focused changes; keep C++17 compatibility.
3. Build locally with the command above and report the compiler version.
4. Commit with Conventional Commits (`feat:`, `fix:`, `docs:`, `refactor:`,
   `test:`, `chore:`).
5. Open a PR with a summary, testing notes, and the compiler/OS used.

See `CONTRIBUTING.md` and `SECURITY.md`.

---

## License

MIT — see [LICENSE](LICENSE).