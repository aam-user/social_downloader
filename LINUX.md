# Guida per Linux (Debian / Ubuntu / Fedora / Arch)

Guida passo-passo per installare, compilare ed eseguire **Social Media Downloader** su Linux.

## Cosa devi scaricare

1. **Python 3** e **pip**
2. **yt-dlp** (installato automaticamente da `setup.sh` tramite `pip3`)
3. **ffmpeg** (per unire video/audio e convertire i formati)
4. **GCC** e **make** (per compilare `src/social_downloader.c`)

---

## Installazione automatica (consigliata)

Apri il terminale nella cartella del progetto ed esegui:

```bash
chmod +x setup.sh
./setup.sh
```

Lo script rileva il gestore pacchetti (`apt-get`, `dnf` o `pacman`), installa le dipendenze, aggiorna `yt-dlp` e compila `./social_downloader`.

---

## Installazione manuale per distribuzione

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
# Se hai RPM Fusion abilitato:
sudo dnf install -y ffmpeg
# Oppure, dai repository ufficiali Fedora:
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

## Avvio

```bash
./social_downloader
```

I file scaricati vengono salvati in:
- `downloads/youtube/`
- `downloads/facebook/`
- `downloads/instagram/`
- `downloads/tiktok/`

---

## Risoluzione problemi comuni

- **`pip3: error: externally-managed-environment`** (su Debian/Ubuntu/Fedora recenti): installa `yt-dlp` con `pipx install yt-dlp` oppure `pip3 install --user --break-system-packages -U yt-dlp` (o tramite pacchetto di sistema `sudo apt install yt-dlp` / `sudo dnf install yt-dlp`).
- **Errore di download**: aggiorna `yt-dlp` all'ultima versione prima di riprovare.
