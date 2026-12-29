# Guida per Windows

Guida passo-passo per installare, compilare ed eseguire **Social Media Downloader** su Windows (10 / 11).

## Cosa devi scaricare

1. **Python 3** (include `pip`)
2. **yt-dlp** (installato automaticamente da `setup.bat` tramite `pip`)
3. **ffmpeg** (per unire video/audio e convertire i formati)
4. **GCC (MinGW-w64)** (per compilare `src\social_downloader.c`)

---

## Installazione rapida (consigliata)

Apri **Prompt dei comandi** o **PowerShell** e installa i prerequisiti con `winget`:

```cmd
winget install Python.Python.3.12
winget install Gyan.FFmpeg
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

*(In alternativa, se usi Chocolatey: `choco install python ffmpeg mingw -y`)*

Chiudi e riapri il terminale per aggiornare il `PATH`, poi entra nella cartella del progetto ed esegui:

```cmd
setup.bat
```

Lo script installa/aggiorna `yt-dlp`, verifica `ffmpeg` e `gcc`, e compila `social_downloader.exe`.

---

## Compilazione manuale

Se hai già `gcc`, `python` e `ffmpeg` installati:

```cmd
pip install -U yt-dlp
gcc -Wall -Wextra -std=c99 -O2 -o social_downloader.exe src\social_downloader.c
```

---

## Avvio

```cmd
social_downloader.exe
```

I file scaricati vengono salvati in:
- `downloads\youtube\`
- `downloads\facebook\`
- `downloads\instagram\`
- `downloads\tiktok\`

---

## Risoluzione problemi comuni

- **`python` o `gcc` o `ffmpeg` non riconosciuto**: riavvia il terminale dopo l'installazione o verifica che siano presenti nelle variabili d'ambiente (`PATH`).
- **Errore di download su Instagram/Facebook**: assicurati che il contenuto sia pubblico e aggiorna `yt-dlp` con `pip install -U yt-dlp`.
