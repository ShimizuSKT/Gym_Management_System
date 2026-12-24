#include "venues.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

bool load_schedule(Schedule *schedule) {
    FILE *file = fopen("list.txt", "r");
    if (!file)
        return false;
    *schedule = (Schedule){0};
    char digit;
    bool valid = fscanf(file, "%d", &schedule->count) == 1 && schedule->count >= 0 &&
                 schedule->count <= MAX_VENUES;
    for (int v = 1; valid && v <= schedule->count; ++v) {
        for (int d = 1; d <= DAYS; ++d) {
            if (fscanf(file, " %c", &digit) != 1 || (digit != '0' && digit != '1')) {
                valid = false;
                break;
            }
            schedule->booked[v][d] = digit == '1';
        }
    }
    valid = valid && fscanf(file, " %c", &digit) == EOF && !ferror(file);
    fclose(file);
    return valid;
}

bool save_schedule(const Schedule *schedule) {
    FILE *file = fopen("list.tmp", "w");
    if (!file)
        return false;
    fprintf(file, "%d\n", schedule->count);
    for (int v = 1; v <= schedule->count; ++v) {
        for (int d = 1; d <= DAYS; ++d)
            fputc(schedule->booked[v][d] ? '1' : '0', file);
        fputc('\n', file);
    }
    bool ok = !ferror(file);
    return fclose(file) == 0 && ok &&
           MoveFileExA("list.tmp", "list.txt", MOVEFILE_REPLACE_EXISTING);
}

BookingResult reserve(Schedule *schedule, const char *name, int venue, int day) {
    if (venue < 1 || venue > schedule->count || day < 1 || day > DAYS)
        return INVALID_SLOT;
    if (schedule->booked[venue][day])
        return OCCUPIED;

    FILE *history = fopen("mem.txt", "a");
    if (!history)
        return SAVE_ERROR;
    FILE *stats = fopen("statistics.txt", "a");
    schedule->booked[venue][day] = true;
    if (!stats || !save_schedule(schedule)) {
        schedule->booked[venue][day] = false;
        fclose(history);
        if (stats)
            fclose(stats);
        return SAVE_ERROR;
    }
    int a = fprintf(history, "%s %d\n", name, venue);
    int b = fprintf(stats, "\n%d", venue);
    int history_error = fclose(history);
    int stats_error = fclose(stats);
    return a < 0 || b < 0 || history_error || stats_error ? HISTORY_ERROR : BOOKED;
}

// 旧版第一行无分隔符，只有预约明细能区分 11 和两个 1。
static bool legacy_totals(const char *digits, int count, int *totals) {
    FILE *history = fopen("mem.txt", "r");
    if (!history)
        return false;
    while (*digits) {
        int venue;
        char id[16];
        if (fscanf(history, "%*63s%d", &venue) != 1 || venue < 1 || venue > count)
            break;
        int length = snprintf(id, sizeof id, "%d", venue);
        if (strncmp(id, digits, length) != 0)
            break;
        ++totals[venue];
        digits += length;
    }
    fclose(history);
    return !*digits;
}

bool load_totals(int count, int totals[MAX_VENUES + 1]) {
    FILE *stats = fopen("statistics.txt", "r");
    if (!stats)
        return false;
    char line[4096];
    bool first = true, ok = true;
    while (ok && fgets(line, sizeof line, stats)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (first && *line) {
            ok = legacy_totals(line, count, totals);
        } else if (*line) {
            char *end;
            long id = strtol(line, &end, 10);
            ok = !*end && id >= 1 && id <= count;
            if (ok)
                ++totals[id];
        }
        first = false;
    }
    ok = ok && !ferror(stats);
    fclose(stats);
    return ok;
}
