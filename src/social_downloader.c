#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifdef _WIN32
    #include <direct.h>
    #include <windows.h>
    #define MKDIR(path) _mkdir(path)
    #define SLEEP(x) Sleep(x * 1000)
    #define PATHSEP "\\"
#else
    #define MKDIR(path) mkdir(path, 0755)
    #define SLEEP(x) sleep(x)
    #define PATHSEP "/"
#endif

#define MAX_URL_LEN 512
#define MAX_PATH_LEN 256
#define DOWNLOADS_DIR "downloads"
#define BUFFER_SIZE 2048

typedef enum {
    PLATFORM_YOUTUBE = 0,
    PLATFORM_FACEBOOK = 1,
    PLATFORM_INSTAGRAM = 2,
    PLATFORM_TIKTOK = 3,
    PLATFORM_OTHER = 4
} Platform;

typedef enum {
    VIDEO = 1,
    AUDIO = 2,
    EXIT_APP = 3
} MainMenuChoice;

typedef enum {
    VIDEO_MP4 = 1,
    VIDEO_WEBM = 2,
    VIDEO_AVI = 3,
    VIDEO_MOV = 4,
    VIDEO_BACK = 5
} VideoFormatChoice;

typedef enum {
    AUDIO_MP3 = 1,
    AUDIO_M4A = 2,
    AUDIO_WAV = 3,
    AUDIO_OPUS = 4,
    AUDIO_FLAC = 5,
    AUDIO_BACK = 6
} AudioFormatChoice;

typedef enum {
    QUALITY_BEST = 1,
    QUALITY_HIGH = 2,
    QUALITY_MEDIUM = 3,
    QUALITY_LOW = 4,
    QUALITY_BACK = 5
} QualityChoice;

void create_downloads_directory() {
    MKDIR(DOWNLOADS_DIR);
}

int contains_ci(const char *haystack, const char *needle) {
    if (!haystack || !needle || !*needle) {
        return 0;
    }
    size_t needle_len = strlen(needle);
    for (const char *p = haystack; *p != '\0'; p++) {
        size_t i = 0;
        while (i < needle_len && p[i] != '\0' &&
               tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i])) {
            i++;
        }
        if (i == needle_len) {
            return 1;
        }
    }
    return 0;
}

Platform detect_platform(const char *url) {
    if (contains_ci(url, "youtube.com") || contains_ci(url, "youtu.be") ||
        contains_ci(url, "youtube-nocookie.com")) {
        return PLATFORM_YOUTUBE;
    }
    if (contains_ci(url, "facebook.com") || contains_ci(url, "fb.watch") ||
        contains_ci(url, "fb.com")) {
        return PLATFORM_FACEBOOK;
    }
    if (contains_ci(url, "instagram.com") || contains_ci(url, "instagr.am")) {
        return PLATFORM_INSTAGRAM;
    }
    if (contains_ci(url, "tiktok.com")) {
        return PLATFORM_TIKTOK;
    }
    return PLATFORM_OTHER;
}

const char* get_platform_name(Platform platform) {
    switch (platform) {
        case PLATFORM_YOUTUBE:   return "YouTube";
        case PLATFORM_FACEBOOK:  return "Facebook";
        case PLATFORM_INSTAGRAM: return "Instagram";
        case PLATFORM_TIKTOK:    return "TikTok";
        default:                 return "Altro / Generico";
    }
}

const char* get_platform_folder(Platform platform) {
    switch (platform) {
        case PLATFORM_YOUTUBE:   return "youtube";
        case PLATFORM_FACEBOOK:  return "facebook";
        case PLATFORM_INSTAGRAM: return "instagram";
        case PLATFORM_TIKTOK:    return "tiktok";
        default:                 return "other";
    }
}

void build_platform_dir(Platform platform, char *out_dir, size_t out_size) {
    snprintf(out_dir, out_size, "%s%s%s", DOWNLOADS_DIR, PATHSEP, get_platform_folder(platform));
}

