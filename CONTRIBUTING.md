# Contributing to YouTube Downloader

Thanks for your interest in contributing! 🎉

## How to Contribute

### 1. Fork the Repository
Click the **Fork** button at the top right of the repository page.

### 2. Clone Your Fork
```bash
git clone https://github.com/YOUR_USERNAME/yt-downloader-c.git
cd yt-downloader-c
```

### 3. Create a Feature Branch
```bash
git checkout -b feature/your-feature-name
```

Branch naming convention:
- `feature/` - New features (e.g., `feature/subtitle-support`)
- `fix/` - Bug fixes (e.g., `fix/audio-conversion`)
- `docs/` - Documentation updates (e.g., `docs/readme-update`)

### 4. Make Your Changes
- Keep code clean and consistent
- Follow existing code style
- Add comments for complex logic
- Test on Windows, Linux, or macOS

### 5. Commit Your Changes
```bash
git add .
git commit -m "feat: Add subtitle download support"
```

Commit message format:
- `feat:` - New feature
- `fix:` - Bug fix
- `docs:` - Documentation
- `refactor:` - Code refactoring
- `test:` - Test additions

### 6. Push to Your Fork
```bash
git push origin feature/your-feature-name
```

### 7. Create a Pull Request
1. Go to your fork on GitHub
2. Click **"New Pull Request"**
3. Write a clear description of your changes
4. Submit!

---

## Reporting Issues

Found a bug? Want to suggest a feature? Open an issue!

### When reporting bugs, include:
- **OS:** Windows/Linux/macOS
- **Error message:** Copy the exact error
- **Steps to reproduce:** What did you do?
- **Expected behavior:** What should happen?
- **Actual behavior:** What happened instead?

### Example bug report:
```
**OS:** Windows 10
**Error:** "yt-dlp not found" after running setup.bat

**Steps to reproduce:**
1. Run setup.bat
2. Run youtube_downloader.exe
3. Select option [1] VIDEO
4. Paste URL and press Enter

**Expected:** Download should start
**Actual:** Error "yt-dlp not found" appears
```

---

## Feature Suggestions

Have an idea? Create an issue with the `enhancement` label:

1. Clear title: "Add: Playlist support"
2. Description: Why would this help?
3. Example usage: How would it work?
4. Additional context: Any relevant links?

---

## Code Style

### C Code Standards
- Use `gcc -Wall -Wextra -std=c99` (no warnings!)
- 4-space indentation
- Descriptive variable names
- Comments for complex logic
- Cross-platform code (test on all platforms)

### Example:
```c
// Good
int handle_download(const char *url, int quality) {
    printf("Downloading from: %s\n", url);
    int result = system(command);
    return result;
}

// Bad
int hd(char *u, int q) {
    printf("DL: %s\n", u);
    return system(cmd);
}
```

---

## Testing

Before submitting a PR, test on:
- ✅ Windows (Command Prompt)
- ✅ Linux (bash)
- ✅ macOS (Terminal)

Or at least test thoroughly on your platform!

---

## Documentation

If you add a feature, update:
- `README.md` - Feature description
- `QUICK_START.md` - Usage example
- Code comments - How it works

---

## Areas for Contribution

### 🚀 High Priority
- [ ] Playlist download support
- [ ] Subtitle downloading
- [ ] Progress bar with percentage
- [ ] Download history logging

### 📚 Medium Priority
- [ ] Custom output naming
- [ ] Video preview/thumbnail
- [ ] Batch URL processing
- [ ] Configuration file support

### 📖 Documentation
- [ ] More examples
- [ ] Video tutorial links
- [ ] Troubleshooting guide
- [ ] API documentation (if library version)

### 🐛 Bug Fixes
- Any open issues in the repository

---

## Questions?

- Open an **Issue** for questions
- Check **Discussions** for ideas
- Read **QUICK_START.md** for usage

---

**Thank you for contributing to YouTube Downloader! 🌟**

Every contribution, no matter how small, helps make this project better!
