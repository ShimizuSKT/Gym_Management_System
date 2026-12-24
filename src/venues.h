#pragma once
#include <stdbool.h>

enum { MAX_VENUES = 63, DAYS = 3 };
// 场馆和日期均从 1 开始，和菜单、旧数据文件一致。
typedef struct {
    int count;
    bool booked[MAX_VENUES + 1][DAYS + 1];
} Schedule;

typedef enum { BOOKED, INVALID_SLOT, OCCUPIED, SAVE_ERROR, HISTORY_ERROR } BookingResult;

bool load_schedule(Schedule *schedule);
bool save_schedule(const Schedule *schedule);
BookingResult reserve(Schedule *schedule, const char *name, int venue, int day);
bool load_totals(int count, int totals[MAX_VENUES + 1]);