void create_platform_directory(Platform platform) {
    char target_dir[MAX_PATH_LEN];
    create_downloads_directory();
    build_platform_dir(platform, target_dir, sizeof(target_dir));
    MKDIR(target_dir);
}

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void display_main_menu() {
    printf("\n");
    printf("  +==============================================+\n");
    printf("  |  SOCIAL MEDIA DOWNLOADER v2.1                |\n");
    printf("  |  YouTube | Facebook | Instagram | TikTok     |\n");
    printf("  +==============================================+\n\n");
    printf("  Scegli il tipo di download:\n\n");
    printf("    [1] VIDEO (mp4/webm/avi/mov)\n");
    printf("    [2] AUDIO (mp3/m4a/wav/opus/flac)\n");
    printf("    [3] Esci\n\n");
    printf("  > Opzione: ");
}

void display_video_menu() {
    printf("\n");
    printf("  +==========================================+\n");
    printf("  |  Scegli formato VIDEO                  |\n");
    printf("  +==========================================+\n\n");
    printf("    [1] MP4  (Compatibile universale)\n");
    printf("    [2] WEBM (Alta qualita')\n");
    printf("    [3] AVI  (Legacy/DVD)\n");
    printf("    [4] MOV  (macOS)\n");
    printf("    [5] Indietro\n\n");
    printf("  > Opzione: ");
}

void display_audio_menu() {
    printf("\n");
    printf("  +==========================================+\n");
    printf("  |  Scegli formato AUDIO                  |\n");
    printf("  +==========================================+\n\n");
    printf("    [1] MP3  (Standard - universale)\n");
    printf("    [2] M4A  (Apple/iTunes)\n");
    printf("    [3] WAV  (Lossless - editing)\n");
    printf("    [4] OPUS (Compresso moderno)\n");
    printf("    [5] FLAC (Premium - senza perdita)\n");
    printf("    [6] Indietro\n\n");
    printf("  > Opzione: ");
}

void display_quality_menu(int is_video) {
    printf("\n");
    printf("  +==========================================+\n");
    printf("  |  Scegli QUALITA'/RISOLUZIONE           |\n");
    printf("  +==========================================+\n\n");
    if (is_video) {
        printf("    [1] BEST    (4K/HDR - 500MB-2GB)\n");
        printf("    [2] HIGH    (1080p - 200-500MB)\n");
        printf("    [3] MEDIUM  (720p - 100-200MB)\n");
        printf("    [4] LOW     (480p - 50-100MB)\n");
    } else {
        printf("    [1] BEST    (320 kbps)\n");
        printf("    [2] HIGH    (256 kbps)\n");
        printf("    [3] MEDIUM  (192 kbps)\n");
        printf("    [4] LOW     (128 kbps)\n");
    }
    printf("    [5] Indietro\n\n");
    printf("  > Opzione: ");
}

int get_user_choice() {
    int choice;
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        return -1;
    }
    while (getchar() != '\n');
    return choice;
}


void get_url(char *url, size_t max_len) {
    printf("\n  > Incolla l'URL (YouTube / Facebook / Instagram / TikTok): ");
    if (fgets(url, max_len, stdin) != NULL) {
        size_t len = strlen(url);
        if (len > 0 && url[len-1] == '\n') {
            url[len-1] = '\0';
        }
    }
}

const char* get_video_extension(VideoFormatChoice choice) {
    switch(choice) {
        case VIDEO_MP4: return "mp4";
        case VIDEO_WEBM: return "webm";
        case VIDEO_AVI: return "avi";
        case VIDEO_MOV: return "mov";
        default: return "mp4";
    }
}

const char* get_audio_extension(AudioFormatChoice choice) {
    switch(choice) {
        case AUDIO_MP3: return "mp3";
        case AUDIO_M4A: return "m4a";
        case AUDIO_WAV: return "wav";
        case AUDIO_OPUS: return "opus";
        case AUDIO_FLAC: return "flac";
        default: return "mp3";
    }
}

const char* get_quality_str(QualityChoice choice, int is_video) {
    if (is_video) {
        switch(choice) {
            case QUALITY_BEST: return "bv*+ba/b";
            case QUALITY_HIGH: return "bv*[height<=1080]+ba/b[height<=1080]/b";
            case QUALITY_MEDIUM: return "bv*[height<=720]+ba/b[height<=720]/b";
            case QUALITY_LOW: return "bv*[height<=480]+ba/b[height<=480]/b";
            default: return "bv*+ba/b";
        }
    } else {
        switch(choice) {
            case QUALITY_BEST: return "320";
            case QUALITY_HIGH: return "256";
            case QUALITY_MEDIUM: return "192";
            case QUALITY_LOW: return "128";
            default: return "192";
        }
    }
}

