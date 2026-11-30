#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct Date;

void print_date(const char *prefix, struct Date date);

enum weekday
{
    MON,
    TUE,
    WEN,
    THU,
    FRI,
    SAT,
    SUN
};

char *weekday_names[] = {
    [0] = "Mo", [1] = "Di", [2] = "Mi", [3] = "Do", [4] = "Fr", [5] = "Sa", [6] = "So"};

struct Date
{
    enum weekday day_of_week;
    uint8_t day_of_Month;
    uint8_t month;
    uint16_t year;
};

void print_date(const char *prefix, struct Date date)
{
    printf("%s: %s, %02d.%02d.%d\n",
           prefix,
           weekday_names[date.day_of_week],
           date.day_of_Month,
           date.month,
           date.year);
}

int main(int argc, char *argv[])
{
    struct Date start_of_week = {MON, 16, 11, 2026};

    struct Date thisWeek[7] = {0};
    for (int i = 0; i < 7; i++)
    {

        thisWeek[i].day_of_week = (start_of_week.day_of_week + i) % 7;

        thisWeek[i].day_of_Month = start_of_week.day_of_Month + i;

        thisWeek[i].month = start_of_week.month;
        thisWeek[i].year = start_of_week.year;
    }

    size_t date_count = sizeof(thisWeek) / sizeof(struct Date);

    print_date("Today", start_of_week);
    const size_t buffer_len = 7;
    char buffer[buffer_len];
    for (int i = 0; i < date_count; i++)
    {
        sprintf(buffer, "Day #%d", i+1);
        print_date(buffer, thisWeek[i]);
    }

    return 0;
}