#ifndef _stimela_string_hpp_
#define _stimela_string_hpp_

#include <stimela/standard.hpp>

namespace stimela {
    class string {
        private:

            size_t m_size;

            char* m_data;

        protected:

            /* left blank */

        public:

            string() {
                m_size = 0;
                m_data = new char[1];
                m_data[0] = '\0';
            }

            string(const bool value) {
                const char* str = value ? "true" : "false";
                m_size = value ? 4 : 5;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = str[i];
                }
                m_data[m_size] = '\0';
            }

            string(const int64_t value) {
                bool is_negative = value < 0;
                uint64_t abs_val = is_negative
                    ? (static_cast<uint64_t>(-(value + 1)) + 1)
                    : static_cast<uint64_t>(value);

                char buffer[21];
                size_t len = 0;

                if (abs_val == 0) {
                    buffer[len++] = '0';
                } else {
                    while (abs_val > 0) {
                        buffer[len++] = static_cast<char>('0' + (abs_val % 10));
                        abs_val /= 10;
                    }
                }

                if (is_negative) {
                    buffer[len++] = '-';
                }

                m_size = len;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = buffer[m_size - 1 - i];
                }
                m_data[m_size] = '\0';
            }

            string(const uint64_t value) {
                char buffer[20];
                size_t len = 0;
                uint64_t temp = value;

                if (temp == 0) {
                    buffer[len++] = '0';
                } else {
                    while (temp > 0) {
                        buffer[len++] = static_cast<char>('0' + (temp % 10));
                        temp /= 10;
                    }
                }

                m_size = len;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = buffer[m_size - 1 - i];
                }
                m_data[m_size] = '\0';
            }

            string(const void* value) {
                const char* hex_digits = "0123456789abcdef";
                const size_t hex_len = sizeof(void*) * 2;
                size_t addr = reinterpret_cast<size_t>(value);

                m_size = hex_len + 2;
                m_data = new char[m_size + 1];
                m_data[0] = '0';
                m_data[1] = 'x';

                for (size_t i = hex_len; i > 0; --i) {
                    m_data[i + 1] = hex_digits[addr & 0xF];
                    addr >>= 4;
                }

                m_data[m_size] = '\0';
            }

            string(const char* data) {
                if (data == nullptr) {
                    m_size = 0;
                    m_data = new char[1];
                    m_data[0] = '\0';
                    return;
                }
                m_size = 0;
                while (data[m_size] != '\0') {
                    ++m_size;
                }
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = data[i];
                }
                m_data[m_size] = '\0';
            }

            string(const std::initializer_list<char>& initializer_list) {
                m_size = initializer_list.size();
                m_data = new char[m_size + 1];
                size_t i = 0;
                for (const char* it = initializer_list.begin(); it != initializer_list.end(); ++it) {
                    m_data[i++] = *it;
                }
                m_data[m_size] = '\0';
            }

            string(const string& other) {
                m_size = other.m_size;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = other.m_data[i];
                }
                m_data[m_size] = '\0';
            }

            string(string&& other) {
                m_size = other.m_size;
                m_data = other.m_data;
                other.m_size = 0;
                other.m_data = nullptr;
            }

            ~string() {
                delete[] m_data;
                m_data = nullptr;
                m_size = 0;
            }

            char at(const size_t index) {
                if (index >= m_size || m_data == nullptr) {
                    return '\0';
                }
                return m_data[index];
            }

            string concat(const string& other) {
                string result;
                delete[] result.m_data;
                result.m_size = m_size + other.m_size;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                for (size_t i = 0; i < other.m_size; ++i) {
                    result.m_data[m_size + i] = other.m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            char* data() {
                return m_data;
            }

            void data(const char* data) {
                if (data == m_data) {
                    return;
                }
                if (data == nullptr) {
                    delete[] m_data;
                    m_size = 0;
                    m_data = new char[1];
                    m_data[0] = '\0';
                    return;
                }
                size_t new_size = 0;
                while (data[new_size] != '\0') {
                    ++new_size;
                }
                char* new_data = new char[new_size + 1];
                for (size_t i = 0; i < new_size; ++i) {
                    new_data[i] = data[i];
                }
                new_data[new_size] = '\0';
                delete[] m_data;
                m_data = new_data;
                m_size = new_size;
            }

            bool ends_with(const string& search, const size_t position) {
                size_t end = position > m_size ? m_size : position;
                if (search.m_size == 0) {
                    return true;
                }
                if (search.m_size > end) {
                    return false;
                }
                size_t start = end - search.m_size;
                for (size_t i = 0; i < search.m_size; ++i) {
                    if (m_data[start + i] != search.m_data[i]) {
                        return false;
                    }
                }
                return true;
            }

            bool includes(const string& search, const size_t position) {
                if (search.m_size == 0) {
                    return true;
                }
                if (position >= m_size || search.m_size > m_size - position) {
                    return false;
                }
                size_t limit = m_size - search.m_size;
                for (size_t i = position; i <= limit; ++i) {
                    bool match = true;
                    for (size_t j = 0; j < search.m_size; ++j) {
                        if (m_data[i + j] != search.m_data[j]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        return true;
                    }
                }
                return false;
            }

            size_t index_of(const string& search, const size_t position) {
                if (search.m_size == 0) {
                    return position > m_size ? m_size : position;
                }
                if (position >= m_size || search.m_size > m_size - position) {
                    return static_cast<size_t>(-1);
                }
                size_t limit = m_size - search.m_size;
                for (size_t i = position; i <= limit; ++i) {
                    bool match = true;
                    for (size_t j = 0; j < search.m_size; ++j) {
                        if (m_data[i + j] != search.m_data[j]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        return i;
                    }
                }
                return static_cast<size_t>(-1);
            }

            size_t last_index_of(const string& search, const size_t position) {
                if (search.m_size == 0) {
                    return position > m_size ? m_size : position;
                }
                if (search.m_size > m_size) {
                    return static_cast<size_t>(-1);
                }
                size_t max_start = m_size - search.m_size;
                size_t start = position < max_start ? position : max_start;
                for (size_t i = start + 1; i > 0; --i) {
                    size_t idx = i - 1;
                    bool match = true;
                    for (size_t j = 0; j < search.m_size; ++j) {
                        if (m_data[idx + j] != search.m_data[j]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        return idx;
                    }
                }
                return static_cast<size_t>(-1);
            }

            string pad_end(const size_t length, const string& pattern) {
                if (length <= m_size || pattern.m_size == 0) {
                    return string(*this);
                }
                string result;
                delete[] result.m_data;
                result.m_size = length;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                for (size_t i = m_size; i < length; ++i) {
                    result.m_data[i] = pattern.m_data[(i - m_size) % pattern.m_size];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string pad_start(const size_t length, const string& pattern) {
                if (length <= m_size || pattern.m_size == 0) {
                    return string(*this);
                }
                size_t pad_len = length - m_size;
                string result;
                delete[] result.m_data;
                result.m_size = length;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < pad_len; ++i) {
                    result.m_data[i] = pattern.m_data[i % pattern.m_size];
                }
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[pad_len + i] = m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string repeat(const string& pattern, const size_t count) {
                if (count == 0 || pattern.m_size == 0) {
                    return string();
                }
                string result;
                delete[] result.m_data;
                result.m_size = pattern.m_size * count;
                result.m_data = new char[result.m_size + 1];
                for (size_t c = 0; c < count; ++c) {
                    for (size_t i = 0; i < pattern.m_size; ++i) {
                        result.m_data[c * pattern.m_size + i] = pattern.m_data[i];
                    }
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string replace(const string& search, const string& pattern) {
                if (search.m_size == 0) {
                    string result;
                    delete[] result.m_data;
                    result.m_size = pattern.m_size + m_size;
                    result.m_data = new char[result.m_size + 1];
                    for (size_t i = 0; i < pattern.m_size; ++i) {
                        result.m_data[i] = pattern.m_data[i];
                    }
                    for (size_t i = 0; i < m_size; ++i) {
                        result.m_data[pattern.m_size + i] = m_data[i];
                    }
                    result.m_data[result.m_size] = '\0';
                    return result;
                }
                if (search.m_size > m_size) {
                    return string(*this);
                }
                size_t pos = static_cast<size_t>(-1);
                size_t limit = m_size - search.m_size;
                for (size_t i = 0; i <= limit; ++i) {
                    bool match = true;
                    for (size_t j = 0; j < search.m_size; ++j) {
                        if (m_data[i + j] != search.m_data[j]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        pos = i;
                        break;
                    }
                }
                if (pos == static_cast<size_t>(-1)) {
                    return string(*this);
                }
                string result;
                delete[] result.m_data;
                result.m_size = m_size - search.m_size + pattern.m_size;
                result.m_data = new char[result.m_size + 1];
                size_t out = 0;
                for (size_t i = 0; i < pos; ++i) {
                    result.m_data[out++] = m_data[i];
                }
                for (size_t i = 0; i < pattern.m_size; ++i) {
                    result.m_data[out++] = pattern.m_data[i];
                }
                for (size_t i = pos + search.m_size; i < m_size; ++i) {
                    result.m_data[out++] = m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string replace_all(const string& search, const string& pattern) {
                if (search.m_size == 0) {
                    string result;
                    delete[] result.m_data;
                    result.m_size = m_size + (m_size + 1) * pattern.m_size;
                    result.m_data = new char[result.m_size + 1];
                    size_t out = 0;
                    for (size_t j = 0; j < pattern.m_size; ++j) {
                        result.m_data[out++] = pattern.m_data[j];
                    }
                    for (size_t i = 0; i < m_size; ++i) {
                        result.m_data[out++] = m_data[i];
                        for (size_t j = 0; j < pattern.m_size; ++j) {
                            result.m_data[out++] = pattern.m_data[j];
                        }
                    }
                    result.m_data[result.m_size] = '\0';
                    return result;
                }
                if (search.m_size > m_size) {
                    return string(*this);
                }
                size_t count = 0;
                size_t i = 0;
                while (i + search.m_size <= m_size) {
                    bool match = true;
                    for (size_t j = 0; j < search.m_size; ++j) {
                        if (m_data[i + j] != search.m_data[j]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        ++count;
                        i += search.m_size;
                    } else {
                        ++i;
                    }
                }
                if (count == 0) {
                    return string(*this);
                }
                string result;
                delete[] result.m_data;
                result.m_size = m_size - count * search.m_size + count * pattern.m_size;
                result.m_data = new char[result.m_size + 1];
                size_t out = 0;
                i = 0;
                while (i < m_size) {
                    bool match = false;
                    if (i + search.m_size <= m_size) {
                        match = true;
                        for (size_t j = 0; j < search.m_size; ++j) {
                            if (m_data[i + j] != search.m_data[j]) {
                                match = false;
                                break;
                            }
                        }
                    }
                    if (match) {
                        for (size_t j = 0; j < pattern.m_size; ++j) {
                            result.m_data[out++] = pattern.m_data[j];
                        }
                        i += search.m_size;
                    } else {
                        result.m_data[out++] = m_data[i++];
                    }
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            size_t size() {
                return m_size;
            }

            void size(const size_t size) {
                if (size == m_size) {
                    return;
                }
                char* new_data = new char[size + 1];
                size_t copy_len = size < m_size ? size : m_size;
                for (size_t i = 0; i < copy_len; ++i) {
                    new_data[i] = m_data[i];
                }
                for (size_t i = copy_len; i <= size; ++i) {
                    new_data[i] = '\0';
                }
                delete[] m_data;
                m_data = new_data;
                m_size = size;
            }

            string slice(const size_t start, const size_t end) {
                size_t s = start > m_size ? m_size : start;
                size_t e = end > m_size ? m_size : end;
                if (s >= e) {
                    return string();
                }
                string result;
                delete[] result.m_data;
                result.m_size = e - s;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < result.m_size; ++i) {
                    result.m_data[i] = m_data[s + i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            bool starts_with(const string& search, const size_t position) {
                if (search.m_size == 0) {
                    return true;
                }
                if (position >= m_size || search.m_size > m_size - position) {
                    return false;
                }
                for (size_t i = 0; i < search.m_size; ++i) {
                    if (m_data[position + i] != search.m_data[i]) {
                        return false;
                    }
                }
                return true;
            }

            string substring(const size_t start, const size_t end) {
                size_t s = start > m_size ? m_size : start;
                size_t e = end > m_size ? m_size : end;
                if (s > e) {
                    size_t tmp = s;
                    s = e;
                    e = tmp;
                }
                if (s == e) {
                    return string();
                }
                string result;
                delete[] result.m_data;
                result.m_size = e - s;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < result.m_size; ++i) {
                    result.m_data[i] = m_data[s + i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string to_lower_case() {
                string result;
                delete[] result.m_data;
                result.m_size = m_size;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    char c = m_data[i];
                    if (c >= 'A' && c <= 'Z') {
                        c = static_cast<char>(c + ('a' - 'A'));
                    }
                    result.m_data[i] = c;
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string to_upper_case() {
                string result;
                delete[] result.m_data;
                result.m_size = m_size;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    char c = m_data[i];
                    if (c >= 'a' && c <= 'z') {
                        c = static_cast<char>(c - ('a' - 'A'));
                    }
                    result.m_data[i] = c;
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string trim() {
                size_t start = 0;
                while (start < m_size && (m_data[start] == ' ' || m_data[start] == '\t' ||
                       m_data[start] == '\n' || m_data[start] == '\r' ||
                       m_data[start] == '\v' || m_data[start] == '\f')) {
                    ++start;
                }
                size_t end = m_size;
                while (end > start && (m_data[end - 1] == ' ' || m_data[end - 1] == '\t' ||
                       m_data[end - 1] == '\n' || m_data[end - 1] == '\r' ||
                       m_data[end - 1] == '\v' || m_data[end - 1] == '\f')) {
                    --end;
                }
                if (start >= end) {
                    return string();
                }
                string result;
                delete[] result.m_data;
                result.m_size = end - start;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < result.m_size; ++i) {
                    result.m_data[i] = m_data[start + i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string trim_end() {
                size_t end = m_size;
                while (end > 0 && (m_data[end - 1] == ' ' || m_data[end - 1] == '\t' ||
                       m_data[end - 1] == '\n' || m_data[end - 1] == '\r' ||
                       m_data[end - 1] == '\v' || m_data[end - 1] == '\f')) {
                    --end;
                }
                if (end == 0) {
                    return string();
                }
                string result;
                delete[] result.m_data;
                result.m_size = end;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < result.m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string trim_start() {
                size_t start = 0;
                while (start < m_size && (m_data[start] == ' ' || m_data[start] == '\t' ||
                       m_data[start] == '\n' || m_data[start] == '\r' ||
                       m_data[start] == '\v' || m_data[start] == '\f')) {
                    ++start;
                }
                if (start >= m_size) {
                    return string();
                }
                string result;
                delete[] result.m_data;
                result.m_size = m_size - start;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < result.m_size; ++i) {
                    result.m_data[i] = m_data[start + i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string operator+(const string& other) {
                string result;
                delete[] result.m_data;
                result.m_size = m_size + other.m_size;
                result.m_data = new char[result.m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                for (size_t i = 0; i < other.m_size; ++i) {
                    result.m_data[m_size + i] = other.m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string& operator=(const string& other) {
                if (this == &other) {
                    return *this;
                }
                char* new_data = new char[other.m_size + 1];
                for (size_t i = 0; i < other.m_size; ++i) {
                    new_data[i] = other.m_data[i];
                }
                new_data[other.m_size] = '\0';
                delete[] m_data;
                m_data = new_data;
                m_size = other.m_size;
                return *this;
            }

            string& operator=(string&& other) {
                if (this == &other) {
                    return *this;
                }
                delete[] m_data;
                m_data = other.m_data;
                m_size = other.m_size;
                other.m_data = nullptr;
                other.m_size = 0;
                return *this;
            }

            string& operator+=(const string& other) {
                size_t new_size = m_size + other.m_size;
                char* new_data = new char[new_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    new_data[i] = m_data[i];
                }
                for (size_t i = 0; i < other.m_size; ++i) {
                    new_data[m_size + i] = other.m_data[i];
                }
                new_data[new_size] = '\0';
                delete[] m_data;
                m_data = new_data;
                m_size = new_size;
                return *this;
            }

            bool operator==(const string& other) {
                if (m_size != other.m_size) {
                    return false;
                }
                for (size_t i = 0; i < m_size; ++i) {
                    if (m_data[i] != other.m_data[i]) {
                        return false;
                    }
                }
                return true;
            }

            bool operator!=(const string& other) {
                if (m_size != other.m_size) {
                    return true;
                }
                for (size_t i = 0; i < m_size; ++i) {
                    if (m_data[i] != other.m_data[i]) {
                        return true;
                    }
                }
                return false;
            }

            char& operator[](const size_t index) {
                return m_data[index];
            }

    };
};

#endif