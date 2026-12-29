# Guida per macOS

Guida passo-passo per installare, compilare ed eseguire **Social Media Downloader** su macOS (Apple Silicon e Intel).

## Cosa devi scaricare

1. **Homebrew** (consigliato per installare le dipendenze)
2. **Xcode Command Line Tools** (include `gcc`/`clang` e `make`)
3. **Python 3**, **yt-dlp** e **ffmpeg**

---

## Installazione automatica (consigliata)

Se hai già [Homebrew](https://brew.sh/) installato, apri il Terminale nella cartella del progetto ed esegui:

```bash
chmod +x setup.sh
./setup.sh
```

---

## Installazione manuale

1. Installa gli strumenti di compilazione Apple:
   ```bash
   xcode-select --install
   ```
2. Installa Python e ffmpeg con Homebrew:
   ```bash
   brew install python3 ffmpeg
   ```
3. Installa `yt-dlp` e compila il programma:
   ```bash
   pip3 install -U yt-dlp
   make
   ```

---

## Avvio

```bash
./social_downloader
```

I file scaricati vengono salvati in:
- `downloads/youtube/`
- `downloads/facebook/`
- `downloads/instagram/`
- `downloads/tiktok/`
