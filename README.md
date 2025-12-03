# Smart Contact Book

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)](https://github.com/JosephJonathanFernandes/smart-contact-book)

A feature-rich terminal-based contact manager built in C. Securely manage contacts with search, sort, undo delete, and birthday reminders.

## Table of Contents

- [Features](#features)
- [Getting Started](#getting-started)
- [Build & Run](#build--run)
- [Security Guidelines](#security-guidelines-and-git-standards)
- [Contributing](#contribution)
- [License](#license)

## Features

- ✨ Add, update, delete, and undo-delete contacts
- 🔍 Search by name, phone, or email
- 📂 Group contacts and view by category
- ⭐ Mark favorites for quick access
- 📊 Export all contacts to CSV
- 🎂 Birthday reminders for today's birthdays
- 🔒 Environment-based authentication (no hardcoded passwords)
- 💾 Dynamic memory management (no contact limits)
- 🔤 Sorted display by name

## Getting started

1. **Environment**: install a compliant C toolchain such as GCC via MinGW-w64 or Microsoft Visual C++ Build Tools.
2. **Clone** this repository and open it in your editor of choice.
3. **Security**: before running the app, set a password in your environment. The app checks the `SMART_CONTACT_BOOK_PASSWORD` variable on startup; the program will refuse to run otherwise. This avoids hard-coding credentials in source control, which aligns with GitGuardian rules.

   ```powershell
   $env:SMART_CONTACT_BOOK_PASSWORD = "<strong-password>"
   ```

## Build & Run

```powershell
# build
gcc smart_contact_book.c -o contact-book.exe

# run (after setting SMART_CONTACT_BOOK_PASSWORD)
.\contact-book.exe
```

## Security guidelines and Git standards

- **Secrets**: Never commit passwords, API keys, or environment variables to Git. Rely on runtime injection (`SMART_CONTACT_BOOK_PASSWORD`). Use `git guardian` or similar tools to scan the repo before every push.
- **Binary files**: Runtime artifacts (`*.exe`, `*.dat`, `contacts.csv`, etc.) are ignored via `.gitignore` to keep the repo clean.
- **Commits**: Keep commits small, descriptive, and playground-free. Follow [GitRoll](https://github.com/git-roll/git-roll) best practices: focus on single-responsibility commits, update documentation alongside code, and ensure a clean working tree before pushing.
- **Code review**: Document assumptions in issues or PR descriptions, include reproduction steps, and provide tests or validation notes where feasible.

## Contribution

We welcome contributions! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for detailed guidelines.

### Quick Start for Contributors

1. Create a new branch for your change:
   ```powershell
   git checkout -b feature/<short-description>
   ```
2. Run local checks and `gcc` builds before committing.
3. Describe your change clearly in the commit message and link to the relevant issue if one exists.
4. Run `git status` to ensure there are no unstaged changes beyond your work and run `git diff` to verify you only touch the intended files.
5. Push and open a pull request with a short summary, any manual testing done, and any remaining risks.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- Thanks to all contributors who help improve this project
- Inspired by classic contact management systems
- Built with 💻 in pure C by Joseph Fernandes

## Support

- 📖 [Read the documentation](README.md)
- 🐛 [Report bugs](https://github.com/JosephJonathanFernandes/smart-contact-book/issues)
- 💡 [Request features](https://github.com/JosephJonathanFernandes/smart-contact-book/issues)
- 🔒 [Security policy](SECURITY.md)