void download_video(const char *url, Platform platform, VideoFormatChoice format, QualityChoice quality) {
    char command[BUFFER_SIZE];
    char target_dir[MAX_PATH_LEN];
    const char *ext = get_video_extension(format);
    const char *quality_str = get_quality_str(quality, 1);
    const char *post_flag = (format == VIDEO_MP4) ? "--merge-output-format" : "--recode-video";

    create_platform_directory(platform);
    build_platform_dir(platform, target_dir, sizeof(target_dir));

    printf("\n  > Download del video da %s in corso...\n", get_platform_name(platform));
    printf("  Cartella: %s | Formato: %s\n\n", target_dir, ext);

    snprintf(command, sizeof(command),
        "yt-dlp -f \"%s\" %s %s -o \"%s%s%%(title).80s [%%(id)s].%%(ext)s\" \"%s\"",
        quality_str, post_flag, ext, target_dir, PATHSEP, url);

    int result = system(command);

    if (result == 0) {
        printf("\n  [OK] Video scaricato con successo in '%s%s'\n", target_dir, PATHSEP);
    } else {
        printf("\n  [ERRORE] Errore durante il download. Verifica l'URL o che il contenuto sia pubblico.\n");
    }
}

void download_audio(const char *url, Platform platform, AudioFormatChoice format, QualityChoice quality) {
    char command[BUFFER_SIZE];
    char target_dir[MAX_PATH_LEN];
    const char *ext = get_audio_extension(format);
    const char *quality_str = get_quality_str(quality, 0);

    create_platform_directory(platform);
    build_platform_dir(platform, target_dir, sizeof(target_dir));

    printf("\n  > Download e conversione dell'audio da %s in corso...\n", get_platform_name(platform));
    printf("  Cartella: %s | Qualita': %s kbps | Formato: %s\n\n", target_dir, quality_str, ext);

    if (format == AUDIO_FLAC) {
        snprintf(command, sizeof(command),
            "yt-dlp -x --audio-format flac "
            "-o \"%s%s%%(title).80s [%%(id)s].%%(ext)s\" \"%s\"",
            target_dir, PATHSEP, url);
    } else {
        snprintf(command, sizeof(command),
            "yt-dlp -x --audio-format %s --audio-quality %sK "
            "-o \"%s%s%%(title).80s [%%(id)s].%%(ext)s\" \"%s\"",
            ext, quality_str, target_dir, PATHSEP, url);
    }

    int result = system(command);

    if (result == 0) {
        printf("\n  [OK] Audio scaricato con successo in '%s%s'\n", target_dir, PATHSEP);
    } else {
        printf("\n  [ERRORE] Errore durante il download. Verifica l'URL o la connessione.\n");
    }
}

void display_downloaded_files(Platform platform) {
    char target_dir[MAX_PATH_LEN];
    build_platform_dir(platform, target_dir, sizeof(target_dir));

    printf("\n  [FILES] File scaricati in '%s%s':\n", target_dir, PATHSEP);
    printf("  ===================================================\n");

    char command[BUFFER_SIZE];
    #ifdef _WIN32
        snprintf(command, sizeof(command), "dir /b \"%s\" 2>nul", target_dir);
    #else
        snprintf(command, sizeof(command), "ls -lh \"%s\" 2>/dev/null", target_dir);
    #endif

    system(command);
}

void handle_video_download(const char *url, Platform platform) {
    int format_choice, quality_choice;
    
    while (1) {
        clear_screen();
        display_video_menu();
        format_choice = get_user_choice();
        
        if (format_choice == VIDEO_BACK) {
            return;
        }
        
        if (format_choice < 1 || format_choice > 4) {
            printf("\n  [ERRORE] Opzione non valida. Riprova.\n");
            SLEEP(2);
            continue;
        }
        
        // Quality selection
        while (1) {
            clear_screen();
            display_quality_menu(1);
            quality_choice = get_user_choice();
            
            if (quality_choice == QUALITY_BACK) {
                break;
            }
            
            if (quality_choice < 1 || quality_choice > 4) {
                printf("\n  [ERRORE] Opzione non valida. Riprova.\n");
                SLEEP(2);
                continue;
            }
            
            download_video(url, platform, (VideoFormatChoice)format_choice, (QualityChoice)quality_choice);
            display_downloaded_files(platform);
            
            printf("\n  > Premi INVIO per continuare...\n");
            getchar();
            break;
        }
        break;
    }
}

