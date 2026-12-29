# 🚀 QUICK START - YouTube Downloader v2.0

## ⚡ Avvio rapido (2 minuti)

### 1️⃣ Setup Iniziale (Auto-installa dipendenze)

#### 🪟 Windows
```cmd
setup.bat
```

#### 🐧 Linux / 🍎 macOS
```bash
chmod +x setup.sh
./setup.sh
```

### 2️⃣ Esecuzione

#### 🪟 Windows
```cmd
social_downloader.exe
```

#### 🐧 Linux / 🍎 macOS
```bash
./social_downloader
```

---

## 📺 Esempi di Utilizzo v2.0

### 🎬 Esempio 1: VIDEO in 1080p MP4

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ 🎥 YOUTUBE DOWNLOADER v2.0     ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛

Scegli il tipo di download:
  [1] 🎬 Scarica VIDEO
  [2] 🎵 Scarica AUDIO
  [3] ❌ Esci

➜ Opzione: 1

📎 Incolla l'URL di YouTube: https://www.youtube.com/watch?v=...

┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ 🎬 Scegli formato VIDEO         ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛

  [1] 📦 MP4  (Compatibile)
  [2] 🎞️  WEBM (Alta Qualità)
  [3] 🎬 AVI  (Legacy)
  [4] 🍎 MOV  (macOS)
  [5] ⬅️  Indietro

➜ Opzione: 1

┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ ⚙️  Scegli QUALITÀ              ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛

  [1] 🎬 BEST    (4K/HDR - ~500MB-2GB)
  [2] 🎥 HIGH    (1080p - ~200-500MB)
  [3] 📺 MEDIUM  (720p - ~100-200MB)
  [4] 📱 LOW     (480p - ~50-100MB)
  [5] ⬅️  Indietro

➜ Opzione: 2

⏳ Download del video in corso...
📊 Qualità: best[height<=1080] | Formato: mp4

✅ Video scaricato con successo in 'downloads/'
```

### 🎵 Esempio 2: AUDIO in MP3 320kbps

```
Opzione: 2

📎 Incolla l'URL: https://www.youtube.com/watch?v=...

┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ 🎵 Scegli formato AUDIO         ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛

  [1] 🎵 MP3  (Standard)
  [2] 📦 M4A  (Apple)
  [3] 🔊 WAV  (Lossless)
  [4] 🎧 OPUS (Compresso)
  [5] 🎼 FLAC (Premium)
  [6] ⬅️  Indietro

➜ Opzione: 1

┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ ⚙️  Scegli QUALITÀ/RISOLUZIONE  ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛

  [1] 🎵 BEST    (320 kbps)
  [2] 🎧 HIGH    (256 kbps)
  [3] 🔊 MEDIUM  (192 kbps)
  [4] 📻 LOW     (128 kbps)
  [5] ⬅️  Indietro

➜ Opzione: 1

⏳ Download e conversione dell'audio in corso...
📊 Qualità: 320 kbps | Formato: mp3

✅ Audio scaricato con successo in 'downloads/'
```

### 🎼 Esempio 3: AUDIO in FLAC (Premium/Lossless)

```
Opzione: 2

📎 Incolla l'URL: https://www.youtube.com/watch?v=...

Opzione formato: 5 (FLAC)

Opzione qualità: 1 (BEST)

⏳ Download e conversione dell'audio in corso...

✅ Audio scaricato con successo in 'downloads/'
   🎵 Massima qualità audio senza perdita!
```

---

## 🎬 Formati Disponibili

### VIDEO
| Numero | Formato | Qualità | Uso |
|--------|---------|---------|-----|
| 1 | MP4 | Fino a 4K | ✅ Universale |
| 2 | WEBM | Fino a 4K | Web/Alta Qualità |
| 3 | AVI | Fino a 1080p | DVD/Legacy |
| 4 | MOV | Fino a 4K | 🍎 macOS |

### AUDIO
| Numero | Formato | Qualità | Uso |
|--------|---------|---------|-----|
| 1 | MP3 | 320kbps | ✅ Standard |
| 2 | M4A | 320kbps | 📱 Apple/iTunes |
| 3 | WAV | Lossless | 🔊 Editing |
| 4 | OPUS | 320kbps | 🎧 Compresso |
| 5 | FLAC | Lossless | 🎼 Audiofili |

### QUALITÀ VIDEO
```
[1] 🎬 BEST    → 4K/HDR (500MB-2GB)
[2] 🎥 HIGH    → 1080p  (200-500MB)
[3] 📺 MEDIUM  → 720p   (100-200MB)
[4] 📱 LOW     → 480p   (50-100MB)
```

### QUALITÀ AUDIO
```
[1] 🎵 BEST    → 320 kbps (qualità alta)
[2] 🎧 HIGH    → 256 kbps
[3] 🔊 MEDIUM  → 192 kbps (equilibrio)
[4] 📻 LOW     → 128 kbps (file piccolo)
```

---

## ✅ Verifica Installazione

Dopo `setup.bat` o `./setup.sh`, verifica:

```bash
# Verifica yt-dlp
yt-dlp --version
# Output: yt-dlp VERSION

