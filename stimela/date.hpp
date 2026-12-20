#ifndef _stimela_date_hpp_
#define _stimela_date_hpp_

#include <stimela/standard.hpp>
#include <stimela/error.hpp>
#include <time.h>

namespace stimela {
    class date {
        private:

            size_t m_year;

            size_t m_month;

            size_t m_day;

            size_t m_hour;

            size_t m_minute;

            size_t m_second;

            size_t m_millisecond;

            size_t m_doy;

            size_t m_dow;

            intmax_t m_gmt;

        protected:

            /* left blank */

        public:

            date() {
                time_t now_sec = 0;
                size_t ms = 0;

                #if defined(TIME_UTC) && (__cplusplus >= 201703L || (defined(_MSC_VER) && _MSC_VER >= 1900))
                struct timespec ts;
                if (timespec_get(&ts, TIME_UTC) == TIME_UTC) {
                    now_sec = ts.tv_sec;
                    ms = static_cast<size_t>(ts.tv_nsec / 1000000L);
                } else {
                    now_sec = ::time(nullptr);
                }
                #else
                now_sec = ::time(nullptr);
                #endif

                if (now_sec == static_cast<time_t>(-1)) {
                    throw error(string("Error"), string("Failed to get system time"));
                }
                if (static_cast<intmax_t>(now_sec) < 0) {
                    throw error(string("RangeError"), string("System time precedes Unix epoch"));
                }

                struct tm* gmt_ptr = gmtime(&now_sec);
                if (gmt_ptr == nullptr) {
                    throw error(string("Error"), string("Failed to convert system time to UTC"));
                }
                struct tm gmt_tm = *gmt_ptr;

                struct tm* loc_ptr = localtime(&now_sec);
                if (loc_ptr == nullptr) {
                    throw error(string("Error"), string("Failed to convert system time to local time"));
                }
                struct tm loc_tm = *loc_ptr;

                this->m_year = static_cast<size_t>(gmt_tm.tm_year + 1900);
                this->m_month = static_cast<size_t>(gmt_tm.tm_mon);
                this->m_day = static_cast<size_t>(gmt_tm.tm_mday);
                this->m_hour = static_cast<size_t>(gmt_tm.tm_hour);
                this->m_minute = static_cast<size_t>(gmt_tm.tm_min);
                this->m_second = static_cast<size_t>(gmt_tm.tm_sec > 59 ? 59 : gmt_tm.tm_sec);
                this->m_millisecond = ms;
                this->m_doy = static_cast<size_t>(gmt_tm.tm_yday);
                this->m_dow = static_cast<size_t>(gmt_tm.tm_wday);

                int64_t l_y = static_cast<int64_t>(loc_tm.tm_year) + 1900;
                uint64_t l_m = static_cast<uint64_t>(loc_tm.tm_mon) + 1;
                uint64_t l_d = static_cast<uint64_t>(loc_tm.tm_mday);
                if (l_m <= 2) {
                    l_y -= 1;
                }
                int64_t l_era = (l_y >= 0 ? l_y : l_y - 399) / 400;
                uint64_t l_yoe = static_cast<uint64_t>(l_y - l_era * 400);
                uint64_t l_doy = (153 * (l_m > 2 ? l_m - 3 : l_m + 9) + 2) / 5 + l_d - 1;
                uint64_t l_doe = l_yoe * 365 + l_yoe / 4 - l_yoe / 100 + l_doy;
                int64_t l_days = l_era * 146097 + static_cast<int64_t>(l_doe) - 719468;
                int64_t l_min = l_days * 1440 + static_cast<int64_t>(loc_tm.tm_hour) * 60 + static_cast<int64_t>(loc_tm.tm_min);

                int64_t g_y = static_cast<int64_t>(gmt_tm.tm_year) + 1900;
                uint64_t g_m = static_cast<uint64_t>(gmt_tm.tm_mon) + 1;
                uint64_t g_d = static_cast<uint64_t>(gmt_tm.tm_mday);
                if (g_m <= 2) {
                    g_y -= 1;
                }
                int64_t g_era = (g_y >= 0 ? g_y : g_y - 399) / 400;
                uint64_t g_yoe = static_cast<uint64_t>(g_y - g_era * 400);
                uint64_t g_doy = (153 * (g_m > 2 ? g_m - 3 : g_m + 9) + 2) / 5 + g_d - 1;
                uint64_t g_doe = g_yoe * 365 + g_yoe / 4 - g_yoe / 100 + g_doy;
                int64_t g_days = g_era * 146097 + static_cast<int64_t>(g_doe) - 719468;
                int64_t g_min = g_days * 1440 + static_cast<int64_t>(gmt_tm.tm_hour) * 60 + static_cast<int64_t>(gmt_tm.tm_min);

                this->m_gmt = static_cast<intmax_t>(l_min - g_min);
            }

