# 📦 YouTube Downloader - Contenuti del Progetto

## 📂 File Inclusi

### 🔧 File Sorgente
- **src/social_downloader.c** (6.2 KB)
  - Codice sorgente C
  - Interfaccia CLI intuitiva
  - Cross-platform (Windows/Linux/macOS)

- **social_downloader.exe** (150 KB)
  - Eseguibile compilato per Windows
  - Pronto all'uso

### 📋 Documentazione
- **README.md** (3.7 KB)
  - Guida completa con tutte le funzionalità
  - Istruzioni di installazione
  - Troubleshooting dettagliato

- **QUICK_START.md** (2.7 KB)
  - Guida rapida per iniziare in 5 minuti
  - Esempi pratici
  - Risoluzione problemi comuni

### ⚙️ Setup e Compilazione
- **setup.bat** (1.6 KB)
  - Script automatico di setup per Windows
  - Installa yt-dlp e ffmpeg
  - Verifica i prerequisiti

- **setup.sh** (2.2 KB)
  - Script automatico di setup per Linux/macOS
  - Funziona con apt, dnf, pacman, brew
  - Installa tutte le dipendenze

- **Makefile** (303 bytes)
  - Build system per Linux/macOS
  - Comandi: make, make clean

### 🎛️ Configurazione
- **config.conf** (495 bytes)
  - File di configurazione opzionale
  - Parametri personalizzabili
  - (Può essere implementato per versioni future)

## 🎯 Funzionalità Principali

### ✨ 3 Modalità di Download

1. **VIDEO (MP4)**
   - Scarica il video in formato MP4
   - Migliore qualità disponibile

2. **AUDIO (M4A)**
   - Estrae solo l'audio
   - Formato M4A (AAC codec)

3. **MP3**
   - Estrae audio e converte in MP3
   - Qualità 192K (configurabile)

### 🖥️ Interfaccia CLI
- Menu interattivo e intuitivo
- Supporto Unicode con emoji
- Feedback in tempo reale
- Gestione errori completa

### 📁 Organizzazione File
- Cartella automatica `downloads/`
- Nome file preservato da YouTube
- Facile accesso ai file scaricati

## 🚀 Come Iniziare

### Opzione 1: Uso Diretto (Windows)
```cmd
setup.bat
social_downloader.exe
```

### Opzione 2: Compilazione Manuale
```bash
# Windows
gcc -Wall -Wextra -std=c99 -o social_downloader.exe src/social_downloader.c
social_downloader.exe

# Linux/macOS
gcc -Wall -Wextra -std=c99 -o social_downloader src/social_downloader.c
./social_downloader
```

### Opzione 3: Con Make (Linux/macOS)
```bash
chmod +x setup.sh
./setup.sh
make
./social_downloader
```

## 📋 Requisiti di Sistema

### Software Necessario
- **GCC** - Per compilare il programma C
- **Python 3** - Per eseguire yt-dlp
- **yt-dlp** - Downloader di YouTube
- **ffmpeg** - Per conversioni MP3 (solo per opzione 3)

### Sistemi Operativi Supportati
- ✅ Windows 7+
- ✅ macOS 10.12+
- ✅ Linux (tutte le distribuzioni principali)

## 🎮 Utilizzo Tipico

```
╔════════════════════════════════════════╗
║   YOUTUBE DOWNLOADER - Menu Principale  ║
╚════════════════════════════════════════╝

Scegli il tipo di download:

  [1] Scarica VIDEO (mp4)
  [2] Scarica AUDIO (m4a)
  [3] Scarica AUDIO in MP3
  [4] Esci

Opzione: 3
Inserisci l'URL di YouTube: https://www.youtube.com/watch?v=...

⏳ Download e conversione in MP3 in corso...
✅ MP3 scaricato con successo in 'downloads/'

Premere INVIO per continuare...
```

## 🔐 Note Legali

⚠️ **Questo strumento è fornito per scopi educativi.**

- Rispetta i diritti d'autore di YouTube
- Scarica solo contenuti di cui hai il diritto
- Verifica i Termini di Servizio di YouTube

## 🎓 Caratteristiche Tecniche

- Linguaggio: **C99**
- Standard: **POSIX + Windows API**
- Compilatore: **GCC/Clang**
- Paradigma: **Procedurale**
- Linee di codice: ~200

### Architettura
```
Main Menu
    ├── Download Video (MP4)
    ├── Download Audio (M4A)
    ├── Download + Convert (MP3)
    └── Exit

Backend: yt-dlp
Convert: ffmpeg (MP3 only)
Storage: downloads/
```

## 🛠️ Personalizzazioni Facili

Nel file `src/social_downloader.c`:

```c
// Cambia cartella di download
#define DOWNLOADS_DIR "miei_video"

// Modifica qualità MP3 (in download_mp3)
// Cambia "192K" in "320K" per qualità maggiore

// Aggiungi nuovi formati estendendo l'enum DownloadType
```

## 📚 File di Aiuto

- Leggi **QUICK_START.md** per iniziare subito
- Leggi **README.md** per documentazione completa
- Esegui **setup.bat** o **setup.sh** per installazione automatica

## 💬 Supporto

Per problemi con:
- **Questo progetto**: Modifica il codice C
- **yt-dlp**: https://github.com/yt-dlp/yt-dlp
- **ffmpeg**: https://ffmpeg.org/
- **GCC**: https://gcc.gnu.org/

## 📝 Versione

- **YouTube Downloader v1.0**
- Data creazione: Giugno 2026
- Stato: Stabile

---

**Buon download! 🎬🎵**
