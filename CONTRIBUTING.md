# Contributing to Smart Contact Book

Thank you for considering contributing to this project! This document outlines the standards and workflow we follow.

## Code of Conduct

- Be respectful and professional in all interactions
- Focus on constructive feedback
- Help maintain a welcoming environment for all contributors

## Getting Started

1. **Fork** the repository
2. **Clone** your fork locally
3. **Create a branch** for your work: `git checkout -b feature/your-feature-name`
4. **Set up** your environment (see README.md)

## Development Workflow

### Before You Start

1. Check existing issues and pull requests to avoid duplicate work
2. Open an issue to discuss significant changes before implementing
3. Ensure you have the required development tools (GCC/MinGW-w64 or MSVC)

### Making Changes

#### Code Standards

- **Style**: Follow existing code conventions
  - Use 4 spaces for indentation (no tabs)
  - Keep functions focused and single-purpose
  - Add comments for complex logic
  - Use meaningful variable names

- **Memory Management**
  - Always free allocated memory
  - Check return values from `malloc`, `realloc`, `fopen`
  - Initialize variables before use

- **Error Handling**
  - Handle file operation failures gracefully
  - Provide meaningful error messages to users
  - Use `printError()` helper for diagnostic output

#### Security Requirements

- **NEVER commit sensitive data**
  - No passwords, API keys, or secrets in code
  - Use environment variables for configuration
  - Review `.gitignore` before committing

- **Input Validation**
  - Validate all user inputs
  - Use `promptLine()` helper for consistent input handling
  - Check array bounds

- **Secret Scanning**
  - Run GitGuardian or similar scanner before pushing
  - Command: `git diff` to review changes

### Commit Guidelines (GitRoll Standards)

#### Commit Message Format

```
<type>: <subject>

<body>

<footer>
```

**Types:**
- `feat`: New feature
- `fix`: Bug fix
- `refactor`: Code restructuring without behavior change
- `docs`: Documentation changes
- `test`: Adding or updating tests
- `chore`: Build/tooling changes
- `security`: Security improvements

**Examples:**
```
feat: add CSV import functionality

Implement CSV import to load contacts from external files.
- Parse CSV with proper error handling
- Validate data before inserting
- Show progress for large imports

Closes #42
```

```
security: remove hardcoded default password

Replace hardcoded authentication with environment variable.
This prevents credential exposure in version control.

BREAKING CHANGE: Users must now set SMART_CONTACT_BOOK_PASSWORD
```

#### Commit Best Practices

1. **Keep commits atomic** - One logical change per commit
2. **Write clear messages** - Explain what and why, not how
3. **Reference issues** - Use `Closes #123` or `Fixes #456`
4. **No WIP commits** - Squash before merging
5. **Test before committing** - Ensure code compiles and runs

### Building and Testing

```powershell
# Build
gcc smart_contact_book.c -o contact-book.exe

# Set required environment variable
$env:SMART_CONTACT_BOOK_PASSWORD = "test123"

# Run
.\contact-book.exe

# Clean
Remove-Item contact-book.exe, contacts.dat, undo.dat, contacts.csv -ErrorAction SilentlyContinue
```

### Pre-Commit Checklist

- [ ] Code compiles without warnings
- [ ] No memory leaks (test with Valgrind on Linux if possible)
- [ ] All functions have error handling
- [ ] No hardcoded credentials or secrets
- [ ] `.gitignore` excludes all build artifacts and data files
- [ ] `git diff` reviewed - no unintended changes
- [ ] `git status` clean - no untracked sensitive files
- [ ] Commit message follows guidelines
- [ ] Documentation updated if needed

## Pull Request Process

1. **Update Documentation**
   - Update README.md if adding features
   - Add comments to complex code
   - Update SECURITY.md for security changes

2. **Create Pull Request**
   - Use a clear title describing the change
   - Fill out the PR template (if available)
   - Link related issues
   - Add `Closes #issue` to auto-close issues

3. **PR Description Should Include**
   - What changed and why
   - How to test the changes
   - Screenshots (if UI changes)
   - Breaking changes (if any)
   - Security implications (if any)

4. **Review Process**
   - Address reviewer feedback promptly
   - Keep discussions professional
   - Update commits as needed
   - Squash commits before merge if requested

## Project Structure

```
smart_contact_book/
├── .gitignore              # Excluded files/patterns
├── README.md               # Project documentation
├── SECURITY.md             # Security policy
├── CONTRIBUTING.md         # This file
├── smart_contact_book.c    # Main application source
├── contacts.dat            # Runtime data (git-ignored)
├── undo.dat               # Runtime data (git-ignored)
└── contacts.csv           # Export data (git-ignored)
```

## Feature Requests

- Open an issue with the `enhancement` label
- Describe the use case and benefits
- Be open to discussion and alternative solutions

## Bug Reports

Include:
- Steps to reproduce
- Expected behavior
- Actual behavior
- Environment (OS, compiler version)
- Relevant logs or error messages

## Questions?

- Open a GitHub issue with the `question` label
- Check existing issues and documentation first

## License

By contributing, you agree that your contributions will be licensed under the same license as the project.

---

Thank you for helping improve Smart Contact Book! 🎉
