# Security Policy

## Supported versions

| Version | Supported |
| ------- | --------- |
| Latest  | :white_check_mark: |
| Older   | :x: |

## Reporting a vulnerability

Do not open a public issue for security problems. Use **Security → Report a
vulnerability** or contact the maintainer directly with details and impact.

This is a console educational project. If you find a way to corrupt its data
files, bypass validation, or expose sensitive information, please report it so
it can be fixed.

## Safety notes

- The project stores identifiers and (likely) credentials in plain-text files.
  Do not use real personal or financial data.
- Do not commit build artifacts or data files containing real information.
- Keep the compiler toolchain current and build with warnings enabled.

## Supported configurations

- C++17 compiler (GCC/Clang/MSVC)
- Linux, macOS, or Windows (MinGW/MSVC)