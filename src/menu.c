#include "menu.h"
#include "accounts.h"
#include "console.h"
#include "venues.h"
#include <stdio.h>
#include <string.h>

static void show_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) {
        printf("无法打开文件 / Cannot open %s\n", path);
        return;
    }
    int ch;
    while ((ch = fgetc(file)) != EOF)
        putchar(ch);
    fclose(file);
}

static void edit_notice(void) {
    puts("1. 追加公告 / Append\n2. 重写公告 / Replace");
    int choice = read_number();
    if (choice != 1 && choice != 2) {
        puts("无效操作 / Invalid operation.");
        return;
    }
    char text[10000];
    puts("请输入公告 / Enter announcement.");
    if (!read_line(text, sizeof text)) {
        puts("公告过长 / Too long.");
        return;
    }
    FILE *file = fopen("filen.txt", choice == 1 ? "a" : "w");
    if (!file) {
        puts("无法打开公告 / Cannot open filen.txt");
        return;
    }
    int result = fprintf(file, "%s%s", choice == 1 ? "\n" : "", text);
    puts(fclose(file) || result < 0 ? "写入失败 / Write failed."
                                    : "公告已更新 / Announcement added.");
}

static void show_schedule(const Schedule *schedule) {
    puts("场馆 / Stadium    今天 / Today    明天 / Tomorrow    后天 / Day 3");
    for (int v = 1; v <= schedule->count; ++v) {
        printf("场馆 %2d  ", v);
        for (int d = 1; d <= DAYS; ++d)
            printf("  %s", schedule->booked[v][d] ? "不可用(Unavailable)" : "可用(Available)");
        putchar('\n');
    }
}

static void book_venue(Schedule *schedule, const char *name) {
    puts("场馆编号 / Stadium number");
    int venue = read_number();
    puts("预约日期 / Day (1 今天 Today, 2 明天 Tomorrow, 3 后天 Day 3)");
    int day = read_number();
    switch (reserve(schedule, name, venue, day)) {
        case BOOKED:
            puts("预约成功 / Stadium available, reservation done.");
            break;
        case INVALID_SLOT:
            puts("场馆或日期不存在 / Invalid stadium or date.");
            break;
        case OCCUPIED:
            puts("场馆不可用 / Stadium unavailable.");
            break;
        case SAVE_ERROR:
            puts("保存失败 / Write failed.");
            break;
        case HISTORY_ERROR:
            puts("已锁定场馆，记录写入失败 / Reserved, history write failed.");
            break;
    }
}

static void edit_schedule(Schedule *schedule) {
    puts("1. 重置所有场馆 / Reset all\n2. 新增场馆 / Add stadium");
    int choice = read_number();
    if (choice == 1) {
        memset(schedule->booked, 0, sizeof schedule->booked);
    } else if (choice == 2 && schedule->count < MAX_VENUES) {
        ++schedule->count;
    } else {
        puts("无效操作或场馆已满 / Invalid operation or stadium limit reached.");
        return;
    }
    puts(save_schedule(schedule) ? "修改成功 / Done." : "保存失败 / Write failed.");
}

static void show_statistics(int count) {
    int totals[MAX_VENUES + 1] = {0};
    if (!load_totals(count, totals)) {
        puts("无法核对统计数据 / Check statistics.txt and mem.txt");
        return;
    }
    for (int v = 1; v <= count; ++v)
        printf("场馆 %d 预约总数 / Stadium No.%d Total Reservation Number: %d\n", v, v, totals[v]);
}

int menu(void) {
    clear_screen();
    puts("体育场馆预约系统 / Stadium reservations\n"
         "0. 查看公告 / Notices\n1. 场馆状态 / Availability\n2. 预约场馆 / Reserve\n"
         "管理员 / Admin only\n3. 场馆管理 / Manage venues\n4. 数据统计 / Statistics\n"
         "5. 登录日志 / Login log\n6. 公告管理 / Manage notices\n7. 退出 / Exit");
    printf("请选择 / Select: ");
    return read_number();
}

void dispatch(int choice, const char *name) {
    if (choice >= 3 && choice <= 6 && !is_admin(name)) {
        puts("仅限管理员使用 / Admin only.");
        return;
    }
    Schedule schedule;
    if (choice >= 1 && choice <= 4 && !load_schedule(&schedule)) {
        puts("场馆数据异常 / list.txt error");
        return;
    }
    switch (choice) {
        case 0:
            show_file("filen.txt");
            break;
        case 1:
            show_schedule(&schedule);
            break;
        case 2:
            book_venue(&schedule, name);
            break;
        case 3:
            edit_schedule(&schedule);
            break;
        case 4:
            show_statistics(schedule.count);
            break;
        case 5:
            show_file("log.txt");
            break;
        case 6:
            edit_notice();
            break;
        default:
            puts("不存在此功能 / Function not exist.");
            break;
    }
}
