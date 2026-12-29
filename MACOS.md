# macOS Guide

Step-by-step guide to install, compile, and run **Social Media Downloader** on macOS (Apple Silicon and Intel).

## What You Need to Download

1. **Homebrew** (recommended for installing dependencies)
2. **Xcode Command Line Tools** (includes `gcc`/`clang` and `make`)
3. **Python 3**, **yt-dlp**, and **ffmpeg**

---

## Automated Installation (Recommended)

If you already have [Homebrew](https://brew.sh/) installed, clone the repository and run the setup script:

```bash
git clone https://github.com/aam-user/social_downloader.git
cd social_downloader
chmod +x setup.sh
./setup.sh
```

---

## Manual Installation

1. Install Apple's compiler tools:
   ```bash
   xcode-select --install
   ```
2. Install Python and ffmpeg via Homebrew:
   ```bash
   brew install python3 ffmpeg
   ```
3. Install `yt-dlp` and compile the program:
   ```bash
   pip3 install -U yt-dlp
   make
   ```

---

## Running

```bash
./social_downloader
```

Downloaded files are saved under:
- `downloads/youtube/`
- `downloads/facebook/`
- `downloads/instagram/`
- `downloads/tiktok/`
