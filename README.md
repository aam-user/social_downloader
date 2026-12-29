# Social Media Downloader v2.1 - Cross-Platform Edition

🎥 A modern C CLI application to download video and audio from **YouTube**, **Facebook**, **Instagram**, and **TikTok** with cross-platform support.

## ✨ What's New in v2.1

- ✅ **Multi-platform support**: Download from **YouTube**, **Facebook**, **Instagram**, and **TikTok**
- ✅ **Automatic URL detection**: Automatically detects the platform from the pasted link
- ✅ **Organized downloads**: Saves files into `downloads/youtube/`, `downloads/facebook/`, `downloads/instagram/`, and `downloads/tiktok/`
- ✅ **Cross-platform**: Windows, Linux, macOS
- ✅ **Automated setup**: Installs `yt-dlp` and `ffmpeg` dependencies
- ✅ **Multiple formats**:
  - 🎬 Video: MP4, WEBM, AVI, MOV
  - 🎵 Audio: MP3, M4A, WAV, OPUS, FLAC
- ✅ **Quality & resolution control**: BEST, HIGH, MEDIUM, LOW

## 🎯 Features

### Video
- MP4 (Universal compatibility)
- WEBM (High quality)
- AVI (Legacy)
- MOV (macOS)
- Resolution: 4K / 1080p / 720p / 480p

### Audio
- MP3 (Standard)
- M4A (Apple)
- WAV (Lossless)
- OPUS (Modern compressed)
- FLAC (Lossless)
- Bitrate: 320kbps / 256kbps / 192kbps / 128kbps

## 📋 OS-Specific Guides

Choose the guide for your operating system (what to download, how to install, and how to run):

- 🪟 **[Windows](WINDOWS.md)** — Full guide (`winget` / `choco`, `setup.bat`, `social_downloader.exe`)
- 🐧 **[Linux (Debian / Ubuntu / Fedora / Arch)](LINUX.md)** — Full guide (`apt` / `dnf` / `pacman`, `setup.sh`, `./social_downloader`)
- 🍎 **[macOS](MACOS.md)** — Full guide (Homebrew, Xcode Tools, `setup.sh`, `./social_downloader`)

### Quick Start

Clone the repository:
```bash
git clone https://github.com/aam-user/social_downloader.git
cd social_downloader
```

#### Windows
```cmd
setup.bat
```

#### Linux / macOS
```bash
chmod +x setup.sh
./setup.sh
```

## 🔧 Manual Compilation

### Linux / macOS
```bash
make clean
make
```

### Windows
```cmd
gcc -Wall -Wextra -std=c99 -O2 -o social_downloader.exe src\social_downloader.c
```

## 🚀 Usage

### Linux / macOS
```bash
./social_downloader
```

### Windows
```cmd
social_downloader.exe
```

## 📊 Usage Flow

```
┏━━━━━━━━━━━━━━━━━━━┓
┃    MAIN MENU      ┃
├───────────────────┤
┃ [1] VIDEO         ┃  ──→ [Format] ──→ [Quality]
┃ [2] AUDIO         ┃  ──→ [Format] ──→ [Quality]
┃ [3] EXIT          ┃
┗━━━━━━━━━━━━━━━━━━━┛
```

### Example: Download VIDEO in 1080p

1. Run: `./social_downloader`
2. Select `[1] VIDEO`
3. Paste URL (YouTube, Facebook, Instagram, or TikTok)
4. Select format: `[1] MP4`
5. Select quality: `[2] HIGH (1080p)`
6. The file is saved in `downloads/<platform>/`

### Example: Download AUDIO in MP3 320kbps

1. Run: `./social_downloader`
2. Select `[2] AUDIO`
3. Paste URL
4. Select format: `[1] MP3`
5. Select quality: `[1] BEST (320kbps)`
6. Download and conversion start automatically

## 📁 Project Structure