# Verifica ffmpeg
ffmpeg -version
# Output: ffmpeg version XXX

# Verifica GCC
gcc --version
# Output: gcc (GCC) X.X.X
```

---

## 🛠️ Comandi Utili

### Compilazione manuale
```bash
# Linux/macOS
make

# Windows
gcc -Wall -Wextra -std=c99 -o social_downloader.exe src/social_downloader.c
```

### Pulizia file compilati
```bash
make clean
```

### Visualizza aiuto Make
```bash
make help
```

---

## 🎯 Nuove Funzionalità v2.0

✨ **Menu Annidati** - Naviga tra formati e qualità in comodità
✨ **Multi-Formato** - 4 formati video + 5 formati audio
✨ **Controllo Qualità** - Scegli la risoluzione/bitrate
✨ **Cross-Platform** - Windows, Linux, macOS
✨ **Setup Automatico** - Auto-installa dipendenze
✨ **UI Migliorata** - Box grafici, emoji, colori
✨ **Persistenza Menu** - Rimani nel menu dopo download

---

## ⚠️ Requisiti Minimi

| Software | Versione | Scopo |
|----------|----------|-------|
| Python | 3.6+ | Gestore pacchetti |
| yt-dlp | Latest | Download video |
| ffmpeg | 4.0+ | Conversione audio |
| GCC | 5.0+ | Compilatore C |

**✅ Setup automatico installa tutto!**

---

## 🐛 Risoluzione Problemi

### ❌ "Errore di compilazione"
```bash
# Linux/macOS
sudo apt-get install build-essential  # Ubuntu
xcode-select --install                 # macOS

# Windows
choco install mingw  # Installa MinGW
```

### ❌ "yt-dlp not found"
```bash
pip install -U yt-dlp
# oppure
python -m pip install -U yt-dlp
```

### ❌ "ffmpeg not found"
```bash
# Windows
choco install ffmpeg

# macOS
brew install ffmpeg

# Linux (Ubuntu)
sudo apt-get install ffmpeg
```

### ❌ Download molto lento
- Velocità internet lenta → Scegli qualità LOW
- Server YouTube congestionato → Riprova dopo
- File grande → Aspetta (1080p = 200-500MB)

### ❌ Video "non trovato"
- L'URL è privato
- Il video è stato cancellato
- È riservato ai paesi specifici
- Copia URL direttamente da YouTube

---

## 💡 Tips & Tricks

🎯 **Quale qualità scegliere?**
- **BEST**: Se hai spazio e vuoi massima qualità
- **HIGH**: Buon equilibrio qualità/spazio
- **MEDIUM**: Se spazio è limitato
- **LOW**: Per una clip rapida

🎯 **Quale formato scegliere?**
- **MP4**: Se non sai, scegli questo
- **WEBM**: Miglior rapporto qualità/spazio
- **MOV**: Se usi macOS
- **MP3**: Universale per audio

🎯 **FLAC vs MP3**
- FLAC = Senza perdita (grande, ~1GB)
- MP3 = Con perdita, basso spazio (~5-50MB)

---

## 📁 Dove Trovano i File

```
downloads/
├── Video Interessante.mp4
├── Canzone Preferita.mp3
├── Podcast.m4a
└── Musica HiFi.flac
```

Apri la cartella `downloads/` per trovare i file scaricati.

---

## ❓ FAQ Veloce

**P: Quanto tempo per scaricare?**
R: 2-10 minuti dipende da qualità e internet

**P: File avrà quanta memoria?**
R: ~50MB (LOW) → 2GB (4K BEST)

**P: Posso annullare il download?**
R: Premi Ctrl+C per fermare

**P: È legale?**
R: Legale solo per contenuti che puoi scaricare

**P: Posso rimanere nel menu?**
R: Sì! Scarica multipli video/audio di seguito

---

## 🎉 Ready to Go!

```bash
# Windows
social_downloader.exe

# Linux/macOS
./social_downloader
```

**Goditi il download! 🎬🎵**

---

📖 Per dettagli tecnici: `README.md`
🔧 Per personalizzazioni: Vedi `src/social_downloader.c`

