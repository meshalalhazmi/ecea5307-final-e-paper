#include "epd_backend.h"

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static volatile sig_atomic_t g_stop = 0;

static void handle_signal(int signo)
{
    (void)signo;
    g_stop = 1;
}

static unsigned int sleep_seconds(unsigned int seconds)
{
    while (seconds > 0 && !g_stop) {
        seconds = sleep(seconds);
    }
    return seconds;
}

int main(int argc, char **argv)
{
    int run_once = 0;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--once") == 0) {
            run_once = 1;
        }
    }

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    signal(SIGHUP, handle_signal);

    if (epd_backend_init() != 0) {
        fprintf(stderr, "epd backend init failed\n");
        return 1;
    }

    char last_time[6] = {0};

    while (!g_stop) {
        time_t now = time(NULL);
        if (now == (time_t)-1) {
            sleep_seconds(1);
            continue;
        }

        struct tm tm_now;
        if (localtime_r(&now, &tm_now) == NULL) {
            sleep_seconds(1);
            continue;
        }

        char time_str[6] = {0};
        if (strftime(time_str, sizeof(time_str), "%H:%M", &tm_now) == 0) {
            sleep_seconds(1);
            continue;
        }

        if (strcmp(time_str, last_time) != 0) {
            if (epd_backend_draw_time(time_str) == 0) {
                strncpy(last_time, time_str, sizeof(last_time) - 1);
                last_time[sizeof(last_time) - 1] = '\0';
            }
        }

        if (run_once) {
            break;
        }

        int sleep_for = 60 - tm_now.tm_sec;
        if (sleep_for <= 0 || sleep_for > 60) {
            sleep_for = 60;
        }
        sleep_seconds((unsigned int)sleep_for);
    }

    epd_backend_sleep();
    epd_backend_deinit();

    return 0;
}
