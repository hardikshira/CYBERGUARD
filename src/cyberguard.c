/*
 * CYBERGUARD - Cybersecurity Simulation & Defense System
 * Version: 1.0
 * Language: C11
 *
 * Educational, offline defensive-security simulator.
 * Build: gcc -std=c11 -Wall -Wextra -pedantic src/cyberguard.c -o cyberguard
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <time.h>
#include <errno.h>

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>
    #define MAKE_DIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #include <sys/types.h>
    #define MAKE_DIR(path) mkdir(path, 0755)
#endif

#define APP_NAME "CYBERGUARD"
#define VERSION "1.0"
#define DATA_DIR "data"
#define ACTIVITY_FILE "data/activity.log"
#define INTEGRITY_DB "data/integrity.db"
#define SAMPLE_LOG "data/sample_logs.txt"
#define INPUT_SIZE 512

/* ANSI terminal palette */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define CYAN    "\033[96m"
#define BLUE    "\033[94m"
#define WHITE   "\033[97m"
#define GREEN   "\033[92m"
#define YELLOW  "\033[93m"
#define RED     "\033[91m"
#define MAGENTA "\033[95m"

static void enable_terminal_colors(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &mode)) {
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

static void ensure_data_directory(void) {
    if (MAKE_DIR(DATA_DIR) != 0 && errno != EEXIST) {
        fprintf(stderr, "Warning: could not create data directory.\n");
    }
}

static void pause_enter(void) {
    char buffer[8];
    printf("\n%sPress ENTER to continue...%s", DIM, RESET);
    (void)fgets(buffer, sizeof(buffer), stdin);
}

static void read_line(const char *prompt, char *buffer, size_t size) {
    size_t len;
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) {
        buffer[0] = '\0';
        clearerr(stdin);
        return;
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static int read_int(const char *prompt, int min, int max) {
    char line[INPUT_SIZE];
    char *end;
    long value;
    for (;;) {
        read_line(prompt, line, sizeof(line));
        errno = 0;
        value = strtol(line, &end, 10);
        while (*end && isspace((unsigned char)*end)) end++;
        if (line[0] != '\0' && *end == '\0' && errno == 0 &&
            value >= min && value <= max) {
            return (int)value;
        }
        printf("%sInvalid choice. Enter a number from %d to %d.%s\n",
               YELLOW, min, max, RESET);
    }
}

static void timestamp_now(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local) strftime(buffer, size, "%Y-%m-%d %H:%M:%S", local);
    else snprintf(buffer, size, "unknown-time");
}

static void log_activity(const char *event) {
    FILE *fp = fopen(ACTIVITY_FILE, "a");
    char stamp[32];
    timestamp_now(stamp, sizeof(stamp));
    if (!fp) return;
    fprintf(fp, "[%s] %s\n", stamp, event);
    fclose(fp);
}

static void header(const char *subtitle) {
    printf("\n%s", CYAN);
    printf("  +--------------------------------------------------------------+\n");
    printf("  |  ____ _   _ ____  _____ ____  ____  _   _  __ _ ____  ____   |\n");
    printf("  | / ___| | | | __ )| ____|  _ \\|  _ \\| | | |/ _/|  _ \\/ ___|  |\n");
    printf("  || |   | | | |  _ \\|  _| | |_) | |_) | | | | |_ | |_) \\___ \\  |\n");
    printf("  || |___| |_| | |_) | |___|  _ <|  __/| |_| |  _||  _ < ___) | |\n");
    printf("  | \\____|\\___/|____/|_____|_| \\_\\_|    \\___/|_|  |_| \\_\\____/  |\n");
    printf("  +--------------------------------------------------------------+\n");
    printf("%s", RESET);
    printf("  %sCYBERSECURITY SIMULATION & DEFENSE SYSTEM%s  %s[v%s]%s\n",
           BOLD WHITE, RESET, DIM, VERSION, RESET);
    printf("  %s%s%s\n\n", BLUE, subtitle, RESET);
}

static void divider(void) {
    printf("%s  ----------------------------------------------------------------%s\n", DIM, RESET);
}

static void show_banner(void) {
    header("EDUCATIONAL SECURITY CONSOLE");
    printf("  %s[+]%s Defensive learning environment initialized.\n", GREEN, RESET);
    printf("  %s[+]%s Local file storage: enabled\n", GREEN, RESET);
    printf("  %s[+]%s Network access: not used\n", GREEN, RESET);
    divider();
}

static int count_lines(const char *path) {
    FILE *fp = fopen(path, "r");
    int count = 0, ch;
    if (!fp) return 0;
    while ((ch = fgetc(fp)) != EOF) if (ch == '\n') count++;
    fclose(fp);
    return count;
}

static void dashboard(void) {
    char stamp[32];
    timestamp_now(stamp, sizeof(stamp));
    header("COMMAND CENTER / SYSTEM OVERVIEW");
    printf("  %sSYSTEM STATUS%s      %sONLINE%s\n", BOLD, RESET, GREEN, RESET);
    printf("  Local time:          %s\n", stamp);
    printf("  Activity records:    %d\n", count_lines(ACTIVITY_FILE));
    printf("  Integrity baselines: %d\n", count_lines(INTEGRITY_DB));
    printf("  Sample log file:     %s\n", SAMPLE_LOG);
    divider();
    printf("  %sSECURITY MODULES%s\n", BOLD CYAN, RESET);
    printf("  [01] Password strength analyzer\n");
    printf("  [02] File integrity monitor\n");
    printf("  [03] Encryption learning lab\n");
    printf("  [04] Security log analyzer\n");
    printf("  [05] Phishing awareness challenge\n");
    printf("  [06] Defensive security checklist\n");
    printf("  [07] Activity history\n");
    printf("  [08] About / help\n");
    printf("  [00] Exit\n");
    divider();
}

static void password_analyzer(void) {
    char password[INPUT_SIZE];
    int upper = 0, lower = 0, digit = 0, symbol = 0, score = 0;
    size_t i, len;
    header("PASSWORD STRENGTH ANALYZER");
    printf("  Your password is analyzed locally and is NOT saved.\n\n");
    read_line("  Enter a test password: ", password, sizeof(password));
    len = strlen(password);
    for (i = 0; i < len; i++) {
        unsigned char c = (unsigned char)password[i];
        if (isupper(c)) upper = 1;
        else if (islower(c)) lower = 1;
        else if (isdigit(c)) digit = 1;
        else symbol = 1;
    }

    if (len >= 8) score++;
    if (len >= 12) score++;
    if (upper) score++;
    if (lower) score++;
    if (digit) score++;
    if (symbol) score++;

    printf("\n  %sANALYSIS RESULTS%s\n", BOLD, RESET);
    printf("  Length:             %s%lu characters%s\n", CYAN, (unsigned long)len, RESET);
    printf("  Uppercase letters:  %s%s%s\n", upper ? GREEN : RED, upper ? "Present" : "Missing", RESET);
    printf("  Lowercase letters:  %s%s%s\n", lower ? GREEN : RED, lower ? "Present" : "Missing", RESET);
    printf("  Numbers:            %s%s%s\n", digit ? GREEN : RED, digit ? "Present" : "Missing", RESET);
    printf("  Symbols:            %s%s%s\n", symbol ? GREEN : RED, symbol ? "Present" : "Missing", RESET);
    printf("  Strength score:     %d/6\n", score);

    if (len < 8 || score <= 2)
        printf("  Rating: %sWEAK - use a longer, unique passphrase.%s\n", RED, RESET);
    else if (score <= 4)
        printf("  Rating: %sMODERATE - add length and character variety.%s\n", YELLOW, RESET);
    else
        printf("  Rating: %sSTRONG - good structure; keep it unique.%s\n", GREEN, RESET);

    printf("\n  Tips: use 12+ characters, avoid names/dates, never reuse passwords,\n");
    printf("  and consider a reputable password manager.\n");
    log_activity("Password strength analysis completed (password not stored)");
    memset(password, 0, sizeof(password));
    pause_enter();
}

/* FNV-1a is used here as a teaching checksum, not a cryptographic hash. */
static int fnv1a_file(const char *path, uint32_t *hash_out) {
    FILE *fp = fopen(path, "rb");
    uint32_t hash = 2166136261u;
    int byte;
    if (!fp) return 0;
    while ((byte = fgetc(fp)) != EOF) {
        hash ^= (uint32_t)(unsigned char)byte;
        hash *= 16777619u;
    }
    if (ferror(fp)) {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    *hash_out = hash;
    return 1;
}

static void integrity_monitor(void) {
    int choice;
    char path[INPUT_SIZE];
    char line[INPUT_SIZE + 64];
    uint32_t hash;
    FILE *fp;
    header("FILE INTEGRITY MONITOR");
    printf("  Uses FNV-1a checksums to demonstrate file-change detection.\n");
    printf("  Note: FNV-1a is NOT cryptographically secure.\n\n");
    printf("  [1] Create / update a baseline\n");
    printf("  [2] Verify a file against its baseline\n");
    printf("  [3] List saved baselines\n");
    printf("  [0] Return\n\n");
    choice = read_int("  Select: ", 0, 3);
    if (choice == 0) return;

    if (choice == 3) {
        fp = fopen(INTEGRITY_DB, "r");
        if (!fp) {
            printf("\n  No baselines saved yet.\n");
        } else {
            printf("\n  %sSAVED BASELINES%s\n", BOLD, RESET);
            while (fgets(line, sizeof(line), fp)) printf("  %s", line);
            fclose(fp);
        }
        pause_enter();
        return;
    }

    read_line("  Enter file path (relative or absolute): ", path, sizeof(path));
    if (path[0] == '\0' || strchr(path, '|')) {
        printf("  Invalid path.\n");
        pause_enter();
        return;
    }
    if (!fnv1a_file(path, &hash)) {
        printf("  %sCould not read file: %s%s\n", RED, path, RESET);
        pause_enter();
        return;
    }

    if (choice == 1) {
        FILE *in = fopen(INTEGRITY_DB, "r");
        FILE *out = fopen("data/integrity.tmp", "w");
        int replaced = 0;
        if (!out) {
            if (in) fclose(in);
            printf("  Could not update baseline database.\n");
            pause_enter();
            return;
        }
        if (in) {
            while (fgets(line, sizeof(line), in)) {
                char *sep = strchr(line, '|');
                if (sep) {
                    *sep = '\0';
                    if (strcmp(line, path) == 0) {
                        fprintf(out, "%s|%08X\n", path, hash);
                        replaced = 1;
                    } else {
                        *sep = '|';
                        fputs(line, out);
                    }
                } else fputs(line, out);
            }
            fclose(in);
        }
        if (!replaced) fprintf(out, "%s|%08X\n", path, hash);
        fclose(out);
        remove(INTEGRITY_DB);
        if (rename("data/integrity.tmp", INTEGRITY_DB) != 0) {
            printf("  Could not finalize database update.\n");
        } else {
            printf("  %sBaseline saved.%s Checksum: %08X\n", GREEN, RESET, hash);
            log_activity("File integrity baseline created or updated");
        }
    } else {
        int found = 0, matched = 0;
        fp = fopen(INTEGRITY_DB, "r");
        if (fp) {
            while (fgets(line, sizeof(line), fp)) {
                char *sep = strchr(line, '|');
                if (sep) {
                    unsigned int stored = 0;
                    *sep = '\0';
                    if (strcmp(line, path) == 0) {
                        (void)sscanf(sep + 1, "%x", &stored);
                        found = 1;
                        matched = (stored == hash);
                        break;
                    }
                }
            }
            fclose(fp);
        }
        if (!found) {
            printf("  %sNo baseline found. Create one first.%s\n", YELLOW, RESET);
        } else if (matched) {
            printf("  %s[PASS] File matches its saved baseline.%s\n", GREEN, RESET);
            printf("  Current checksum: %08X\n", hash);
        } else {
            printf("  %s[ALERT] File differs from its saved baseline!%s\n", RED, RESET);
            printf("  Current checksum: %08X\n", hash);
            log_activity("ALERT: file integrity mismatch detected");
        }
    }
    pause_enter();
}

static void caesar_transform(const char *input, char *output, int shift) {
    size_t i;
    for (i = 0; input[i] && i < INPUT_SIZE - 1; i++) {
        unsigned char c = (unsigned char)input[i];
        if (c >= 'A' && c <= 'Z')
            output[i] = (char)('A' + (c - 'A' + shift + 26) % 26);
        else if (c >= 'a' && c <= 'z')
            output[i] = (char)('a' + (c - 'a' + shift + 26) % 26);
        else output[i] = (char)c;
    }
    output[i] = '\0';
}

static void encryption_lab(void) {
    char input[INPUT_SIZE], output[INPUT_SIZE];
    int mode, shift;
    header("ENCRYPTION LEARNING LAB");
    printf("  Demonstrates the historical Caesar substitution cipher.\n");
    printf("  This cipher is for learning only and is not secure.\n\n");
    printf("  [1] Encrypt text\n  [2] Decrypt text\n");
    mode = read_int("\n  Select mode: ", 1, 2);
    shift = read_int("  Enter shift (1-25): ", 1, 25);
    read_line("  Enter text: ", input, sizeof(input));
    caesar_transform(input, output, mode == 1 ? shift : -shift);
    printf("\n  %sResult:%s %s\n", CYAN, RESET, output);
    log_activity(mode == 1 ? "Caesar cipher encryption demo used" :
                             "Caesar cipher decryption demo used");
    pause_enter();
}

static void log_analyzer(void) {
    char path[INPUT_SIZE], line[INPUT_SIZE];
    FILE *fp;
    int total = 0, errors = 0, warnings = 0, info = 0, suspicious = 0;
    header("SECURITY LOG ANALYZER");
    printf("  Scans a text log for common severity and security keywords.\n");
    printf("  Try the included file: %s\n\n", SAMPLE_LOG);
    read_line("  Log file path (ENTER for sample): ", path, sizeof(path));
    if (path[0] == '\0') snprintf(path, sizeof(path), "%s", SAMPLE_LOG);
    fp = fopen(path, "r");
    if (!fp) {
        printf("  %sUnable to open log file.%s\n", RED, RESET);
        pause_enter();
        return;
    }
    while (fgets(line, sizeof(line), fp)) {
        char lower[INPUT_SIZE];
        size_t i;
        total++;
        for (i = 0; line[i] && i < sizeof(lower) - 1; i++)
            lower[i] = (char)tolower((unsigned char)line[i]);
        lower[i] = '\0';
        if (strstr(lower, "error") || strstr(lower, "failed")) errors++;
        if (strstr(lower, "warn")) warnings++;
        if (strstr(lower, "info")) info++;
        if (strstr(lower, "unauthorized") || strstr(lower, "denied") ||
            strstr(lower, "malware") || strstr(lower, "suspicious")) suspicious++;
    }
    fclose(fp);
    printf("\n  %sANALYSIS REPORT%s\n", BOLD, RESET);
    printf("  Lines scanned:       %d\n", total);
    printf("  Errors / failures:   %s%d%s\n", errors ? RED : GREEN, errors, RESET);
    printf("  Warnings:            %s%d%s\n", warnings ? YELLOW : GREEN, warnings, RESET);
    printf("  Info entries:        %d\n", info);
    printf("  Security keywords:   %s%d%s\n", suspicious ? RED : GREEN, suspicious, RESET);
    if (suspicious || errors)
        printf("\n  %sReview flagged entries manually. Keyword matches are not proof of an attack.%s\n", YELLOW, RESET);
    else
        printf("\n  No matching high-priority keywords found in this simple scan.\n");
    log_activity("Security log analysis completed");
    pause_enter();
}

static void phishing_quiz(void) {
    const char *questions[] = {
        "An email says your account will close in 10 minutes unless you click a link. What should you do?",
        "A known colleague unexpectedly asks for your password by email. What is safest?",
        "A website URL has a misspelled version of a familiar brand. What should you do?"
    };
    const char *options[][3] = {
        {"Click immediately", "Visit the official site independently to verify", "Reply with your details"},
        {"Send the password", "Share it in a document", "Never share it; verify through a trusted channel"},
        {"Enter your login", "Close it and use a trusted bookmark or official URL", "Ignore the spelling"}
    };
    const int answers[] = {2, 3, 2};
    int score = 0, i, answer;
    header("PHISHING AWARENESS CHALLENGE");
    printf("  Choose the safest response for each scenario.\n\n");
    for (i = 0; i < 3; i++) {
        printf("  %sQuestion %d:%s %s\n", CYAN, i + 1, RESET, questions[i]);
        printf("    1) %s\n    2) %s\n    3) %s\n",
               options[i][0], options[i][1], options[i][2]);
        answer = read_int("  Your answer: ", 1, 3);
        if (answer == answers[i]) {
            printf("  %sCorrect!%s\n\n", GREEN, RESET);
            score++;
        } else {
            printf("  %sNot quite.%s Best answer: %d.\n\n", YELLOW, RESET, answers[i]);
        }
    }
    printf("  Final score: %d/3\n", score);
    if (score == 3) printf("  %sExcellent security awareness!%s\n", GREEN, RESET);
    else printf("  Review links, urgency tactics, and requests for credentials.\n");
    log_activity("Phishing awareness quiz completed");
    pause_enter();
}

static void checklist(void) {
    const char *items[] = {
        "Use unique passwords for important accounts",
        "Enable multi-factor authentication where available",
        "Install operating-system and application updates",
        "Keep reliable backups of important files",
        "Use a screen lock and secure device access",
        "Verify unexpected links and attachments",
        "Review account sign-in alerts and sessions",
        "Use trusted sources for software downloads"
    };
    int checked = 0, i, choice;
    header("DEFENSIVE SECURITY CHECKLIST");
    printf("  Mark the practices you currently follow.\n\n");
    for (i = 0; i < 8; i++) {
        printf("  %d. %s\n", i + 1, items[i]);
        choice = read_int("     Follow this practice? (1=Yes, 2=No): ", 1, 2);
        if (choice == 1) checked++;
    }
    printf("\n  Readiness score: %d/8 (%d%%)\n", checked, checked * 100 / 8);
    if (checked >= 7) printf("  %sGreat baseline. Keep reviewing it regularly.%s\n", GREEN, RESET);
    else if (checked >= 4) printf("  %sGood start. Improve the unchecked practices.%s\n", YELLOW, RESET);
    else printf("  %sPrioritize the basics, starting with MFA and updates.%s\n", RED, RESET);
    log_activity("Defensive security checklist completed");
    pause_enter();
}

static void activity_history(void) {
    FILE *fp = fopen(ACTIVITY_FILE, "r");
    char line[INPUT_SIZE];
    header("ACTIVITY HISTORY");
    if (!fp) {
        printf("  No activity recorded yet.\n");
    } else {
        int any = 0;
        while (fgets(line, sizeof(line), fp)) {
            fputs("  ", stdout);
            fputs(line, stdout);
            any = 1;
        }
        if (!any) printf("  No activity recorded yet.\n");
        fclose(fp);
    }
    pause_enter();
}

static void about(void) {
    header("ABOUT CYBERGUARD");
    printf("  CYBERGUARD is a C-based cybersecurity learning simulator.\n\n");
    printf("  Learning objectives:\n");
    printf("   - Practice basic password hygiene.\n");
    printf("   - Understand file integrity checks and baselines.\n");
    printf("   - Explore a classical substitution cipher.\n");
    printf("   - Identify common log indicators and phishing tactics.\n");
    printf("   - Review everyday defensive security habits.\n\n");
    printf("  Technical concepts used:\n");
    printf("   - Functions, arrays, strings, loops and conditional logic.\n");
    printf("   - File handling (fopen, fgets, fprintf, fclose).\n");
    printf("   - Input validation, timestamps and modular design.\n\n");
    printf("  Limitations: educational heuristics only; no network scanning,\n");
    printf("  malware detection, secure cryptography, or forensic guarantees.\n");
    pause_enter();
}

int main(void) {
    int choice;
    enable_terminal_colors();
    ensure_data_directory();
    show_banner();
    log_activity("CYBERGUARD application started");

    do {
        dashboard();
        choice = read_int("  CYBERGUARD >> ", 0, 8);
        switch (choice) {
            case 1: password_analyzer(); break;
            case 2: integrity_monitor(); break;
            case 3: encryption_lab(); break;
            case 4: log_analyzer(); break;
            case 5: phishing_quiz(); break;
            case 6: checklist(); break;
            case 7: activity_history(); break;
            case 8: about(); break;
            case 0:
                log_activity("CYBERGUARD application closed");
                printf("\n  %sSession closed. Stay cyber-aware!%s\n\n", CYAN, RESET);
                break;
        }
    } while (choice != 0);

    return 0;
}
