# YouTube Downloader v2.0 - Cross-Platform Edition

🎥 Una moderna app CLI in C per scaricare video e audio da YouTube con supporto multipiattaforma.

## ✨ Novità nella v2.0

- ✅ **Cross-platform**: Windows, Linux, macOS
- ✅ **Installazione automatica**: Download automatico di yt-dlp e ffmpeg
- ✅ **Menu annidati** con navigazione persistente
- ✅ **Molteplici formati**:
  - 🎬 Video: MP4, WEBM, AVI, MOV
  - 🎵 Audio: MP3, M4A, WAV, OPUS, FLAC
- ✅ **Controllo qualità/risoluzione**: BEST, HIGH, MEDIUM, LOW
- ✅ **UI migliorata**: Box grafici, emoji, colori

## 🎯 Funzionalità

### Video
- MP4 (Compatibile)
- WEBM (Alta Qualità)
- AVI (Legacy)
- MOV (macOS)
- Risoluzione: 4K/1080p/720p/480p

### Audio
- MP3 (Standard)
- M4A (Apple)
- WAV (Lossless)
- OPUS (Compresso)
- FLAC (Premium)
- Bitrate: 320kbps / 256kbps / 192kbps / 128kbps

## 📋 Prerequisiti

### Windows
```cmd
setup.bat
```
Auto-installa: Python3, yt-dlp, ffmpeg, GCC

### Linux / macOS
```bash
chmod +x setup.sh
./setup.sh
```
Auto-installa: Python3, yt-dlp, ffmpeg, GCC

## 🔧 Compilazione Manuale

### Linux/macOS
```bash
make clean
make
```

### Windows
```cmd
gcc -Wall -Wextra -std=c99 -o youtube_downloader.exe youtube_downloader.c
```

## 🚀 Utilizzo

### Linux/macOS
```bash
./youtube_downloader
```

### Windows
```cmd
youtube_downloader.exe
```

## 📊 Flusso di Utilizzo

```
┏━━━━━━━━━━━━━━━━━━━┓
┃ MENU PRINCIPALE  ┃
├────────────────────┤
┃ [1] VIDEO          ┃  ──→ [Formato] ──→ [Qualità]
┃ [2] AUDIO          ┃  ──→ [Formato] ──→ [Qualità]
┃ [3] ESCI           ┃
┗━━━━━━━━━━━━━━━━━━━┛
```

### Esempio: Scaricare VIDEO in 1080p

1. Avvia: `./youtube_downloader`
2. Scegli `[1] VIDEO`
3. Incolla URL
4. Scegli formato: `[1] MP4`
5. Scegli qualità: `[2] HIGH (1080p)`
6. Download inizia automaticamente

### Esempio: Scaricare AUDIO in MP3 320kbps

1. Avvia: `./youtube_downloader`
2. Scegli `[2] AUDIO`
3. Incolla URL
4. Scegli formato: `[1] MP3`
5. Scegli qualità: `[1] BEST (320kbps)`
6. Download e conversione in corso

## 📁 Struttura Progetto

```
.
├── youtube_downloader.c    # Codice sorgente
├── Makefile               # Linux/macOS build
├── Makefile.win          # Riferimento Windows
├── setup.sh              # Setup Linux/macOS
├── setup.bat             # Setup Windows
├── README.md             # Questo file
├── QUICK_START.md        # Guida rapida
└── downloads/            # Cartella download
```

## 🛠️ Personalizzazioni

### Cambiare cartella download
Modifica in `youtube_downloader.c`:
```c
#define DOWNLOADS_DIR "mia_cartella"
```

### Aggiungere nuovi formati
1. Aggiungi enum in `youtube_downloader.c`:
```c
typedef enum {
    VIDEO_NEW_FORMAT = 5,
} VideoFormatChoice;
```

2. Aggiorna funzioni:
```c
const char* get_video_extension(VideoFormatChoice choice) {
    case VIDEO_NEW_FORMAT: return "mkv";
}
```

## 🐛 Troubleshooting

### "yt-dlp not found"
```bash
pip install -U yt-dlp
# oppure
python -m pip install -U yt-dlp
```

### "ffmpeg not found"
**Windows:**
```cmd
choco install ffmpeg
REM oppure
winget install ffmpeg
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install ffmpeg
```

**macOS:**
```bash
brew install ffmpeg
```

### Errore di compilazione GCC
**Windows:**
```cmd
choco install mingw
REM oppure
winget install mingw
```

**Linux:**
```bash
sudo apt-get install build-essential
```

**macOS:**
```bash
xcode-select --install
```

### Permessi file (Linux/macOS)
```bash
chmod +x youtube_downloader
chmod +x setup.sh
```

## ⚡ Velocità Download

Dipende da:
- Connessione internet
- Qualità/formato scelto
- Server YouTube
- Carico CPU (conversione audio)

**Tempi medi:**
- 720p MP4: 2-5 minuti
- 1080p MP4: 5-10 minuti
- MP3 320kbps: 1-3 minuti

## ⚠️ Note Legali

- Usa solo per contenuti che hai diritto di scaricare
- Rispetta i diritti d'autore
- La qualità dipende dalle opzioni disponibili su YouTube
- Questo software è fornito "così com'è"

## 🔗 Link Utili

- **yt-dlp**: https://github.com/yt-dlp/yt-dlp
- **ffmpeg**: https://ffmpeg.org/
- **Python**: https://www.python.org/
- **GCC**: https://gcc.gnu.org/

## 📝 Changelog

### v2.0
- Cross-platform support (Windows/Linux/macOS)
- Menu annidati con persistenza
- Molteplici formati video e audio
- Controllo qualità/risoluzione
- Setup automatico dipendenze
- UI migliorata con grafici

### v1.0
- Base iniziale
- Download VIDEO (MP4)
- Download AUDIO (M4A)
- Download AUDIO in MP3

## 📄 Licenza

Fornito "così com'è" per scopi educativi e personali.

## 🤝 Supporto

Per problemi:
1. Controlla prerequisiti: `python --version`, `ffmpeg -version`
2. Vedi sezione Troubleshooting
3. Visita repository yt-dlp: https://github.com/yt-dlp/yt-dlp/issues

---

Creato con ❤️ in C | v2.0 🚀

