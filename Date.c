#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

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

enum month
{
    JAN = 1,
    FEB,
    MAR,
    APR,
    MAY,
    JUN,
    JUL,
    AUG,
    SEP,
    OCT,
    NOV,
    DEC
};

struct Date
{
    enum weekday day_of_week;
    uint8_t day_of_Month;
    uint8_t month;
    uint16_t year;
};

typedef struct Date Date;

static const char *weekday_names[] = {
    "Mo", "Di", "Mi", "Do", "Fr", "Sa", "So"
};

#define DATE_POOL_LEN 16

static Date date_pool[DATE_POOL_LEN];
static size_t next_date;

static Date *crate_date(enum weekday week_day,
                        uint8_t day,
                        enum month month,
                        uint16_t year)
{
    if (next_date >= DATE_POOL_LEN)
    {
        return NULL;
    }

    date_pool[next_date].day_of_week = week_day;
    date_pool[next_date].day_of_Month = day;
    date_pool[next_date].month = (uint8_t)month;
    date_pool[next_date].year = year;

    return &date_pool[next_date++];
}

static void print_date(const char *prefix, const Date *date)
{
    printf("%s: %s, %02d.%02d.%d\n",
           prefix,
           weekday_names[date->day_of_week],
           date->day_of_Month,
           date->month,
           date->year);
}

int main(void)
{
    Date *today = crate_date(MON, 16, NOV, 2026);

    if (today == NULL)
    {
        return 1;
    }

    Date *thisWeek[7];

    for (size_t i = 0; i < 7; i++)
    {
        enum weekday day_of_week =
            (enum weekday)((today->day_of_week + i) % 7);

        thisWeek[i] = crate_date(day_of_week,
                                 (uint8_t)(today->day_of_Month + i),
                                 (enum month)today->month,
                                 today->year);

        if (thisWeek[i] == NULL)
        {
            return 1;
        }
    }

    print_date("Today", today);

    char buffer[32];
    for (size_t i = 0; i < 7; i++)
    {
        snprintf(buffer, sizeof(buffer), "Day #%zu", i + 1);
        print_date(buffer, thisWeek[i]);
    }

    return 0;
}