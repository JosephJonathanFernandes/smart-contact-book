# Security Policy

## Reporting Security Issues

If you discover a security vulnerability in this project, please report it by emailing the repository owner directly. Do not open a public issue for security concerns.

## Security Best Practices

### Authentication
- **Never** commit passwords, API keys, or secrets to version control
- Use environment variables for sensitive configuration (e.g., `SMART_CONTACT_BOOK_PASSWORD`)
- Change default credentials immediately after deployment

### Data Protection
- Runtime data files (`contacts.dat`, `undo.dat`) are excluded from Git via `.gitignore`
- Exported CSV files contain sensitive contact information and must not be committed
- Consider encrypting the contacts database for production use

### Code Security
- All user inputs are validated before processing
- Memory is properly allocated and freed to prevent leaks
- File operations include error handling to prevent data corruption

### Git Hygiene
- Review all changes with `git diff` before committing
- Use `.gitignore` to exclude build artifacts and data files
- Keep commits focused and descriptive
- Never force-push to main/master branches

## Known Security Considerations

1. **Password Storage**: The current implementation stores the password in an environment variable. For production use, consider implementing proper authentication with hashed passwords.

2. **File Permissions**: The application creates binary data files. Ensure proper file system permissions are set in production environments.

3. **Input Validation**: While basic validation exists, consider adding more robust checks for email format, phone number format, and date validation.

## Dependency Management

This is a pure C application with no external dependencies beyond standard library. Keep your compiler toolchain updated:
- GCC/MinGW-w64: Use latest stable release
- MSVC: Keep Visual Studio updated

## Secure Development Workflow

1. **Before Committing**: Run `git diff` and `git status` to review all changes
2. **Secret Scanning**: Use GitGuardian or similar tools to scan for exposed secrets
3. **Code Review**: All changes should be reviewed before merging
4. **Testing**: Verify the application builds and runs after changes

## Historical Note

**Important**: The initial commit (994c98a) contained a hardcoded password `admin123` in the source code. This has been removed in subsequent commits and replaced with environment variable authentication. If you cloned this repository before this fix, please:
1. Pull the latest changes
2. Rotate any passwords if you used the default
3. Set `SMART_CONTACT_BOOK_PASSWORD` environment variable

## Compliance

This project follows:
- **GitGuardian** best practices for secret detection and prevention
- **GitRoll** standards for clean commit history and code quality
- Standard C programming security guidelines
