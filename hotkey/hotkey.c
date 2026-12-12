/*
 * gptokeyb-style force-quit helper (generic template).
 *
 * Usage:
 *   hotkey [pad-name-substring] [game-argv0]
 * Defaults:
 *   pad  = "MIYOO Player1"
 *   game = "./bin/elona"
 *
 * Behavior:
 *   - reads the physical gamepad directly from /dev/input/event*
 *   - Start+Select held ~0.7s -> SIGKILL the game process
 *   - ignores the first 1.5s and requires both buttons released once
 *     (avoids phantom presses at boot)
 *
 * Build (Miyoo Flip toolchain):
 *   aarch64-buildroot-linux-gnu-gcc -O2 -static -o hotkey hotkey.c
 */
#define _GNU_SOURCE
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static const char *g_pad_name = "MIYOO Player1";
static const char *g_game_argv0 = "./bin/elona";

static long long now_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static int find_pad(char *path, size_t cap)
{
    FILE *f = fopen("/proc/bus/input/devices", "r");
    if (!f) return -1;
    char line[512];
    int match = 0;
    char ev[32] = {0};
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '\n') {
            if (match && ev[0]) {
                snprintf(path, cap, "/dev/input/%s", ev);
                fclose(f);
                return 0;
            }
            match = 0;
            ev[0] = 0;
            continue;
        }
        if (!strncmp(line, "N: Name=", 8) && strstr(line, g_pad_name)) match = 1;
        if (!strncmp(line, "H: Handlers=", 12)) {
            char *p = strstr(line, "event");
            if (p) sscanf(p, "%31s", ev);
        }
    }
    fclose(f);
    return -1;
}

static pid_t find_game(void)
{
    DIR *d = opendir("/proc");
    if (!d) return -1;
    struct dirent *e;
    pid_t best = -1;
    while ((e = readdir(d)) != NULL) {
        if (e->d_name[0] < '0' || e->d_name[0] > '9') continue;
        char p[64], buf[512];
        snprintf(p, sizeof(p), "/proc/%s/cmdline", e->d_name);
        int fd = open(p, O_RDONLY);
        if (fd < 0) continue;
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        close(fd);
        if (n <= 0) continue;
        buf[n] = 0;
        if (!strcmp(buf, g_game_argv0)) {
            best = (pid_t)atoi(e->d_name);
        }
    }
    closedir(d);
    return best;
}

int main(int argc, char **argv)
{
    if (argc > 1) g_pad_name = argv[1];
    if (argc > 2) g_game_argv0 = argv[2];

    if (argc > 1 && !strcmp(argv[1], "--kill-now")) {
        pid_t pid = find_game();
        if (pid > 0) {
            fprintf(stderr, "[hotkey] kill %d\n", pid);
            kill(pid, SIGKILL);
            return 0;
        }
        return 1;
    }

    char path[128];
    if (find_pad(path, sizeof(path)) != 0) {
        fprintf(stderr, "[hotkey] gamepad not found\n");
        return 1;
    }
    int fd = open(path, O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        perror("open pad");
        return 1;
    }
    fprintf(stderr, "[hotkey] watching %s\n", path);

    int start = 0, select = 0;
    long long since = 0;
    long long arm_at = now_ms() + 1500;
    int released = 0;
    struct input_event evs[64];

    for (;;) {
        usleep(8000);
        ssize_t n;
        while ((n = read(fd, evs, sizeof(evs))) > 0) {
            int cnt = (int)(n / (ssize_t)sizeof(evs[0]));
            for (int i = 0; i < cnt; i++) {
                if (evs[i].type != EV_KEY) continue;
                if (evs[i].code == BTN_START) start = evs[i].value;
                else if (evs[i].code == BTN_SELECT || evs[i].code == BTN_BACK) select = evs[i].value;
            }
        }
        if (now_ms() < arm_at) {
            since = 0;
            continue;
        }
        if (!start && !select) released = 1;
        if (start && select && released) {
            if (!since) {
                since = now_ms();
            } else if (now_ms() - since > 700) {
                pid_t pid = find_game();
                fprintf(stderr, "[hotkey] quit combo -> kill %d\n", (int)pid);
                if (pid > 0) kill(pid, SIGKILL);
                return 0;
            }
        } else {
            since = 0;
        }
    }
}