```
.
├── src/
│   └── social_downloader.c   # Source code
├── docs/                     # Additional documentation
│   ├── QUICK_START.md
│   ├── CONTRIBUTING.md
│   ├── CONTENTS.md
│   ├── 00_START_HERE.txt
│   └── FONT_FIX_NOTES.txt
├── Makefile                  # Linux/macOS build
├── setup.sh                  # Linux/macOS setup script
├── setup.bat                 # Windows setup script
├── config.conf               # Optional configuration
├── README.md                 # Main page
├── WINDOWS.md                # Windows guide
├── LINUX.md                  # Linux guide (Debian/Ubuntu/Fedora/Arch)
├── MACOS.md                  # macOS guide
└── downloads/                # Download folder (by platform)
    ├── youtube/
    ├── facebook/
    ├── instagram/
    └── tiktok/
```

## 🛠️ Customization

### Change download directory
Edit `src/social_downloader.c`:
```c
#define DOWNLOADS_DIR "my_folder"
```

### Add new formats
1. Add an enum entry in `src/social_downloader.c`:
```c
typedef enum {
    VIDEO_NEW_FORMAT = 5,
} VideoFormatChoice;
```

2. Update the extension helper function:
```c
const char* get_video_extension(VideoFormatChoice choice) {
    case VIDEO_NEW_FORMAT: return "mkv";
}
```

## 🐛 Troubleshooting

### "yt-dlp not found"
```bash
pip install -U yt-dlp
# or
python -m pip install -U yt-dlp
```

### "ffmpeg not found"
**Windows:**
```cmd
winget install Gyan.FFmpeg
REM or
choco install ffmpeg
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install ffmpeg
```

**Linux (Fedora):**
```bash
sudo dnf install ffmpeg
# or from official Fedora repos:
sudo dnf install ffmpeg-free
```

**macOS:**
```bash
brew install ffmpeg
```

### GCC compilation error
**Windows:**
```cmd
winget install BrechtSanders.WinLibs.POSIX.UCRT
REM or
choco install mingw
```

**Linux:**
```bash
sudo apt-get install build-essential
```

**macOS:**
```bash
xcode-select --install
```

### File permissions (Linux/macOS)
```bash
chmod +x social_downloader
chmod +x setup.sh
```

## ⚡ Download Speed

Depends on:
- Internet connection
- Selected quality/format
- Platform servers (YouTube, Facebook, Instagram, TikTok)
- CPU load (audio conversion)

**Average times:**
- 720p MP4: 2-5 minutes
- 1080p MP4: 5-10 minutes
- MP3 320kbps: 1-3 minutes

## ⚠️ Legal Notice & Disclaimer

- **Personal & educational use**: This software is intended strictly for personal and educational use.
- **Copyright**: Only download content you own, public-domain material, Creative Commons / openly licensed media, or content for which you have the rights holder's permission. Unauthorized redistribution or commercial use is prohibited.
- **Terms of Service (ToS)**: Users are responsible for complying with the Terms of Service of the supported platforms (YouTube, Facebook, Instagram, TikTok).
- **No DRM bypass**: This tool does not bypass DRM, paywalls, or private/protected content.
- **No warranty**: Provided "as is", without warranty of any kind. The author assumes no liability for misuse.

## 🔗 Useful Links

- **Repository**: https://github.com/aam-user/social_downloader
- **yt-dlp**: https://github.com/yt-dlp/yt-dlp
- **ffmpeg**: https://ffmpeg.org/
- **Python**: https://www.python.org/
- **GCC**: https://gcc.gnu.org/

## 📝 Changelog

### v2.1
- Renamed project to **Social Media Downloader** (`social_downloader`)
- Added **Facebook**, **Instagram**, and **TikTok** support alongside **YouTube**
- Added automatic platform detection from URL
- Added per-platform subfolders under `downloads/`
- Reorganized project layout (`src/` and `docs/`)

### v2.0
- Cross-platform support (Windows/Linux/macOS)
- Persistent nested menus
- Multiple video and audio formats
- Quality/resolution selection
- Automated dependency setup
- Improved UI

### v1.0
- Initial release
- VIDEO download (MP4)
- AUDIO download (M4A)
- AUDIO download (MP3)

## 📄 License

Provided "as is" for educational and personal purposes.

## 🤝 Support

If you run into issues:
1. Check prerequisites: `python --version`, `ffmpeg -version`
2. See the Troubleshooting section above
3. Check the yt-dlp repository: https://github.com/yt-dlp/yt-dlp/issues

---

Built with ❤️ in C | v2.1 🚀
