# Linux Guide (Debian / Ubuntu / Fedora / Arch)

Step-by-step guide to install, compile, and run **Social Media Downloader** on Linux.

## What You Need to Download

1. **Python 3** and **pip**
2. **yt-dlp** (automatically installed by `setup.sh` via `pip3`)
3. **ffmpeg** (used to merge video/audio streams and convert formats)
4. **GCC** and **make** (used to compile `src/social_downloader.c`)

---

## Automated Installation (Recommended)

Clone the repository, enter the folder, and run the setup script:

```bash
git clone https://github.com/aam-user/social_downloader.git
cd social_downloader
chmod +x setup.sh
./setup.sh
```

The script detects your package manager (`apt-get`, `dnf`, or `pacman`), installs dependencies, updates `yt-dlp`, and compiles `./social_downloader`.

---

## Manual Installation by Distribution

### Debian / Ubuntu / Linux Mint (`apt`)
```bash
sudo apt-get update
sudo apt-get install -y python3 python3-pip ffmpeg build-essential
pip3 install -U yt-dlp
make
```

### Fedora (`dnf`)
```bash
sudo dnf install -y python3 python3-pip gcc make
# If RPM Fusion is enabled:
sudo dnf install -y ffmpeg
# Or from official Fedora repositories:
sudo dnf install -y ffmpeg-free

pip3 install -U yt-dlp
make
```

### Arch Linux (`pacman`)
```bash
sudo pacman -S --needed python python-pip ffmpeg base-devel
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

---

## Common Troubleshooting

- **`pip3: error: externally-managed-environment`** (on newer Debian/Ubuntu/Fedora): install `yt-dlp` using `pipx install yt-dlp`, `pip3 install --user --break-system-packages -U yt-dlp`, or your distro package (`sudo apt install yt-dlp` / `sudo dnf install yt-dlp`).
- **Download error**: update `yt-dlp` to the latest version before retrying.
