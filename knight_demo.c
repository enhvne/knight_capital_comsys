#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum { SERVER_COUNT = 8, TARGET = 100, CHILD = 20, MAX_STEPS = 15 };
enum Version { LEGACY, RLP };

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: knight_demo normal|failure|safe|guard|flag-off|rollback\n");
        return 2;
    }

    const char *mode = argv[1];
    const bool normal = strcmp(mode, "normal") == 0;
    const bool failure = strcmp(mode, "failure") == 0;
    const bool safe = strcmp(mode, "safe") == 0;
    const bool guard = strcmp(mode, "guard") == 0;
    const bool flag_off = strcmp(mode, "flag-off") == 0;
    const bool rollback = strcmp(mode, "rollback") == 0;
    if (!(normal || failure || safe || guard || flag_off || rollback)) {
        fprintf(stderr, "Unknown mode: %s\n", mode);
        return 2;
    }

    enum Version servers[SERVER_COUNT];
    for (int i = 0; i < SERVER_COUNT; ++i) {
        const bool updated = !rollback && (normal || i < SERVER_COUNT - 1);
        servers[i] = updated ? RLP : LEGACY;
    }

    int stale = 0;
    for (int i = 0; i < SERVER_COUNT; ++i) {
        stale += servers[i] == LEGACY;
    }

    /* Send the sample order to server 8, where the update was missed. */
    const enum Version selected = servers[SERVER_COUNT - 1];
    const bool flag = !flag_off;
    const bool power_peg = flag && selected == LEGACY;
    int actual = 0;
    int tracked = 0;
    const char *stop = "target";
    printf("mode=%s stale=%d flag=%d target=%d\n", mode, stale, flag, TARGET);
    if (safe && stale > 0) {
        stop = "version-check";
    } else {
        int step = 0;
        while (tracked < TARGET && step < MAX_STEPS) {
            if (guard && actual + CHILD > TARGET) {
                stop = "output-limit";
                break;
            }
            actual += CHILD;
            /* This count stays at zero when the old Power Peg path runs. */
            if (!power_peg) {
                tracked += CHILD;
            }
            printf("step=%02d actual=%d tracked=%d\n", ++step, actual, tracked);
        }
        if (step == MAX_STEPS && tracked < TARGET) {
            stop = "demo-cap";
        }
    }
    printf("summary actual=%d tracked=%d stale=%d stop=%s\n", actual, tracked, stale, stop);
    return 0;
}
