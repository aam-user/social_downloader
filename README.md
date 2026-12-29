# Social Media Downloader v2.1 - Cross-Platform Edition

🎥 Una moderna app CLI in C per scaricare video e audio da **YouTube**, **Facebook**, **Instagram** e **TikTok** con supporto multipiattaforma.

## ✨ Novità nella v2.1

- ✅ **Multipiattaforma social**: Supporto per **YouTube**, **Facebook**, **Instagram** e **TikTok**
- ✅ **Rilevamento automatico dall'URL**: Riconosce il social dal link incollato
- ✅ **Organizzazione automatica**: Salva i file in `downloads/youtube/`, `downloads/facebook/`, `downloads/instagram/`, `downloads/tiktok/`
- ✅ **Cross-platform**: Windows, Linux, macOS
- ✅ **Installazione automatica**: Download automatico di yt-dlp e ffmpeg
- ✅ **Molteplici formati**:
  - 🎬 Video: MP4, WEBM, AVI, MOV
  - 🎵 Audio: MP3, M4A, WAV, OPUS, FLAC
- ✅ **Controllo qualità/risoluzione**: BEST, HIGH, MEDIUM, LOW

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

## 📋 Guide per Sistema Operativo

Scegli la guida per il tuo sistema operativo (cosa scaricare, come installare e come avviare):

- 🪟 **[Windows](WINDOWS.md)** — Guida completa (`winget` / `choco`, `setup.bat`, `social_downloader.exe`)
- 🐧 **[Linux (Debian / Ubuntu / Fedora / Arch)](LINUX.md)** — Guida completa (`apt` / `dnf` / `pacman`, `setup.sh`, `./social_downloader`)
- 🍎 **[macOS](MACOS.md)** — Guida completa (Homebrew, Xcode Tools, `setup.sh`, `./social_downloader`)

### Avvio rapido

#### Windows
```cmd
setup.bat
```

#### Linux / macOS
```bash
chmod +x setup.sh
./setup.sh
```

## 🔧 Compilazione Manuale

### Linux/macOS
```bash
make clean
make
```

### Windows
```cmd
gcc -Wall -Wextra -std=c99 -O2 -o social_downloader.exe src\social_downloader.c
```

## 🚀 Utilizzo

### Linux/macOS
```bash
./social_downloader
```

### Windows
```cmd
social_downloader.exe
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

1. Avvia: `./social_downloader`
2. Scegli `[1] VIDEO`
3. Incolla URL (YouTube, Facebook, Instagram o TikTok)
4. Scegli formato: `[1] MP4`
5. Scegli qualità: `[2] HIGH (1080p)`
6. Il file viene salvato in `downloads/<piattaforma>/`

### Esempio: Scaricare AUDIO in MP3 320kbps

1. Avvia: `./social_downloader`
2. Scegli `[2] AUDIO`
3. Incolla URL
4. Scegli formato: `[1] MP3`
5. Scegli qualità: `[1] BEST (320kbps)`
6. Download e conversione in corso

## 📁 Struttura Progetto

```
.
├── src/
│   └── social_downloader.c   # Codice sorgente
├── docs/                     # Documentazione aggiuntiva
│   ├── QUICK_START.md
│   ├── CONTRIBUTING.md
│   ├── CONTENTS.md
│   ├── 00_START_HERE.txt
│   └── FONT_FIX_NOTES.txt
├── Makefile                  # Linux/macOS build
├── setup.sh                  # Setup Linux/macOS
├── setup.bat                 # Setup Windows
├── config.conf               # Configurazione opzionale
├── README.md                 # Pagina principale
├── WINDOWS.md                # Guida Windows
├── LINUX.md                  # Guida Linux (Debian/Ubuntu/Fedora/Arch)
├── MACOS.md                  # Guida macOS
└── downloads/                # Cartella download (per piattaforma)
    ├── youtube/
    ├── facebook/
    ├── instagram/
    └── tiktok/
```

## 🛠️ Personalizzazioni

### Cambiare cartella download
Modifica in `src/social_downloader.c`:
```c
#define DOWNLOADS_DIR "mia_cartella"
```

### Aggiungere nuovi formati
1. Aggiungi enum in `src/social_downloader.c`:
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
chmod +x social_downloader
chmod +x setup.sh
```

## ⚡ Velocità Download

Dipende da:
- Connessione internet
- Qualità/formato scelto
- Server della piattaforma (YouTube, Facebook, Instagram, TikTok)
- Carico CPU (conversione audio)

**Tempi medi:**
- 720p MP4: 2-5 minuti
- 1080p MP4: 5-10 minuti
- MP3 320kbps: 1-3 minuti

## ⚠️ Note Legali e Disclaimer

- **Uso personale ed educativo**: questo software è destinato esclusivamente ad uso personale ed educativo.
- **Diritti d'autore**: scarica solo contenuti di tua proprietà, di pubblico dominio, con licenza Creative Commons o per i quali hai l'autorizzazione del titolare dei diritti. È vietata la redistribuzione o l'uso commerciale non autorizzato.
- **Termini di Servizio (ToS)**: l'utente è responsabile del rispetto dei Termini di Servizio delle piattaforme supportate (YouTube, Facebook, Instagram, TikTok).
- **Nessun aggiramento DRM**: questo strumento non aggira sistemi DRM, paywall o contenuti privati/protetti.
- **Nessuna garanzia**: questo software è fornito "così com'è" ("as is"), senza garanzie di alcun tipo. L'autore non si assume responsabilità per usi impropri.

## 🔗 Link Utili

- **yt-dlp**: https://github.com/yt-dlp/yt-dlp
- **ffmpeg**: https://ffmpeg.org/
- **Python**: https://www.python.org/
- **GCC**: https://gcc.gnu.org/

## 📝 Changelog

### v2.1
- Rinomina progetto in **Social Media Downloader** (`social_downloader`)
- Integrazione **Facebook**, **Instagram** e **TikTok** oltre a **YouTube**
- Rilevamento automatico della piattaforma dall'URL
- Sottocartelle dedicate in `downloads/` per ciascun social
- Riorganizzazione progetto (`src/` e `docs/`)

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

Creato con ❤️ in C | v2.1 🚀

