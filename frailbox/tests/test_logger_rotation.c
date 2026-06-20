#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../include/logger.h"

static int file_exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

static long file_size(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0) {
        return -1;
    }
    return (long)st.st_size;
}

static void remove_if_exists(const char *path)
{
    if (path != NULL) {
        remove(path);
    }
}

int main(void)
{
    char dir_template[] = "/tmp/frailbox-log-rotation-XXXXXX";
    char *dir = mkdtemp(dir_template);
    char log_path[512];
    char rotated_path[512];

    if (dir == NULL) {
        perror("mkdtemp");
        return 1;
    }

    snprintf(log_path, sizeof(log_path), "%s/frailbox.log", dir);
    setenv("LOG_FILE", log_path, 1);
    setenv("LOG_LEVEL", "info", 1);
    setenv("LOG_NO_TIMESTAMPS", "1", 1);
    setenv("LOG_ROTATE_MAX_BYTES", "512", 1);
    setenv("LOG_ROTATE_FILES", "3", 1);

    if (log_init() != 0) {
        fprintf(stderr, "log_init failed\n");
        return 1;
    }

    for (int i = 0; i < 80; i++) {
        LOG_INFO("rotation test message %02d abcdefghijklmnopqrstuvwxyz", i);
    }

    log_shutdown();

    if (!file_exists(log_path)) {
        fprintf(stderr, "expected active log file to exist: %s\n", log_path);
        return 1;
    }

    for (int i = 1; i <= 3; i++) {
        snprintf(rotated_path, sizeof(rotated_path), "%s.%d", log_path, i);
        if (!file_exists(rotated_path)) {
            fprintf(stderr, "expected rotated log file to exist: %s\n", rotated_path);
            return 1;
        }
        if (file_size(rotated_path) <= 0) {
            fprintf(stderr, "expected rotated log file to be non-empty: %s\n", rotated_path);
            return 1;
        }
    }

    snprintf(rotated_path, sizeof(rotated_path), "%s.4", log_path);
    if (file_exists(rotated_path)) {
        fprintf(stderr, "expected retention to remove fourth rotated file: %s\n", rotated_path);
        return 1;
    }

    remove_if_exists(log_path);
    for (int i = 1; i <= 4; i++) {
        snprintf(rotated_path, sizeof(rotated_path), "%s.%d", log_path, i);
        remove_if_exists(rotated_path);
    }
    rmdir(dir);

    return 0;
}
