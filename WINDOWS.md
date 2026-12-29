# Windows Guide

Step-by-step guide to install, compile, and run **Social Media Downloader** on Windows (10 / 11).

## What You Need to Download

1. **Python 3** (includes `pip`)
2. **yt-dlp** (automatically installed by `setup.bat` via `pip`)
3. **ffmpeg** (used to merge video/audio streams and convert formats)
4. **GCC (MinGW-w64)** (used to compile `src\social_downloader.c`)

---

## Quick Installation (Recommended)

Clone the repository:

```cmd
git clone https://github.com/aam-user/social_downloader.git
cd social_downloader
```

Open **Command Prompt** or **PowerShell** and install the prerequisites using `winget`:

```cmd
winget install Python.Python.3.12
winget install Gyan.FFmpeg
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

*(Alternatively, with Chocolatey: `choco install python ffmpeg mingw -y`)*

Close and reopen your terminal so `PATH` updates take effect, then navigate to the project folder and run:

```cmd
setup.bat
```

The script installs/updates `yt-dlp`, verifies `ffmpeg` and `gcc`, and compiles `social_downloader.exe`.

---

## Manual Compilation

If you already have `gcc`, `python`, and `ffmpeg` installed:

```cmd
pip install -U yt-dlp
gcc -Wall -Wextra -std=c99 -O2 -o social_downloader.exe src\social_downloader.c
```

---

## Running

```cmd
social_downloader.exe
```

Downloaded files are saved under:
- `downloads\youtube\`
- `downloads\facebook\`
- `downloads\instagram\`
- `downloads\tiktok\`

---

## Common Troubleshooting

- **`python`, `gcc`, or `ffmpeg` not recognized**: restart your terminal after installation or verify they are in your system `PATH`.
- **Download errors on Instagram/Facebook**: make sure the content is public and update `yt-dlp` with `pip install -U yt-dlp`.
