#include <stimela/stimela.hpp>

struct report {
    size_t total = 0;
    size_t passed = 0;
    size_t failed = 0;
} report;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    /* Test 01: Default constructor initializes year to current system UTC year */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.year() == static_cast<size_t>(before_tm.tm_year + 1900)) ||
                   (d.year() == static_cast<size_t>(after_tm.tm_year + 1900)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 01: Default constructor initializes year to current system UTC year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 01: Default constructor initializes year to current system UTC year\033[0m\n");
        }
    }

    /* Test 02: Default constructor initializes month to current system UTC month (0..11) */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.month() == static_cast<size_t>(before_tm.tm_mon)) ||
                   (d.month() == static_cast<size_t>(after_tm.tm_mon)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 02: Default constructor initializes month to current system UTC month (0..11)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 02: Default constructor initializes month to current system UTC month (0..11)\033[0m\n");
        }
    }

    /* Test 03: Default constructor initializes day to current system UTC day of month */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.day() == static_cast<size_t>(before_tm.tm_mday)) ||
                   (d.day() == static_cast<size_t>(after_tm.tm_mday)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 03: Default constructor initializes day to current system UTC day of month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 03: Default constructor initializes day to current system UTC day of month\033[0m\n");
        }
    }

    /* Test 04: Default constructor initializes hour to current system UTC hour */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.hour() == static_cast<size_t>(before_tm.tm_hour)) ||
                   (d.hour() == static_cast<size_t>(after_tm.tm_hour)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 04: Default constructor initializes hour to current system UTC hour\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 04: Default constructor initializes hour to current system UTC hour\033[0m\n");
        }
    }

    /* Test 05: Default constructor initializes minute to current system UTC minute */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.minute() == static_cast<size_t>(before_tm.tm_min)) ||
                   (d.minute() == static_cast<size_t>(after_tm.tm_min)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 05: Default constructor initializes minute to current system UTC minute\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 05: Default constructor initializes minute to current system UTC minute\033[0m\n");
        }
    }

    /* Test 06: Default constructor initializes second to current system UTC second */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.second() == static_cast<size_t>(before_tm.tm_sec > 59 ? 59 : before_tm.tm_sec)) ||
                   (d.second() == static_cast<size_t>(after_tm.tm_sec > 59 ? 59 : after_tm.tm_sec)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 06: Default constructor initializes second to current system UTC second\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 06: Default constructor initializes second to current system UTC second\033[0m\n");
        }
    }

    /* Test 07: Default constructor initializes millisecond within 0..999 */
    {
        report.total++;
        stimela::date d;
        bool ok = (d.millisecond() <= 999);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 07: Default constructor initializes millisecond within 0..999\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 07: Default constructor initializes millisecond within 0..999\033[0m\n");
        }
    }

    /* Test 08: Default constructor initializes doy to current system UTC day of year (0..365) */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.doy() == static_cast<size_t>(before_tm.tm_yday)) ||
                   (d.doy() == static_cast<size_t>(after_tm.tm_yday)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 08: Default constructor initializes doy to current system UTC day of year (0..365)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 08: Default constructor initializes doy to current system UTC day of year (0..365)\033[0m\n");
        }
    }

    /* Test 09: Default constructor initializes dow to current system UTC day of week (0..6) */
    {
        report.total++;
        time_t t_before = ::time(NULL);
        stimela::date d;
        time_t t_after = ::time(NULL);
        struct tm before_tm;
        struct tm after_tm;
        bool ok = (t_before != static_cast<time_t>(-1)) &&
                  (t_after != static_cast<time_t>(-1)) &&
                  (gmtime_r(&t_before, &before_tm) != NULL) &&
                  (gmtime_r(&t_after, &after_tm) != NULL) &&
                  ((d.dow() == static_cast<size_t>(before_tm.tm_wday)) ||
                   (d.dow() == static_cast<size_t>(after_tm.tm_wday)));
        if (ok) {
            report.passed++;
            printf("\033[32mTest 09: Default constructor initializes dow to current system UTC day of week (0..6)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 09: Default constructor initializes dow to current system UTC day of week (0..6)\033[0m\n");
        }
    }

    /* Test 10: Default constructor initializes gmt to current system local-to-UTC offset in minutes */
    {
        report.total++;
        time_t now_sec = ::time(NULL);
        stimela::date d;
        struct tm utc_tm;
        struct tm loc_tm;
        bool ok = false;
        if ((now_sec != static_cast<time_t>(-1)) &&
            (gmtime_r(&now_sec, &utc_tm) != NULL) &&
            (localtime_r(&now_sec, &loc_tm) != NULL)) {
            intmax_t day_diff = static_cast<intmax_t>(loc_tm.tm_yday) - static_cast<intmax_t>(utc_tm.tm_yday);
            if (loc_tm.tm_year > utc_tm.tm_year) {
                day_diff = 1;
            } else if (loc_tm.tm_year < utc_tm.tm_year) {
                day_diff = -1;
            }
            intmax_t expected_gmt = day_diff * 1440 +
                                    (static_cast<intmax_t>(loc_tm.tm_hour) - static_cast<intmax_t>(utc_tm.tm_hour)) * 60 +
                                    (static_cast<intmax_t>(loc_tm.tm_min) - static_cast<intmax_t>(utc_tm.tm_min));
            ok = (d.gmt() == expected_gmt);
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 10: Default constructor initializes gmt to current system local-to-UTC offset in minutes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 10: Default constructor initializes gmt to current system local-to-UTC offset in minutes\033[0m\n");
        }
    }

    /* Test 11: Default constructor timestamp matches current POSIX UTC time */
    {
        report.total++;
        struct timeval before;
        struct timeval after;
        gettimeofday(&before, NULL);
        stimela::date d;
        gettimeofday(&after, NULL);
        size_t min_ms = static_cast<size_t>(before.tv_sec) * 1000ULL;
        size_t max_ms = static_cast<size_t>(after.tv_sec) * 1000ULL + static_cast<size_t>(after.tv_usec / 1000);
        size_t t = d.time();
        bool ok = (t >= min_ms) && (t <= max_ms);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 11: Default constructor timestamp matches current POSIX UTC time\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 11: Default constructor timestamp matches current POSIX UTC time\033[0m\n");
        }
    }

    /* Test 12: Timestamp constructor with 0 sets Unix epoch month (0 = January) */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(0));
        bool ok = (d.month() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 12: Timestamp constructor with 0 sets Unix epoch month (0 = January)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 12: Timestamp constructor with 0 sets Unix epoch month (0 = January)\033[0m\n");
        }
    }

    /* Test 13: Timestamp constructor with 0 sets Unix epoch day (1) */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(0));
        bool ok = (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 13: Timestamp constructor with 0 sets Unix epoch day (1)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 13: Timestamp constructor with 0 sets Unix epoch day (1)\033[0m\n");
        }
    }

    /* Test 14: Timestamp constructor with 0 sets time fields to 00:00:00.000 */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(0));
        bool ok = (d.hour() == 0) && (d.minute() == 0) && (d.second() == 0) && (d.millisecond() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 14: Timestamp constructor with 0 sets time fields to 00:00:00.000\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 14: Timestamp constructor with 0 sets time fields to 00:00:00.000\033[0m\n");
        }
    }

    /* Test 15: Timestamp constructor with 0 sets doy to 0 and dow to 4 (Thursday) */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(0));
        bool ok = (d.doy() == 0) && (d.dow() == 4);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 15: Timestamp constructor with 0 sets doy to 0 and dow to 4 (Thursday)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 15: Timestamp constructor with 0 sets doy to 0 and dow to 4 (Thursday)\033[0m\n");
        }
    }

    /* Test 16: Timestamp constructor sets calendar date for 2024-01-01T00:00:00.000Z */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(1704067200000ULL));
        bool ok = (d.year() == 2024) && (d.month() == 0) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 16: Timestamp constructor sets calendar date for 2024-01-01T00:00:00.000Z\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 16: Timestamp constructor sets calendar date for 2024-01-01T00:00:00.000Z\033[0m\n");
        }
    }

    /* Test 17: Timestamp constructor sets time-of-day for 2024-01-01T12:34:56.789Z */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(1704112496789ULL));
        bool ok = (d.hour() == 12) && (d.minute() == 34) && (d.second() == 56) && (d.millisecond() == 789);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 17: Timestamp constructor sets time-of-day for 2024-01-01T12:34:56.789Z\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 17: Timestamp constructor sets time-of-day for 2024-01-01T12:34:56.789Z\033[0m\n");
        }
    }

    /* Test 18: Timestamp constructor preserves sub-second milliseconds */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(543));
        bool ok = (d.millisecond() == 543) && (d.second() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 18: Timestamp constructor preserves sub-second milliseconds\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 18: Timestamp constructor preserves sub-second milliseconds\033[0m\n");
        }
    }

    /* Test 19: Timestamp constructor handles leap day (2024-02-29 UTC) */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(1709164800000ULL));
        bool ok = (d.year() == 2024) && (d.month() == 1) && (d.day() == 29) && (d.doy() == 59);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 19: Timestamp constructor handles leap day (2024-02-29 UTC)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 19: Timestamp constructor handles leap day (2024-02-29 UTC)\033[0m\n");
        }
    }

    /* Test 20: Timestamp constructor accepts maximum valid timestamp (8640000000000000ULL) */
    {
        report.total++;
        stimela::date d(static_cast<size_t>(8640000000000000ULL));
        bool ok = (d.year() == 275760) && (d.month() == 8) && (d.day() == 13) &&
                  (d.hour() == 0) && (d.minute() == 0) && (d.second() == 0) && (d.millisecond() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 20: Timestamp constructor accepts maximum valid timestamp (8640000000000000ULL)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 20: Timestamp constructor accepts maximum valid timestamp (8640000000000000ULL)\033[0m\n");
        }
    }

    /* Test 21: Timestamp constructor throws stimela::error when exceeding maximum timestamp */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(static_cast<size_t>(8640000000000001ULL));
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 21: Timestamp constructor throws stimela::error when exceeding maximum timestamp\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 21: Timestamp constructor throws stimela::error when exceeding maximum timestamp\033[0m\n");
        }
    }

    /* Test 22: Timestamp constructor round-trips through time() */
    {
        report.total++;
        size_t expected = 1704112496789ULL;
        stimela::date d(expected);
        bool ok = (d.time() == expected);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 22: Timestamp constructor round-trips through time()\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 22: Timestamp constructor round-trips through time()\033[0m\n");
        }
    }

    /* Test 23: 3-arg constructor sets year */
    {
        report.total++;
        stimela::date d(2025, 6, 14);
        bool ok = (d.year() == 2025);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 23: 3-arg constructor sets year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 23: 3-arg constructor sets year\033[0m\n");
        }
    }

    /* Test 24: 3-arg constructor sets 0-indexed month */
    {
        report.total++;
        stimela::date d(2025, 6, 14);
        bool ok = (d.month() == 6);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 24: 3-arg constructor sets 0-indexed month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 24: 3-arg constructor sets 0-indexed month\033[0m\n");
        }
    }

    /* Test 25: 3-arg constructor sets day */
    {
        report.total++;
        stimela::date d(2025, 6, 14);
        bool ok = (d.day() == 14);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 25: 3-arg constructor sets day\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 25: 3-arg constructor sets day\033[0m\n");
        }
    }

    /* Test 26: 3-arg constructor defaults hour, minute, second, millisecond to 0 */
    {
        report.total++;
        stimela::date d(2025, 6, 14);
        bool ok = (d.hour() == 0) && (d.minute() == 0) && (d.second() == 0) && (d.millisecond() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 26: 3-arg constructor defaults hour, minute, second, millisecond to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 26: 3-arg constructor defaults hour, minute, second, millisecond to 0\033[0m\n");
        }
    }

    /* Test 27: 3-arg constructor accepts leap day (2024-02-29) */
    {
        report.total++;
        stimela::date d(2024, 1, 29);
        bool ok = (d.year() == 2024) && (d.month() == 1) && (d.day() == 29);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 27: 3-arg constructor accepts leap day (2024-02-29)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 27: 3-arg constructor accepts leap day (2024-02-29)\033[0m\n");
        }
    }

    /* Test 28: 3-arg constructor accepts century leap year (2000-02-29) */
    {
        report.total++;
        stimela::date d(2000, 1, 29);
        bool ok = (d.year() == 2000) && (d.month() == 1) && (d.day() == 29);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 28: 3-arg constructor accepts century leap year (2000-02-29)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 28: 3-arg constructor accepts century leap year (2000-02-29)\033[0m\n");
        }
    }

    /* Test 29: 3-arg constructor normalizes month 12 to January of next year */
    {
        report.total++;
        stimela::date d(2024, 12, 1);
        bool ok = (d.year() == 2025) && (d.month() == 0) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 29: 3-arg constructor normalizes month 12 to January of next year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 29: 3-arg constructor normalizes month 12 to January of next year\033[0m\n");
        }
    }

    /* Test 30: 3-arg constructor normalizes day 0 to last day of previous month */
    {
        report.total++;
        stimela::date d(2024, 0, 0);
        bool ok = (d.year() == 2023) && (d.month() == 11) && (d.day() == 31);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 30: 3-arg constructor normalizes day 0 to last day of previous month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 30: 3-arg constructor normalizes day 0 to last day of previous month\033[0m\n");
        }
    }

    /* Test 31: 3-arg constructor normalizes Jan 32 to Feb 1 */
    {
        report.total++;
        stimela::date d(2024, 0, 32);
        bool ok = (d.year() == 2024) && (d.month() == 1) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 31: 3-arg constructor normalizes Jan 32 to Feb 1\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 31: 3-arg constructor normalizes Jan 32 to Feb 1\033[0m\n");
        }
    }

    /* Test 32: 3-arg constructor normalizes Feb 29 in non-leap year (2023) to Mar 1 */
    {
        report.total++;
        stimela::date d(2023, 1, 29);
        bool ok = (d.year() == 2023) && (d.month() == 2) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 32: 3-arg constructor normalizes Feb 29 in non-leap year (2023) to Mar 1\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 32: 3-arg constructor normalizes Feb 29 in non-leap year (2023) to Mar 1\033[0m\n");
        }
    }

    /* Test 33: 3-arg constructor normalizes Feb 29 in non-leap century year (2100) to Mar 1 */
    {
        report.total++;
        stimela::date d(2100, 1, 29);
        bool ok = (d.year() == 2100) && (d.month() == 2) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 33: 3-arg constructor normalizes Feb 29 in non-leap century year (2100) to Mar 1\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 33: 3-arg constructor normalizes Feb 29 in non-leap century year (2100) to Mar 1\033[0m\n");
        }
    }

    /* Test 34: 3-arg constructor normalizes April 31 to May 1 */
    {
        report.total++;
        stimela::date d(2024, 3, 31);
        bool ok = (d.year() == 2024) && (d.month() == 4) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 34: 3-arg constructor normalizes April 31 to May 1\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 34: 3-arg constructor normalizes April 31 to May 1\033[0m\n");
        }
    }

    /* Test 35: 3-arg constructor throws stimela::error for date before Unix epoch (1969-12-31) */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(1969, 11, 31);
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 35: 3-arg constructor throws stimela::error for date before Unix epoch (1969-12-31)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 35: 3-arg constructor throws stimela::error for date before Unix epoch (1969-12-31)\033[0m\n");
        }
    }

    /* Test 36: 3-arg constructor throws stimela::error for 1970-01-00 (normalizes before epoch) */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(1970, 0, 0);
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 36: 3-arg constructor throws stimela::error for 1970-01-00 (normalizes before epoch)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 36: 3-arg constructor throws stimela::error for 1970-01-00 (normalizes before epoch)\033[0m\n");
        }
    }

    /* Test 37: 3-arg constructor throws stimela::error when year exceeds 275760 */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(275761, 0, 1);
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 37: 3-arg constructor throws stimela::error when year exceeds 275760\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 37: 3-arg constructor throws stimela::error when year exceeds 275760\033[0m\n");
        }
    }

    /* Test 38: 7-arg constructor sets year, month, and day */
    {
        report.total++;
        stimela::date d(2026, 11, 19, 20, 51, 30, 125);
        bool ok = (d.year() == 2026) && (d.month() == 11) && (d.day() == 19);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 38: 7-arg constructor sets year, month, and day\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 38: 7-arg constructor sets year, month, and day\033[0m\n");
        }
    }

    /* Test 39: 7-arg constructor sets hour */
    {
        report.total++;
        stimela::date d(2026, 11, 19, 20, 51, 30, 125);
        bool ok = (d.hour() == 20);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 39: 7-arg constructor sets hour\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 39: 7-arg constructor sets hour\033[0m\n");
        }
    }

    /* Test 40: 7-arg constructor sets minute */
    {
        report.total++;
        stimela::date d(2026, 11, 19, 20, 51, 30, 125);
        bool ok = (d.minute() == 51);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 40: 7-arg constructor sets minute\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 40: 7-arg constructor sets minute\033[0m\n");
        }
    }

    /* Test 41: 7-arg constructor sets second */
    {
        report.total++;
        stimela::date d(2026, 11, 19, 20, 51, 30, 125);
        bool ok = (d.second() == 30);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 41: 7-arg constructor sets second\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 41: 7-arg constructor sets second\033[0m\n");
        }
    }

    /* Test 42: 7-arg constructor sets millisecond */
    {
        report.total++;
        stimela::date d(2026, 11, 19, 20, 51, 30, 125);
        bool ok = (d.millisecond() == 125);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 42: 7-arg constructor sets millisecond\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 42: 7-arg constructor sets millisecond\033[0m\n");
        }
    }

    /* Test 43: 7-arg constructor accepts maximum time-of-day (23:59:59.999) */
    {
        report.total++;
        stimela::date d(2024, 11, 31, 23, 59, 59, 999);
        bool ok = (d.hour() == 23) && (d.minute() == 59) && (d.second() == 59) && (d.millisecond() == 999);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 43: 7-arg constructor accepts maximum time-of-day (23:59:59.999)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 43: 7-arg constructor accepts maximum time-of-day (23:59:59.999)\033[0m\n");
        }
    }

    /* Test 44: 7-arg constructor carries excess milliseconds into seconds */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 1500);
        bool ok = (d.second() == 1) && (d.millisecond() == 500);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 44: 7-arg constructor carries excess milliseconds into seconds\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 44: 7-arg constructor carries excess milliseconds into seconds\033[0m\n");
        }
    }

    /* Test 45: 7-arg constructor carries excess seconds into minutes */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 75, 0);
        bool ok = (d.minute() == 1) && (d.second() == 15);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 45: 7-arg constructor carries excess seconds into minutes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 45: 7-arg constructor carries excess seconds into minutes\033[0m\n");
        }
    }

    /* Test 46: 7-arg constructor carries excess minutes into hours */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 90, 0, 0);
        bool ok = (d.hour() == 1) && (d.minute() == 30);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 46: 7-arg constructor carries excess minutes into hours\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 46: 7-arg constructor carries excess minutes into hours\033[0m\n");
        }
    }

    /* Test 47: 7-arg constructor carries excess hours into days */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 26, 0, 0, 0);
        bool ok = (d.day() == 2) && (d.hour() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 47: 7-arg constructor carries excess hours into days\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 47: 7-arg constructor carries excess hours into days\033[0m\n");
        }
    }

    /* Test 48: 7-arg constructor cascades millisecond carry across year boundary */
    {
        report.total++;
        stimela::date d(2023, 11, 31, 23, 59, 59, 1000);
        bool ok = (d.year() == 2024) && (d.month() == 0) && (d.day() == 1) &&
                  (d.hour() == 0) && (d.minute() == 0) && (d.second() == 0) && (d.millisecond() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 48: 7-arg constructor cascades millisecond carry across year boundary\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 48: 7-arg constructor cascades millisecond carry across year boundary\033[0m\n");
        }
    }

    /* Test 49: 7-arg constructor accepts exact max date (275760-09-13T00:00:00.000Z) */
    {
        report.total++;
        stimela::date d(275760, 8, 13, 0, 0, 0, 0);
        bool ok = (d.time() == 8640000000000000ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 49: 7-arg constructor accepts exact max date (275760-09-13T00:00:00.000Z)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 49: 7-arg constructor accepts exact max date (275760-09-13T00:00:00.000Z)\033[0m\n");
        }
    }

    /* Test 50: 7-arg constructor throws stimela::error 1 ms past max date */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(275760, 8, 13, 0, 0, 0, 1);
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 50: 7-arg constructor throws stimela::error 1 ms past max date\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 50: 7-arg constructor throws stimela::error 1 ms past max date\033[0m\n");
        }
    }

    /* Test 51: 7-arg constructor throws stimela::error on day > 100719529ULL */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(1970, 0, 100719530ULL, 0, 0, 0, 0);
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 51: 7-arg constructor throws stimela::error on day > 100719529ULL\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 51: 7-arg constructor throws stimela::error on day > 100719529ULL\033[0m\n");
        }
    }

    /* Test 52: 7-arg constructor throws stimela::error on size_t carry overflow */
    {
        report.total++;
        bool ok = false;
        try {
            stimela::date d(2024, 0, 1, 0, 0, SIZE_MAX, 1000);
            (void)d;
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 52: 7-arg constructor throws stimela::error on size_t carry overflow\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 52: 7-arg constructor throws stimela::error on size_t carry overflow\033[0m\n");
        }
    }

    /* Test 53: Copy constructor copies calendar fields (year, month, day) */
    {
        report.total++;
        stimela::date original(2024, 5, 15, 10, 20, 30, 400);
        stimela::date copy(original);
        bool ok = (copy.year() == 2024) && (copy.month() == 5) && (copy.day() == 15);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 53: Copy constructor copies calendar fields (year, month, day)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 53: Copy constructor copies calendar fields (year, month, day)\033[0m\n");
        }
    }

    /* Test 54: Copy constructor copies time fields (hour, minute, second, millisecond) */
    {
        report.total++;
        stimela::date original(2024, 5, 15, 10, 20, 30, 400);
        stimela::date copy(original);
        bool ok = (copy.hour() == 10) && (copy.minute() == 20) && (copy.second() == 30) && (copy.millisecond() == 400);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 54: Copy constructor copies time fields (hour, minute, second, millisecond)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 54: Copy constructor copies time fields (hour, minute, second, millisecond)\033[0m\n");
        }
    }

    /* Test 55: Copy constructor copies derived fields (doy, dow, gmt) */
    {
        report.total++;
        stimela::date original(2024, 5, 15, 10, 20, 30, 400);
        stimela::date copy(original);
        bool ok = (copy.doy() == original.doy()) && (copy.dow() == original.dow()) && (copy.gmt() == original.gmt());
        if (ok) {
            report.passed++;
            printf("\033[32mTest 55: Copy constructor copies derived fields (doy, dow, gmt)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 55: Copy constructor copies derived fields (doy, dow, gmt)\033[0m\n");
        }
    }

    /* Test 56: Copy constructor creates independent copy */
    {
        report.total++;
        stimela::date original(2024, 5, 15, 10, 20, 30, 400);
        stimela::date copy(original);
        original.year(2030);
        bool ok = (original.year() == 2030) && (copy.year() == 2024);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 56: Copy constructor creates independent copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 56: Copy constructor creates independent copy\033[0m\n");
        }
    }

    /* Test 57: Move constructor transfers calendar and time fields */
    {
        report.total++;
        stimela::date source(2024, 7, 22, 14, 15, 16, 170);
        stimela::date dest(static_cast<stimela::date&&>(source));
        bool ok = (dest.year() == 2024) && (dest.month() == 7) && (dest.day() == 22) &&
                  (dest.hour() == 14) && (dest.minute() == 15) && (dest.second() == 16) &&
                  (dest.millisecond() == 170);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 57: Move constructor transfers calendar and time fields\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 57: Move constructor transfers calendar and time fields\033[0m\n");
        }
    }

    /* Test 58: Move constructor transfers derived fields (doy, dow, gmt) */
    {
        report.total++;
        stimela::date source(2024, 7, 22, 14, 15, 16, 170);
        size_t expected_doy = source.doy();
        size_t expected_dow = source.dow();
        intmax_t expected_gmt = source.gmt();
        stimela::date dest(static_cast<stimela::date&&>(source));
        bool ok = (dest.doy() == expected_doy) && (dest.dow() == expected_dow) && (dest.gmt() == expected_gmt);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 58: Move constructor transfers derived fields (doy, dow, gmt)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 58: Move constructor transfers derived fields (doy, dow, gmt)\033[0m\n");
        }
    }

    /* Test 59: Move constructor resets source to current system time */
    {
        report.total++;
        stimela::date source(1970, 0, 1, 0, 0, 0, 0);
        struct timeval before;
        struct timeval after;
        gettimeofday(&before, NULL);
        stimela::date dest(static_cast<stimela::date&&>(source));
        gettimeofday(&after, NULL);
        (void)dest;
        size_t min_ms = static_cast<size_t>(before.tv_sec) * 1000ULL;
        size_t max_ms = static_cast<size_t>(after.tv_sec) * 1000ULL + static_cast<size_t>(after.tv_usec / 1000);
        size_t t = source.time();
        bool ok = (t >= min_ms) && (t <= max_ms);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 59: Move constructor resets source to current system UTC date and time\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 59: Move constructor resets source to current system UTC date and time\033[0m\n");
        }
    }

    /* Test 60: Destructor executes cleanly on scope exit */
    {
        report.total++;
        {
            stimela::date temp(2024, 2, 10, 9, 30, 0, 0);
            (void)temp;
        }
        bool ok = true;
        if (ok) {
            report.passed++;
            printf("\033[32mTest 60: Destructor executes cleanly on scope exit\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 60: Destructor executes cleanly on scope exit\033[0m\n");
        }
    }

    /* Test 61: year() getter returns configured year */
    {
        report.total++;
        stimela::date d(1999, 11, 31);
        bool ok = (d.year() == 1999);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 61: year() getter returns configured year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 61: year() getter returns configured year\033[0m\n");
        }
    }

    /* Test 62: year(size_t) setter updates year */
    {
        report.total++;
        stimela::date d(2020, 4, 10);
        d.year(2028);
        bool ok = (d.year() == 2028);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 62: year(size_t) setter updates year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 62: year(size_t) setter updates year\033[0m\n");
        }
    }

    /* Test 63: year(size_t) setter preserves month, day, and time fields */
    {
        report.total++;
        stimela::date d(2020, 4, 10, 8, 9, 10, 11);
        d.year(2025);
        bool ok = (d.month() == 4) && (d.day() == 10) && (d.hour() == 8) &&
                  (d.minute() == 9) && (d.second() == 10) && (d.millisecond() == 11);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 63: year(size_t) setter preserves month, day, and time fields\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 63: year(size_t) setter preserves month, day, and time fields\033[0m\n");
        }
    }

    /* Test 64: year(size_t) setter updates dow accordingly */
    {
        report.total++;
        stimela::date d(2023, 0, 1); /* 2023-01-01: Sunday (0) */
        d.year(2024);                /* 2024-01-01: Monday (1) */
        bool ok = (d.dow() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 64: year(size_t) setter updates dow accordingly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 64: year(size_t) setter updates dow accordingly\033[0m\n");
        }
    }

    /* Test 65: year(size_t) setter updates doy across non-leap to leap year */
    {
        report.total++;
        stimela::date d(2023, 2, 1); /* 2023-03-01: doy = 59 */
        d.year(2024);                /* 2024-03-01: doy = 60 */
        bool ok = (d.doy() == 60);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 65: year(size_t) setter updates doy across non-leap to leap year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 65: year(size_t) setter updates doy across non-leap to leap year\033[0m\n");
        }
    }

    /* Test 66: year(size_t) setter normalizes Feb 29 to Mar 1 when moving to non-leap year */
    {
        report.total++;
        stimela::date d(2024, 1, 29);
        d.year(2023);
        bool ok = (d.year() == 2023) && (d.month() == 2) && (d.day() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 66: year(size_t) setter normalizes Feb 29 to Mar 1 when moving to non-leap year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 66: year(size_t) setter normalizes Feb 29 to Mar 1 when moving to non-leap year\033[0m\n");
        }
    }

    /* Test 67: year(size_t) setter updates time() timestamp */
    {
        report.total++;
        stimela::date d(2023, 0, 1);
        size_t before = d.time();
        d.year(2024);
        bool ok = (d.time() == before + 365ULL * 86400ULL * 1000ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 67: year(size_t) setter updates time() timestamp\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 67: year(size_t) setter updates time() timestamp\033[0m\n");
        }
    }

    /* Test 68: year(size_t) setter throws stimela::error for year before 1970 */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        bool ok = false;
        try {
            d.year(1969);
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 68: year(size_t) setter throws stimela::error for year before 1970\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 68: year(size_t) setter throws stimela::error for year before 1970\033[0m\n");
        }
    }

    /* Test 69: year(size_t) setter throws stimela::error for year > 275760 */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        bool ok = false;
        try {
            d.year(275761);
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 69: year(size_t) setter throws stimela::error for year > 275760\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 69: year(size_t) setter throws stimela::error for year > 275760\033[0m\n");
        }
    }

    /* Test 70: month() getter returns configured 0-indexed month */
    {
        report.total++;
        stimela::date d(2024, 10, 5);
        bool ok = (d.month() == 10);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 70: month() getter returns configured 0-indexed month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 70: month() getter returns configured 0-indexed month\033[0m\n");
        }
    }

    /* Test 71: month(size_t) setter updates month */
    {
        report.total++;
        stimela::date d(2024, 0, 15);
        d.month(8);
        bool ok = (d.month() == 8);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 71: month(size_t) setter updates month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 71: month(size_t) setter updates month\033[0m\n");
        }
    }

    /* Test 72: month(size_t) setter updates doy accordingly */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        d.month(1);
        bool ok = (d.doy() == 31);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 72: month(size_t) setter updates doy accordingly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 72: month(size_t) setter updates doy accordingly\033[0m\n");
        }
    }

    /* Test 73: month(size_t) setter updates dow accordingly */
    {
        report.total++;
        stimela::date d(2024, 0, 1); /* 2024-01-01: Monday (1) */
        d.month(1);                  /* 2024-02-01: Thursday (4) */
        bool ok = (d.dow() == 4);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 73: month(size_t) setter updates dow accordingly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 73: month(size_t) setter updates dow accordingly\033[0m\n");
        }
    }

    /* Test 74: month(size_t) setter carries excess months into years */
    {
        report.total++;
        stimela::date d(2024, 0, 10);
        d.month(14); /* +1 year, month 2 (March) */
        bool ok = (d.year() == 2025) && (d.month() == 2) && (d.day() == 10);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 74: month(size_t) setter carries excess months into years\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 74: month(size_t) setter carries excess months into years\033[0m\n");
        }
    }

    /* Test 75: month(size_t) setter normalizes day overflow (Jan 31 -> Feb 31 -> Mar 2 in leap year) */
    {
        report.total++;
        stimela::date d(2024, 0, 31);
        d.month(1);
        bool ok = (d.year() == 2024) && (d.month() == 2) && (d.day() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 75: month(size_t) setter normalizes day overflow (Jan 31 -> Feb 31 -> Mar 2 in leap year)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 75: month(size_t) setter normalizes day overflow (Jan 31 -> Feb 31 -> Mar 2 in leap year)\033[0m\n");
        }
    }

    /* Test 76: day() getter returns configured day */
    {
        report.total++;
        stimela::date d(2024, 2, 27);
        bool ok = (d.day() == 27);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 76: day() getter returns configured day\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 76: day() getter returns configured day\033[0m\n");
        }
    }

    /* Test 77: day(size_t) setter updates day */
    {
        report.total++;
        stimela::date d(2024, 2, 1);
        d.day(25);
        bool ok = (d.day() == 25);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 77: day(size_t) setter updates day\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 77: day(size_t) setter updates day\033[0m\n");
        }
    }

    /* Test 78: day(size_t) setter accepts 29 in Feb of leap year */
    {
        report.total++;
        stimela::date d(2024, 1, 1);
        d.day(29);
        bool ok = (d.month() == 1) && (d.day() == 29);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 78: day(size_t) setter accepts 29 in Feb of leap year\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 78: day(size_t) setter accepts 29 in Feb of leap year\033[0m\n");
        }
    }

    /* Test 79: day(size_t) setter updates doy accordingly */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        d.day(11);
        bool ok = (d.doy() == 10);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 79: day(size_t) setter updates doy accordingly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 79: day(size_t) setter updates doy accordingly\033[0m\n");
        }
    }

    /* Test 80: day(size_t) setter updates dow accordingly */
    {
        report.total++;
        stimela::date d(2024, 0, 1); /* 2024-01-01: Monday (1) */
        d.day(6);                    /* 2024-01-06: Saturday (6) */
        bool ok = (d.dow() == 6);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 80: day(size_t) setter updates dow accordingly\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 80: day(size_t) setter updates dow accordingly\033[0m\n");
        }
    }

    /* Test 81: day(size_t) setter normalizes day 0 to last day of previous month */
    {
        report.total++;
        stimela::date d(2024, 2, 10); /* March 2024 */
        d.day(0);                     /* Feb 29, 2024 (leap year) */
        bool ok = (d.year() == 2024) && (d.month() == 1) && (d.day() == 29);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 81: day(size_t) setter normalizes day 0 to last day of previous month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 81: day(size_t) setter normalizes day 0 to last day of previous month\033[0m\n");
        }
    }

    /* Test 82: day(size_t) setter carries excess days into next month */
    {
        report.total++;
        stimela::date d(2024, 3, 10); /* April (30 days) */
        d.day(32);                    /* May 2 */
        bool ok = (d.year() == 2024) && (d.month() == 4) && (d.day() == 2);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 82: day(size_t) setter carries excess days into next month\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 82: day(size_t) setter carries excess days into next month\033[0m\n");
        }
    }

    /* Test 83: day(size_t) setter throws stimela::error when day 0 precedes Unix epoch */
    {
        report.total++;
        stimela::date d(1970, 0, 1);
        bool ok = false;
        try {
            d.day(0);
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 83: day(size_t) setter throws stimela::error when day 0 precedes Unix epoch\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 83: day(size_t) setter throws stimela::error when day 0 precedes Unix epoch\033[0m\n");
        }
    }

    /* Test 84: hour() getter returns configured hour */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 17, 0, 0, 0);
        bool ok = (d.hour() == 17);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 84: hour() getter returns configured hour\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 84: hour() getter returns configured hour\033[0m\n");
        }
    }

    /* Test 85: hour(size_t) setter updates hour to 0 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 15, 0, 0, 0);
        d.hour(0);
        bool ok = (d.hour() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 85: hour(size_t) setter updates hour to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 85: hour(size_t) setter updates hour to 0\033[0m\n");
        }
    }

    /* Test 86: hour(size_t) setter updates hour to 23 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        d.hour(23);
        bool ok = (d.hour() == 23);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 86: hour(size_t) setter updates hour to 23\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 86: hour(size_t) setter updates hour to 23\033[0m\n");
        }
    }

    /* Test 87: hour(size_t) setter updates time() by 3600000 ms per hour */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        size_t before = d.time();
        d.hour(3);
        bool ok = (d.time() == before + 3ULL * 3600000ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 87: hour(size_t) setter updates time() by 3600000 ms per hour\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 87: hour(size_t) setter updates time() by 3600000 ms per hour\033[0m\n");
        }
    }

    /* Test 88: hour(size_t) setter carries excess hours into days */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        d.hour(25);
        bool ok = (d.day() == 2) && (d.hour() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 88: hour(size_t) setter carries excess hours into days\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 88: hour(size_t) setter carries excess hours into days\033[0m\n");
        }
    }

    /* Test 89: minute() getter returns configured minute */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 42, 0, 0);
        bool ok = (d.minute() == 42);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 89: minute() getter returns configured minute\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 89: minute() getter returns configured minute\033[0m\n");
        }
    }

    /* Test 90: minute(size_t) setter updates minute to 0 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 30, 0, 0);
        d.minute(0);
        bool ok = (d.minute() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 90: minute(size_t) setter updates minute to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 90: minute(size_t) setter updates minute to 0\033[0m\n");
        }
    }

    /* Test 91: minute(size_t) setter updates minute to 59 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        d.minute(59);
        bool ok = (d.minute() == 59);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 91: minute(size_t) setter updates minute to 59\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 91: minute(size_t) setter updates minute to 59\033[0m\n");
        }
    }

    /* Test 92: minute(size_t) setter updates time() by 60000 ms per minute */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        size_t before = d.time();
        d.minute(5);
        bool ok = (d.time() == before + 5ULL * 60000ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 92: minute(size_t) setter updates time() by 60000 ms per minute\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 92: minute(size_t) setter updates time() by 60000 ms per minute\033[0m\n");
        }
    }

    /* Test 93: minute(size_t) setter carries excess minutes into hours */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 2, 0, 0, 0);
        d.minute(125);
        bool ok = (d.hour() == 4) && (d.minute() == 5);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 93: minute(size_t) setter carries excess minutes into hours\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 93: minute(size_t) setter carries excess minutes into hours\033[0m\n");
        }
    }

    /* Test 94: second() getter returns configured second */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 37, 0);
        bool ok = (d.second() == 37);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 94: second() getter returns configured second\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 94: second() getter returns configured second\033[0m\n");
        }
    }

    /* Test 95: second(size_t) setter updates second to 0 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 25, 0);
        d.second(0);
        bool ok = (d.second() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 95: second(size_t) setter updates second to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 95: second(size_t) setter updates second to 0\033[0m\n");
        }
    }

    /* Test 96: second(size_t) setter updates second to 59 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        d.second(59);
        bool ok = (d.second() == 59);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 96: second(size_t) setter updates second to 59\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 96: second(size_t) setter updates second to 59\033[0m\n");
        }
    }

    /* Test 97: second(size_t) setter updates time() by 1000 ms per second */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        size_t before = d.time();
        d.second(12);
        bool ok = (d.time() == before + 12ULL * 1000ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 97: second(size_t) setter updates time() by 1000 ms per second\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 97: second(size_t) setter updates time() by 1000 ms per second\033[0m\n");
        }
    }

    /* Test 98: second(size_t) setter carries excess seconds into minutes */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 1, 0, 0);
        d.second(130);
        bool ok = (d.minute() == 3) && (d.second() == 10);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 98: second(size_t) setter carries excess seconds into minutes\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 98: second(size_t) setter carries excess seconds into minutes\033[0m\n");
        }
    }

    /* Test 99: millisecond() getter returns configured millisecond */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 654);
        bool ok = (d.millisecond() == 654);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 99: millisecond() getter returns configured millisecond\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 99: millisecond() getter returns configured millisecond\033[0m\n");
        }
    }

    /* Test 100: millisecond(size_t) setter updates millisecond to 0 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 500);
        d.millisecond(0);
        bool ok = (d.millisecond() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 100: millisecond(size_t) setter updates millisecond to 0\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 100: millisecond(size_t) setter updates millisecond to 0\033[0m\n");
        }
    }

    /* Test 101: millisecond(size_t) setter updates millisecond to 999 */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        d.millisecond(999);
        bool ok = (d.millisecond() == 999);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 101: millisecond(size_t) setter updates millisecond to 999\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 101: millisecond(size_t) setter updates millisecond to 999\033[0m\n");
        }
    }

    /* Test 102: millisecond(size_t) setter updates time() by exact millisecond delta */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        size_t before = d.time();
        d.millisecond(321);
        bool ok = (d.time() == before + 321ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 102: millisecond(size_t) setter updates time() by exact millisecond delta\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 102: millisecond(size_t) setter updates time() by exact millisecond delta\033[0m\n");
        }
    }

    /* Test 103: millisecond(size_t) setter carries excess milliseconds into seconds */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 5, 0);
        d.millisecond(2345);
        bool ok = (d.second() == 7) && (d.millisecond() == 345);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 103: millisecond(size_t) setter carries excess milliseconds into seconds\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 103: millisecond(size_t) setter carries excess milliseconds into seconds\033[0m\n");
        }
    }

    /* Test 104: time() getter returns 0 for Unix epoch (1970-01-01T00:00:00.000Z) */
    {
        report.total++;
        stimela::date d(1970, 0, 1, 0, 0, 0, 0);
        bool ok = (d.time() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 104: time() getter returns 0 for Unix epoch (1970-01-01T00:00:00.000Z)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 104: time() getter returns 0 for Unix epoch (1970-01-01T00:00:00.000Z)\033[0m\n");
        }
    }

    /* Test 105: time() getter returns 1704067200000ULL for 2024-01-01T00:00:00.000Z */
    {
        report.total++;
        stimela::date d(2024, 0, 1, 0, 0, 0, 0);
        bool ok = (d.time() == 1704067200000ULL);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 105: time() getter returns 1704067200000ULL for 2024-01-01T00:00:00.000Z\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 105: time() getter returns 1704067200000ULL for 2024-01-01T00:00:00.000Z\033[0m\n");
        }
    }

    /* Test 106: time() getter increases monotonically for later dates */
    {
        report.total++;
        stimela::date earlier(2024, 0, 1, 12, 0, 0, 0);
        stimela::date later(2024, 0, 1, 12, 0, 0, 1);
        bool ok = (later.time() == earlier.time() + 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 106: time() getter increases monotonically for later dates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 106: time() getter increases monotonically for later dates\033[0m\n");
        }
    }

    /* Test 107: time(size_t) setter updates year, month, and day from timestamp */
    {
        report.total++;
        stimela::date d(1970, 0, 1);
        d.time(1709164800000ULL); /* 2024-02-29T00:00:00.000Z */
        bool ok = (d.year() == 2024) && (d.month() == 1) && (d.day() == 29);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 107: time(size_t) setter updates year, month, and day from timestamp\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 107: time(size_t) setter updates year, month, and day from timestamp\033[0m\n");
        }
    }

    /* Test 108: time(size_t) setter updates hour, minute, second, and millisecond */
    {
        report.total++;
        stimela::date d(1970, 0, 1);
        d.time(1704112496789ULL); /* 2024-01-01T12:34:56.789Z */
        bool ok = (d.hour() == 12) && (d.minute() == 34) && (d.second() == 56) && (d.millisecond() == 789);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 108: time(size_t) setter updates hour, minute, second, and millisecond\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 108: time(size_t) setter updates hour, minute, second, and millisecond\033[0m\n");
        }
    }

    /* Test 109: time(size_t) setter updates doy and dow */
    {
        report.total++;
        stimela::date d(1970, 0, 1);
        d.time(1704067200000ULL); /* 2024-01-01: Monday (1), doy = 0 */
        bool ok = (d.dow() == 1) && (d.doy() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 109: time(size_t) setter updates doy and dow\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 109: time(size_t) setter updates doy and dow\033[0m\n");
        }
    }

    /* Test 110: time(size_t) setter with 0 resets to Unix epoch */
    {
        report.total++;
        stimela::date d(2024, 5, 15, 10, 20, 30, 400);
        d.time(0);
        bool ok = (d.year() == 1970) && (d.month() == 0) && (d.day() == 1) &&
                  (d.hour() == 0) && (d.minute() == 0) && (d.second() == 0) && (d.millisecond() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 110: time(size_t) setter with 0 resets to Unix epoch\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 110: time(size_t) setter with 0 resets to Unix epoch\033[0m\n");
        }
    }

    /* Test 111: time(size_t) setter throws stimela::error when exceeding 8640000000000000ULL */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        bool ok = false;
        try {
            d.time(8640000000000001ULL);
        } catch (const stimela::error&) {
            ok = true;
        }
        if (ok) {
            report.passed++;
            printf("\033[32mTest 111: time(size_t) setter throws stimela::error when exceeding 8640000000000000ULL\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 111: time(size_t) setter throws stimela::error when exceeding 8640000000000000ULL\033[0m\n");
        }
    }

    /* Test 112: doy() returns 0 on January 1st */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        bool ok = (d.doy() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 112: doy() returns 0 on January 1st\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 112: doy() returns 0 on January 1st\033[0m\n");
        }
    }

    /* Test 113: doy() returns 31 on February 1st */
    {
        report.total++;
        stimela::date d(2024, 1, 1);
        bool ok = (d.doy() == 31);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 113: doy() returns 31 on February 1st\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 113: doy() returns 31 on February 1st\033[0m\n");
        }
    }

    /* Test 114: doy() returns 59 on March 1st in non-leap year (2023) */
    {
        report.total++;
        stimela::date d(2023, 2, 1);
        bool ok = (d.doy() == 59);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 114: doy() returns 59 on March 1st in non-leap year (2023)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 114: doy() returns 59 on March 1st in non-leap year (2023)\033[0m\n");
        }
    }

    /* Test 115: doy() returns 60 on March 1st in leap year (2024) */
    {
        report.total++;
        stimela::date d(2024, 2, 1);
        bool ok = (d.doy() == 60);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 115: doy() returns 60 on March 1st in leap year (2024)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 115: doy() returns 60 on March 1st in leap year (2024)\033[0m\n");
        }
    }

    /* Test 116: doy() returns 364 on December 31st in non-leap year (2023) */
    {
        report.total++;
        stimela::date d(2023, 11, 31);
        bool ok = (d.doy() == 364);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 116: doy() returns 364 on December 31st in non-leap year (2023)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 116: doy() returns 364 on December 31st in non-leap year (2023)\033[0m\n");
        }
    }

    /* Test 117: doy() returns 365 on December 31st in leap year (2024) */
    {
        report.total++;
        stimela::date d(2024, 11, 31);
        bool ok = (d.doy() == 365);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 117: doy() returns 365 on December 31st in leap year (2024)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 117: doy() returns 365 on December 31st in leap year (2024)\033[0m\n");
        }
    }

    /* Test 118: dow() returns 4 (Thursday) for Unix epoch 1970-01-01 */
    {
        report.total++;
        stimela::date d(1970, 0, 1);
        bool ok = (d.dow() == 4);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 118: dow() returns 4 (Thursday) for Unix epoch 1970-01-01\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 118: dow() returns 4 (Thursday) for Unix epoch 1970-01-01\033[0m\n");
        }
    }

    /* Test 119: dow() returns 0 (Sunday) for 2024-01-07 */
    {
        report.total++;
        stimela::date d(2024, 0, 7);
        bool ok = (d.dow() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 119: dow() returns 0 (Sunday) for 2024-01-07\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 119: dow() returns 0 (Sunday) for 2024-01-07\033[0m\n");
        }
    }

    /* Test 120: dow() returns 1 (Monday) for 2024-01-01 */
    {
        report.total++;
        stimela::date d(2024, 0, 1);
        bool ok = (d.dow() == 1);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 120: dow() returns 1 (Monday) for 2024-01-01\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 120: dow() returns 1 (Monday) for 2024-01-01\033[0m\n");
        }
    }

    /* Test 121: dow() returns 6 (Saturday) for 2024-01-06 */
    {
        report.total++;
        stimela::date d(2024, 0, 6);
        bool ok = (d.dow() == 6);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 121: dow() returns 6 (Saturday) for 2024-01-06\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 121: dow() returns 6 (Saturday) for 2024-01-06\033[0m\n");
        }
    }

    /* Test 122: dow() advances by 1 on consecutive days */
    {
        report.total++;
        stimela::date d1(2024, 4, 14);
        stimela::date d2(2024, 4, 15);
        bool ok = (d2.dow() == (d1.dow() + 1) % 7);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 122: dow() advances by 1 on consecutive days\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 122: dow() advances by 1 on consecutive days\033[0m\n");
        }
    }

    /* Test 123: gmt() returns 0 minutes when TZ is UTC */
    {
        report.total++;
        setenv("TZ", "UTC", 1);
        tzset();
        stimela::date d(2024, 0, 1);
        bool ok = (d.gmt() == 0);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 123: gmt() returns 0 minutes when TZ is UTC\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 123: gmt() returns 0 minutes when TZ is UTC\033[0m\n");
        }
    }

    /* Test 124: gmt() returns +120 minutes when TZ is UTC-2 (east of UTC) */
    {
        report.total++;
        setenv("TZ", "UTC-2", 1);
        tzset();
        stimela::date d(2024, 0, 1);
        bool ok = (d.gmt() == 120);
        setenv("TZ", "UTC", 1);
        tzset();
        if (ok) {
            report.passed++;
            printf("\033[32mTest 124: gmt() returns +120 minutes when TZ is UTC-2 (east of UTC)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 124: gmt() returns +120 minutes when TZ is UTC-2 (east of UTC)\033[0m\n");
        }
    }

    /* Test 125: gmt() returns -300 minutes when TZ is UTC+5 (west of UTC) */
    {
        report.total++;
        setenv("TZ", "UTC+5", 1);
        tzset();
        stimela::date d(2024, 0, 1);
        bool ok = (d.gmt() == -300);
        setenv("TZ", "UTC", 1);
        tzset();
        if (ok) {
            report.passed++;
            printf("\033[32mTest 125: gmt() returns -300 minutes when TZ is UTC+5 (west of UTC)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 125: gmt() returns -300 minutes when TZ is UTC+5 (west of UTC)\033[0m\n");
        }
    }

    /* Test 126: Copy assignment copies all calendar and time fields */
    {
        report.total++;
        stimela::date a(2024, 8, 18, 11, 22, 33, 444);
        stimela::date b(2000, 0, 1, 0, 0, 0, 0);
        b = a;
        bool ok = (b.year() == 2024) && (b.month() == 8) && (b.day() == 18) &&
                  (b.hour() == 11) && (b.minute() == 22) && (b.second() == 33) &&
                  (b.millisecond() == 444);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 126: Copy assignment copies all calendar and time fields\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 126: Copy assignment copies all calendar and time fields\033[0m\n");
        }
    }

    /* Test 127: Copy assignment copies derived fields (doy, dow, gmt) */
    {
        report.total++;
        stimela::date a(2024, 8, 18, 11, 22, 33, 444);
        stimela::date b(2000, 0, 1);
        b = a;
        bool ok = (b.doy() == a.doy()) && (b.dow() == a.dow()) && (b.gmt() == a.gmt());
        if (ok) {
            report.passed++;
            printf("\033[32mTest 127: Copy assignment copies derived fields (doy, dow, gmt)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 127: Copy assignment copies derived fields (doy, dow, gmt)\033[0m\n");
        }
    }

    /* Test 128: Copy assignment returns reference to *this */
    {
        report.total++;
        stimela::date a(2024, 8, 18);
        stimela::date b(2000, 0, 1);
        stimela::date* ref = &(b = a);
        bool ok = (ref == &b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 128: Copy assignment returns reference to *this\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 128: Copy assignment returns reference to *this\033[0m\n");
        }
    }

    /* Test 129: Copy assignment handles self-assignment safely */
    {
        report.total++;
        stimela::date a(2024, 8, 18, 11, 22, 33, 444);
        stimela::date* alias = &a;
        a = *alias;
        bool ok = (a.year() == 2024) && (a.month() == 8) && (a.day() == 18) && (a.millisecond() == 444);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 129: Copy assignment handles self-assignment safely\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 129: Copy assignment handles self-assignment safely\033[0m\n");
        }
    }

    /* Test 130: Copy assignment produces independent copy */
    {
        report.total++;
        stimela::date a(2024, 8, 18);
        stimela::date b(2000, 0, 1);
        b = a;
        a.year(2035);
        bool ok = (a.year() == 2035) && (b.year() == 2024);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 130: Copy assignment produces independent copy\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 130: Copy assignment produces independent copy\033[0m\n");
        }
    }

    /* Test 131: Move assignment transfers all calendar and time fields */
    {
        report.total++;
        stimela::date a(2025, 3, 12, 16, 45, 50, 750);
        stimela::date b(2000, 0, 1);
        b = static_cast<stimela::date&&>(a);
        bool ok = (b.year() == 2025) && (b.month() == 3) && (b.day() == 12) &&
                  (b.hour() == 16) && (b.minute() == 45) && (b.second() == 50) &&
                  (b.millisecond() == 750);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 131: Move assignment transfers all calendar and time fields\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 131: Move assignment transfers all calendar and time fields\033[0m\n");
        }
    }

    /* Test 132: Move assignment transfers derived fields (doy, dow, gmt) */
    {
        report.total++;
        stimela::date a(2025, 3, 12, 16, 45, 50, 750);
        size_t expected_doy = a.doy();
        size_t expected_dow = a.dow();
        intmax_t expected_gmt = a.gmt();
        stimela::date b(2000, 0, 1);
        b = static_cast<stimela::date&&>(a);
        bool ok = (b.doy() == expected_doy) && (b.dow() == expected_dow) && (b.gmt() == expected_gmt);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 132: Move assignment transfers derived fields (doy, dow, gmt)\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 132: Move assignment transfers derived fields (doy, dow, gmt)\033[0m\n");
        }
    }

    /* Test 133: Move assignment resets source to current system time */
    {
        report.total++;
        stimela::date a(1970, 0, 1, 0, 0, 0, 0);
        stimela::date b(2000, 0, 1, 0, 0, 0, 0);
        struct timeval before;
        struct timeval after;
        gettimeofday(&before, NULL);
        b = static_cast<stimela::date&&>(a);
        gettimeofday(&after, NULL);
        size_t min_ms = static_cast<size_t>(before.tv_sec) * 1000ULL;
        size_t max_ms = static_cast<size_t>(after.tv_sec) * 1000ULL + static_cast<size_t>(after.tv_usec / 1000);
        size_t t = a.time();
        bool ok = (b.year() == 1970) && (t >= min_ms) && (t <= max_ms);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 133: Move assignment resets source to current system UTC date and time\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 133: Move assignment resets source to current system UTC date and time\033[0m\n");
        }
    }

    /* Test 134: Move assignment returns reference to *this */
    {
        report.total++;
        stimela::date a(2025, 3, 12);
        stimela::date b(2000, 0, 1);
        stimela::date* ref = &(b = static_cast<stimela::date&&>(a));
        bool ok = (ref == &b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 134: Move assignment returns reference to *this\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 134: Move assignment returns reference to *this\033[0m\n");
        }
    }

    /* Test 135: Move assignment handles self-assignment safely without resetting */
    {
        report.total++;
        stimela::date a(1970, 0, 1, 0, 0, 0, 123);
        stimela::date* alias = &a;
        a = static_cast<stimela::date&&>(*alias);
        bool ok = (a.year() == 1970) && (a.month() == 0) && (a.day() == 1) && (a.millisecond() == 123);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 135: Move assignment handles self-assignment safely without resetting\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 135: Move assignment handles self-assignment safely without resetting\033[0m\n");
        }
    }

    /* Test 136: operator== returns true for identical dates */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 20, 30, 400);
        bool ok = (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 136: operator== returns true for identical dates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 136: operator== returns true for identical dates\033[0m\n");
        }
    }

    /* Test 137: operator== ignores differences in gmt offset */
    {
        report.total++;
        setenv("TZ", "UTC", 1);
        tzset();
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        setenv("TZ", "UTC-2", 1);
        tzset();
        stimela::date b(2024, 5, 15, 10, 20, 30, 400);
        setenv("TZ", "UTC", 1);
        tzset();
        bool ok = (a.gmt() != b.gmt()) && (a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 137: operator== ignores differences in gmt offset\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 137: operator== ignores differences in gmt offset\033[0m\n");
        }
    }

    /* Test 138: operator== returns false when years differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2025, 5, 15, 10, 20, 30, 400);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 138: operator== returns false when years differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 138: operator== returns false when years differ\033[0m\n");
        }
    }

    /* Test 139: operator== returns false when months differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 6, 15, 10, 20, 30, 400);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 139: operator== returns false when months differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 139: operator== returns false when months differ\033[0m\n");
        }
    }

    /* Test 140: operator== returns false when days differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 16, 10, 20, 30, 400);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 140: operator== returns false when days differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 140: operator== returns false when days differ\033[0m\n");
        }
    }

    /* Test 141: operator== returns false when hours differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 11, 20, 30, 400);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 141: operator== returns false when hours differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 141: operator== returns false when hours differ\033[0m\n");
        }
    }

    /* Test 142: operator== returns false when minutes differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 21, 30, 400);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 142: operator== returns false when minutes differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 142: operator== returns false when minutes differ\033[0m\n");
        }
    }

    /* Test 143: operator== returns false when seconds differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 20, 31, 400);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 143: operator== returns false when seconds differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 143: operator== returns false when seconds differ\033[0m\n");
        }
    }

    /* Test 144: operator== returns false when milliseconds differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 20, 30, 401);
        bool ok = !(a == b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 144: operator== returns false when milliseconds differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 144: operator== returns false when milliseconds differ\033[0m\n");
        }
    }

    /* Test 145: operator!= returns false for identical dates */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 20, 30, 400);
        bool ok = !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 145: operator!= returns false for identical dates\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 145: operator!= returns false for identical dates\033[0m\n");
        }
    }

    /* Test 146: operator!= ignores differences in gmt offset */
    {
        report.total++;
        setenv("TZ", "UTC", 1);
        tzset();
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        setenv("TZ", "UTC+5", 1);
        tzset();
        stimela::date b(2024, 5, 15, 10, 20, 30, 400);
        setenv("TZ", "UTC", 1);
        tzset();
        bool ok = (a.gmt() != b.gmt()) && !(a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 146: operator!= ignores differences in gmt offset\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 146: operator!= ignores differences in gmt offset\033[0m\n");
        }
    }

    /* Test 147: operator!= returns true when years differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2025, 5, 15, 10, 20, 30, 400);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 147: operator!= returns true when years differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 147: operator!= returns true when years differ\033[0m\n");
        }
    }

    /* Test 148: operator!= returns true when months differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 6, 15, 10, 20, 30, 400);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 148: operator!= returns true when months differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 148: operator!= returns true when months differ\033[0m\n");
        }
    }

    /* Test 149: operator!= returns true when days differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 16, 10, 20, 30, 400);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 149: operator!= returns true when days differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 149: operator!= returns true when days differ\033[0m\n");
        }
    }

    /* Test 150: operator!= returns true when hours differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 11, 20, 30, 400);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 150: operator!= returns true when hours differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 150: operator!= returns true when hours differ\033[0m\n");
        }
    }

    /* Test 151: operator!= returns true when minutes differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 21, 30, 400);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 151: operator!= returns true when minutes differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 151: operator!= returns true when minutes differ\033[0m\n");
        }
    }

    /* Test 152: operator!= returns true when seconds differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 20, 31, 400);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 152: operator!= returns true when seconds differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 152: operator!= returns true when seconds differ\033[0m\n");
        }
    }

    /* Test 153: operator!= returns true when milliseconds differ */
    {
        report.total++;
        stimela::date a(2024, 5, 15, 10, 20, 30, 400);
        stimela::date b(2024, 5, 15, 10, 20, 30, 401);
        bool ok = (a != b);
        if (ok) {
            report.passed++;
            printf("\033[32mTest 153: operator!= returns true when milliseconds differ\033[0m\n");
        } else {
            report.failed++;
            printf("\033[31mTest 153: operator!= returns true when milliseconds differ\033[0m\n");
        }
    }

    printf("\n");
    printf("There were %li tests:\n", report.total);
    printf("    Tests passed: \033[32m%li\033[0m\n", report.passed);
    printf("    Tests failed: \033[31m%li\033[0m\n", report.failed);

    return 0;
}