            date(const size_t time) {
                const uint64_t max_ms = 8640000000000000ULL;
                if (static_cast<uint64_t>(time) > max_ms) {
                    throw error(string("RangeError"), string("Invalid time value"));
                }

                uint64_t t_ms = static_cast<uint64_t>(time);
                size_t ms = static_cast<size_t>(t_ms % 1000ULL);
                uint64_t total_sec = t_ms / 1000ULL;
                size_t sec = static_cast<size_t>(total_sec % 60ULL);
                uint64_t total_min = total_sec / 60ULL;
                size_t min = static_cast<size_t>(total_min % 60ULL);
                uint64_t total_hr = total_min / 60ULL;
                size_t hr = static_cast<size_t>(total_hr % 24ULL);
                uint64_t days = total_hr / 24ULL;

                int64_t z = static_cast<int64_t>(days) + 719468;
                int64_t era = (z >= 0 ? z : z - 146096) / 146097;
                uint64_t doe = static_cast<uint64_t>(z - era * 146097);
                uint64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
                int64_t y = static_cast<int64_t>(yoe) + era * 400;
                uint64_t doy_mar = doe - (365 * yoe + yoe / 4 - yoe / 100);
                uint64_t mp = (5 * doy_mar + 2) / 153;
                uint64_t d = doy_mar - (153 * mp + 2) / 5 + 1;
                uint64_t m = mp < 10 ? mp + 3 : mp - 9;
                if (m <= 2) {
                    y += 1;
                }

                size_t month = static_cast<size_t>(m - 1);
                size_t day = static_cast<size_t>(d);
                bool is_leap = (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
                static const size_t days_before_month[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };

                this->m_year = static_cast<size_t>(y);
                this->m_month = month;
                this->m_day = day;
                this->m_hour = hr;
                this->m_minute = min;
                this->m_second = sec;
                this->m_millisecond = ms;
                this->m_doy = days_before_month[month] + (day - 1) + (is_leap && month > 1 ? 1 : 0);
                this->m_dow = static_cast<size_t>((days + 4ULL) % 7ULL);

                time_t now_sec = ::time(nullptr);
                if (now_sec == static_cast<time_t>(-1)) {
                    throw error(string("Error"), string("Failed to get system time"));
                }
                struct tm* gmt_ptr = gmtime(&now_sec);
                if (gmt_ptr == nullptr) {
                    throw error(string("Error"), string("Failed to convert system time to UTC"));
                }
                struct tm gmt_tm = *gmt_ptr;

                struct tm* loc_ptr = localtime(&now_sec);
                if (loc_ptr == nullptr) {
                    throw error(string("Error"), string("Failed to convert system time to local time"));
                }
                struct tm loc_tm = *loc_ptr;

                int64_t l_y = static_cast<int64_t>(loc_tm.tm_year) + 1900;
                uint64_t l_m = static_cast<uint64_t>(loc_tm.tm_mon) + 1;
                uint64_t l_d = static_cast<uint64_t>(loc_tm.tm_mday);
                if (l_m <= 2) {
                    l_y -= 1;
                }
                int64_t l_era = (l_y >= 0 ? l_y : l_y - 399) / 400;
                uint64_t l_yoe = static_cast<uint64_t>(l_y - l_era * 400);
                uint64_t l_doy = (153 * (l_m > 2 ? l_m - 3 : l_m + 9) + 2) / 5 + l_d - 1;
                uint64_t l_doe = l_yoe * 365 + l_yoe / 4 - l_yoe / 100 + l_doy;
                int64_t l_days = l_era * 146097 + static_cast<int64_t>(l_doe) - 719468;
                int64_t l_min = l_days * 1440 + static_cast<int64_t>(loc_tm.tm_hour) * 60 + static_cast<int64_t>(loc_tm.tm_min);

                int64_t g_y = static_cast<int64_t>(gmt_tm.tm_year) + 1900;
                uint64_t g_m = static_cast<uint64_t>(gmt_tm.tm_mon) + 1;
                uint64_t g_d = static_cast<uint64_t>(gmt_tm.tm_mday);
                if (g_m <= 2) {
                    g_y -= 1;
                }
                int64_t g_era = (g_y >= 0 ? g_y : g_y - 399) / 400;
                uint64_t g_yoe = static_cast<uint64_t>(g_y - g_era * 400);
                uint64_t g_doy = (153 * (g_m > 2 ? g_m - 3 : g_m + 9) + 2) / 5 + g_d - 1;
                uint64_t g_doe = g_yoe * 365 + g_yoe / 4 - g_yoe / 100 + g_doy;
                int64_t g_days = g_era * 146097 + static_cast<int64_t>(g_doe) - 719468;
                int64_t g_min = g_days * 1440 + static_cast<int64_t>(gmt_tm.tm_hour) * 60 + static_cast<int64_t>(gmt_tm.tm_min);

                this->m_gmt = static_cast<intmax_t>(l_min - g_min);
            }

            date(const size_t year, const size_t month, const size_t day) : date(year, month, day, 0, 0, 0, 0) {
            }

            date(const size_t year, const size_t month, const size_t day, const size_t hour, const size_t minute, const size_t second, const size_t millisecond) {
                const uint64_t max_ms = 8640000000000000ULL;
                const uint64_t max_days = 100000000ULL;
                const uint64_t max_days_bound = 100719529ULL;
                const uint64_t max_year = 275760ULL;

                size_t ms = millisecond % 1000;
                size_t carry_sec = millisecond / 1000;
                if (carry_sec > static_cast<size_t>(-1) - second) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }
                size_t total_sec = second + carry_sec;

                size_t sec = total_sec % 60;
                size_t carry_min = total_sec / 60;
                if (carry_min > static_cast<size_t>(-1) - minute) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }
                size_t total_min = minute + carry_min;