void handle_audio_download(const char *url, Platform platform) {
    int format_choice, quality_choice;
    
    while (1) {
        clear_screen();
        display_audio_menu();
        format_choice = get_user_choice();
        
        if (format_choice == AUDIO_BACK) {
            return;
        }
        
        if (format_choice < 1 || format_choice > 5) {
            printf("\n  [ERRORE] Opzione non valida. Riprova.\n");
            SLEEP(2);
            continue;
        }
        
        // Quality selection
        while (1) {
            clear_screen();
            display_quality_menu(0);
            quality_choice = get_user_choice();
            
            if (quality_choice == QUALITY_BACK) {
                break;
            }
            
            if (quality_choice < 1 || quality_choice > 4) {
                printf("\n  [ERRORE] Opzione non valida. Riprova.\n");
                SLEEP(2);
                continue;
            }
            
            download_audio(url, platform, (AudioFormatChoice)format_choice, (QualityChoice)quality_choice);
            display_downloaded_files(platform);
            
            printf("\n  > Premi INVIO per continuare...\n");
            getchar();
            break;
        }
        break;
    }
}


int main() {
    char url[MAX_URL_LEN];
    int main_choice;
    
    create_downloads_directory();
    
    clear_screen();
    printf("\n");
    printf("  +==============================================+\n");
    printf("  |  SOCIAL MEDIA DOWNLOADER v2.1                |\n");
    printf("  |  YouTube | Facebook | Instagram | TikTok     |\n");
    printf("  |                                              |\n");
    printf("  |  Windows | Linux | macOS                     |\n");
    printf("  +==============================================+\n");
    
    printf("\n  Requisiti di Sistema:\n");
    printf("    - yt-dlp (downloader)\n");
    printf("    - ffmpeg (conversione audio)\n");
    printf("    - Connessione internet attiva\n");
    printf("\n  Suggerimento: Esegui 'setup.sh' (Linux/Mac)");
    printf(" o 'setup.bat' (Windows)\n");
    printf("     per installare le dipendenze automaticamente.\n");
    printf("\n  > Premi INVIO per continuare...\n");
    getchar();
    
    while (1) {
        clear_screen();
        display_main_menu();
        main_choice = get_user_choice();
        
        if (main_choice == EXIT_APP) {
            clear_screen();
            printf("\n");
            printf("  +==========================================+\n");
            printf("  |  Arrivederci e grazie!                 |\n");
            printf("  +==========================================+\n\n");
            break;
        }
        
        if (main_choice < 1 || main_choice > 3) {
            printf("\n  [ERRORE] Opzione non valida. Riprova.\n");
            SLEEP(2);
            continue;
        }
        
        clear_screen();
        get_url(url, sizeof(url));
        
        if (strlen(url) == 0) {
            printf("\n  [ERRORE] URL non valido.\n");
            SLEEP(2);
            continue;
        }

        Platform platform = detect_platform(url);
        if (platform == PLATFORM_OTHER) {
            printf("\n  [AVVISO] Piattaforma non riconosciuta (supportati: YouTube, Facebook, Instagram, TikTok).\n");
            printf("  Tentativo di download in '%s%sother'...\n", DOWNLOADS_DIR, PATHSEP);
            SLEEP(1);
        } else {
            printf("\n  [INFO] Piattaforma rilevata: %s (cartella: %s%s%s)\n",
                   get_platform_name(platform), DOWNLOADS_DIR, PATHSEP, get_platform_folder(platform));
            SLEEP(1);
        }

        if (main_choice == VIDEO) {
            handle_video_download(url, platform);
        } else if (main_choice == AUDIO) {
            handle_audio_download(url, platform);
        }
    }
    
    return 0;
}