                size_t min = total_min % 60;
                size_t carry_hr = total_min / 60;
                if (carry_hr > static_cast<size_t>(-1) - hour) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }
                size_t total_hr = hour + carry_hr;

                size_t hr = total_hr % 24;
                size_t carry_days = total_hr / 24;
                if (static_cast<uint64_t>(carry_days) > max_days_bound || static_cast<uint64_t>(day) > max_days_bound) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }

                uint64_t extra_years = static_cast<uint64_t>(month / 12);
                uint64_t norm_month = static_cast<uint64_t>(month % 12);
                if (extra_years > max_year || static_cast<uint64_t>(year) > max_year - extra_years) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }

                int64_t cy = static_cast<int64_t>(static_cast<uint64_t>(year) + extra_years);
                uint64_t cm = norm_month + 1;
                if (cm <= 2) {
                    cy -= 1;
                }
                int64_t b_era = (cy >= 0 ? cy : cy - 399) / 400;
                uint64_t b_yoe = static_cast<uint64_t>(cy - b_era * 400);
                uint64_t b_doy_mar = (153 * (cm > 2 ? cm - 3 : cm + 9) + 2) / 5;
                uint64_t b_doe = b_yoe * 365 + b_yoe / 4 - b_yoe / 100 + b_doy_mar;
                int64_t base_days = b_era * 146097 + static_cast<int64_t>(b_doe) - 719468;

                int64_t total_days_signed = base_days + (static_cast<int64_t>(day) - 1) + static_cast<int64_t>(carry_days);
                if (total_days_signed < 0 || static_cast<uint64_t>(total_days_signed) > max_days) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }

                uint64_t days = static_cast<uint64_t>(total_days_signed);
                uint64_t time_ms = days * 86400000ULL
                    + static_cast<uint64_t>(hr) * 3600000ULL
                    + static_cast<uint64_t>(min) * 60000ULL
                    + static_cast<uint64_t>(sec) * 1000ULL
                    + static_cast<uint64_t>(ms);
                if (time_ms > max_ms) {
                    throw error(string("RangeError"), string("Invalid date value"));
                }

                int64_t z = static_cast<int64_t>(days) + 719468;
                int64_t era = (z >= 0 ? z : z - 146096) / 146097;
                uint64_t doe = static_cast<uint64_t>(z - era * 146097);
                uint64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
                int64_t y = static_cast<int64_t>(yoe) + era * 400;
                uint64_t doy_mar = doe - (365 * yoe + yoe / 4 - yoe / 100);
                uint64_t mp = (5 * doy_mar + 2) / 153;
                uint64_t d = doy_mar - (153 * mp + 2) / 5 + 1;
                uint64_t m = mp < 10 ? mp + 3 : mp - 9;
                if (m <= 2) {
                    y += 1;
                }

                size_t final_month = static_cast<size_t>(m - 1);
                size_t final_day = static_cast<size_t>(d);
                bool is_leap = (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
                static const size_t days_before_month[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };

                this->m_year = static_cast<size_t>(y);
                this->m_month = final_month;
                this->m_day = final_day;
                this->m_hour = hr;
                this->m_minute = min;
                this->m_second = sec;
                this->m_millisecond = ms;
                this->m_doy = days_before_month[final_month] + (final_day - 1) + (is_leap && final_month > 1 ? 1 : 0);
                this->m_dow = static_cast<size_t>((days + 4ULL) % 7ULL);

                time_t now_sec = ::time(nullptr);
                if (now_sec == static_cast<time_t>(-1)) {
                    throw error(string("Error"), string("Failed to get system time"));
                }
                struct tm* gmt_ptr = gmtime(&now_sec);
                if (gmt_ptr == nullptr) {
                    throw error(string("Error"), string("Failed to convert system time to UTC"));
                }
                struct tm gmt_tm = *gmt_ptr;

                struct tm* loc_ptr = localtime(&now_sec);
                if (loc_ptr == nullptr) {
                    throw error(string("Error"), string("Failed to convert system time to local time"));
                }
                struct tm loc_tm = *loc_ptr;

                int64_t l_y = static_cast<int64_t>(loc_tm.tm_year) + 1900;
                uint64_t l_m = static_cast<uint64_t>(loc_tm.tm_mon) + 1;
                uint64_t l_d = static_cast<uint64_t>(loc_tm.tm_mday);
                if (l_m <= 2) {
                    l_y -= 1;
                }
                int64_t l_era = (l_y >= 0 ? l_y : l_y - 399) / 400;
                uint64_t l_yoe = static_cast<uint64_t>(l_y - l_era * 400);
                uint64_t l_doy = (153 * (l_m > 2 ? l_m - 3 : l_m + 9) + 2) / 5 + l_d - 1;
                uint64_t l_doe = l_yoe * 365 + l_yoe / 4 - l_yoe / 100 + l_doy;
                int64_t l_days = l_era * 146097 + static_cast<int64_t>(l_doe) - 719468;
                int64_t l_min = l_days * 1440 + static_cast<int64_t>(loc_tm.tm_hour) * 60 + static_cast<int64_t>(loc_tm.tm_min);

                int64_t g_y = static_cast<int64_t>(gmt_tm.tm_year) + 1900;
                uint64_t g_m = static_cast<uint64_t>(gmt_tm.tm_mon) + 1;
                uint64_t g_d = static_cast<uint64_t>(gmt_tm.tm_mday);
                if (g_m <= 2) {
                    g_y -= 1;
                }
                int64_t g_era = (g_y >= 0 ? g_y : g_y - 399) / 400;
                uint64_t g_yoe = static_cast<uint64_t>(g_y - g_era * 400);
                uint64_t g_doy = (153 * (g_m > 2 ? g_m - 3 : g_m + 9) + 2) / 5 + g_d - 1;
                uint64_t g_doe = g_yoe * 365 + g_yoe / 4 - g_yoe / 100 + g_doy;
                int64_t g_days = g_era * 146097 + static_cast<int64_t>(g_doe) - 719468;
                int64_t g_min = g_days * 1440 + static_cast<int64_t>(gmt_tm.tm_hour) * 60 + static_cast<int64_t>(gmt_tm.tm_min);

                this->m_gmt = static_cast<intmax_t>(l_min - g_min);
            }

            date(const date& other) {
                this->m_year = other.m_year;
                this->m_month = other.m_month;
                this->m_day = other.m_day;
                this->m_hour = other.m_hour;
                this->m_minute = other.m_minute;
                this->m_second = other.m_second;
                this->m_millisecond = other.m_millisecond;
                this->m_doy = other.m_doy;
                this->m_dow = other.m_dow;
                this->m_gmt = other.m_gmt;
            }

            date(date&& other) : date(static_cast<const date&>(other)) {
                date reset;
                other = reset;
            }

            ~date() {
            }

            size_t year() {
                return this->m_year;
            }

            void year(const size_t year) {
                *(this) = (date&&)(date(year, this->m_month, this->m_day, this->m_hour, this->m_minute, this->m_second, this->m_millisecond));
            }

            size_t month() {
                return this->m_month;
            }

            void month(const size_t month) {
                *(this) = (date&&)(date(this->m_year, month, this->m_day, this->m_hour, this->m_minute, this->m_second, this->m_millisecond));
            }

            size_t day() {
                return this->m_day;
            }

            void day(const size_t day) {
                *(this) = (date&&)(date(this->m_year, this->m_month, day, this->m_hour, this->m_minute, this->m_second, this->m_millisecond));
            }

            size_t hour() {
                return this->m_hour;
            }

            void hour(const size_t hour) {
                *(this) = (date&&)(date(this->m_year, this->m_month, this->m_day, hour, this->m_minute, this->m_second, this->m_millisecond));
            }

            size_t minute() {
                return this->m_minute;
            }

            void minute(const size_t minute) {
                *(this) = (date&&)(date(this->m_year, this->m_month, this->m_day, this->m_hour, minute, this->m_second, this->m_millisecond));
            }

            size_t second() {
                return this->m_second;
            }

            void second(const size_t second) {
                *(this) = (date&&)(date(this->m_year, this->m_month, this->m_day, this->m_hour, this->m_minute, second, this->m_millisecond));
            }

            size_t millisecond() {
                return this->m_millisecond;
            }

            void millisecond(const size_t millisecond) {
                *(this) = (date&&)(date(this->m_year, this->m_month, this->m_day, this->m_hour, this->m_minute, this->m_second, millisecond));
            }

            size_t time() {
                int64_t cy = static_cast<int64_t>(this->m_year);
                uint64_t cm = static_cast<uint64_t>(this->m_month) + 1;
                if (cm <= 2) {
                    cy -= 1;
                }
                int64_t era = (cy >= 0 ? cy : cy - 399) / 400;
                uint64_t yoe = static_cast<uint64_t>(cy - era * 400);
                uint64_t doy_mar = (153 * (cm > 2 ? cm - 3 : cm + 9) + 2) / 5 + static_cast<uint64_t>(this->m_day) - 1;
                uint64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy_mar;
                int64_t days = era * 146097 + static_cast<int64_t>(doe) - 719468;
                if (days < 0) {
                    throw error(string("RangeError"), string("Date precedes Unix epoch"));
                }

                uint64_t total_ms = static_cast<uint64_t>(days) * 86400000ULL
                    + static_cast<uint64_t>(this->m_hour) * 3600000ULL
                    + static_cast<uint64_t>(this->m_minute) * 60000ULL
                    + static_cast<uint64_t>(this->m_second) * 1000ULL
                    + static_cast<uint64_t>(this->m_millisecond);
                return static_cast<size_t>(total_ms);
            }

            void time(const size_t time) {
                const uint64_t max_ms = 8640000000000000ULL;
                if (static_cast<uint64_t>(time) > max_ms) {
                    throw error(string("RangeError"), string("Invalid time value"));
                }

                uint64_t t_ms = static_cast<uint64_t>(time);
                size_t millisecond = static_cast<size_t>(t_ms % 1000ULL);
                uint64_t total_sec = t_ms / 1000ULL;
                size_t second = static_cast<size_t>(total_sec % 60ULL);
                uint64_t total_min = total_sec / 60ULL;
                size_t minute = static_cast<size_t>(total_min % 60ULL);
                uint64_t total_hr = total_min / 60ULL;
                size_t hour = static_cast<size_t>(total_hr % 24ULL);
                uint64_t days = total_hr / 24ULL;

                int64_t z = static_cast<int64_t>(days) + 719468;
                int64_t era = (z >= 0 ? z : z - 146096) / 146097;
                uint64_t doe = static_cast<uint64_t>(z - era * 146097);
                uint64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
                int64_t y = static_cast<int64_t>(yoe) + era * 400;
                uint64_t doy_mar = doe - (365 * yoe + yoe / 4 - yoe / 100);
                uint64_t mp = (5 * doy_mar + 2) / 153;
                uint64_t d = doy_mar - (153 * mp + 2) / 5 + 1;
                uint64_t m = mp < 10 ? mp + 3 : mp - 9;
                if (m <= 2) {
                    y += 1;
                }

                size_t year = static_cast<size_t>(y);
                size_t month = static_cast<size_t>(m - 1);
                size_t day = static_cast<size_t>(d);

                *(this) = (date&&)(date(year, month, day, hour, minute, second, millisecond));
            }

            size_t doy() {
                return this->m_doy;
            }

            size_t dow() {
                return this->m_dow;
            }

            intmax_t gmt() {
                return this->m_gmt;
            }

            date& operator=(const date& other) {
                if (this == &other) {
                    return *this;
                }
                this->m_year = other.m_year;
                this->m_month = other.m_month;
                this->m_day = other.m_day;
                this->m_hour = other.m_hour;
                this->m_minute = other.m_minute;
                this->m_second = other.m_second;
                this->m_millisecond = other.m_millisecond;
                this->m_doy = other.m_doy;
                this->m_dow = other.m_dow;
                this->m_gmt = other.m_gmt;
                return *this;
            }

            date& operator=(date&& other) {
                if (this == &other) {
                    return *this;
                }
                date reset;
                *this = other;
                other = reset;
                return *this;
            }

            bool operator==(const date& other) {
                return this->m_year == other.m_year
                    && this->m_month == other.m_month
                    && this->m_day == other.m_day
                    && this->m_hour == other.m_hour
                    && this->m_minute == other.m_minute
                    && this->m_second == other.m_second
                    && this->m_millisecond == other.m_millisecond;
            }

            bool operator!=(const date& other) {
                return this->m_year != other.m_year
                    || this->m_month != other.m_month
                    || this->m_day != other.m_day
                    || this->m_hour != other.m_hour
                    || this->m_minute != other.m_minute
                    || this->m_second != other.m_second
                    || this->m_millisecond != other.m_millisecond;
            }

    };
};

#endif