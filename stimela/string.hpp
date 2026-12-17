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

            string(const size_t size) {
                m_size = size;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i <= m_size; ++i) {
                    m_data[i] = '\0';
                }
            }

            string(const char* data) {
                if (data == nullptr) {
                    m_size = 0;
                    m_data = new char[1];
                    m_data[0] = '\0';
                    return;
                }

                size_t len = 0;
                while (data[len] != '\0') {
                    ++len;
                }

                m_size = len;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = data[i];
                }
                m_data[m_size] = '\0';
            }

            ~string() {
                delete[] m_data;
                m_data = nullptr;
                m_size = 0;
            }

            char at(const size_t index) {
                if (index >= m_size) {
                    return '\0';
                }
                return m_data[index];
            }

            string concat(const string& pattern) {
                string result(m_size + pattern.m_size);
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                for (size_t i = 0; i < pattern.m_size; ++i) {
                    result.m_data[m_size + i] = pattern.m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            char* data() {
                return m_data;
            }

            void data(const char* data) {
                delete[] m_data;

                if (data == nullptr) {
                    m_size = 0;
                    m_data = new char[1];
                    m_data[0] = '\0';
                    return;
                }

                size_t len = 0;
                while (data[len] != '\0') {
                    ++len;
                }

                m_size = len;
                m_data = new char[m_size + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = data[i];
                }
                m_data[m_size] = '\0';
            }

            bool endsWith(const string& search, const size_t position) {
                size_t end = (position > m_size) ? m_size : position;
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

            size_t indexOf(const string& search, const size_t position) {
                if (search.m_size == 0) {
                    return (position < m_size) ? position : m_size;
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

            size_t lastIndexOf(const string& search, const size_t position) {
                if (search.m_size == 0) {
                    return (position < m_size) ? position : m_size;
                }
                if (search.m_size > m_size) {
                    return static_cast<size_t>(-1);
                }

                size_t maxStart = m_size - search.m_size;
                size_t start = (position < maxStart) ? position : maxStart;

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

            size_t length() {
                return m_size;
            }

            string padEnd(const size_t length, const string& pattern) {
                if (length <= m_size || pattern.m_size == 0) {
                    return string(*this);
                }

                string result(length);
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                size_t padLen = length - m_size;
                for (size_t i = 0; i < padLen; ++i) {
                    result.m_data[m_size + i] = pattern.m_data[i % pattern.m_size];
                }
                result.m_data[length] = '\0';
                return result;
            }

            string padStart(const size_t length, const string& pattern) {
                if (length <= m_size || pattern.m_size == 0) {
                    return string(*this);
                }

                string result(length);
                size_t padLen = length - m_size;
                for (size_t i = 0; i < padLen; ++i) {
                    result.m_data[i] = pattern.m_data[i % pattern.m_size];
                }
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[padLen + i] = m_data[i];
                }
                result.m_data[length] = '\0';
                return result;
            }

            string repeat(const string& pattern, const size_t count) {
                if (count == 0 || pattern.m_size == 0) {
                    return string();
                }

                size_t total = pattern.m_size * count;
                string result(total);
                size_t pos = 0;
                for (size_t i = 0; i < count; ++i) {
                    for (size_t j = 0; j < pattern.m_size; ++j) {
                        result.m_data[pos++] = pattern.m_data[j];
                    }
                }
                result.m_data[total] = '\0';
                return result;
            }

            string replace(const string& search, const string& pattern) {
                if (search.m_size == 0) {
                    string result(m_size + pattern.m_size);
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

                size_t found = static_cast<size_t>(-1);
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
                        found = i;
                        break;
                    }
                }

                if (found == static_cast<size_t>(-1)) {
                    return string(*this);
                }

                size_t newSize = m_size - search.m_size + pattern.m_size;
                string result(newSize);
                size_t pos = 0;
                for (size_t i = 0; i < found; ++i) {
                    result.m_data[pos++] = m_data[i];
                }
                for (size_t i = 0; i < pattern.m_size; ++i) {
                    result.m_data[pos++] = pattern.m_data[i];
                }
                for (size_t i = found + search.m_size; i < m_size; ++i) {
                    result.m_data[pos++] = m_data[i];
                }
                result.m_data[newSize] = '\0';
                return result;
            }

            string replaceAll(const string& search, const string& pattern) {
                if (search.m_size == 0) {
                    size_t newSize = m_size + (m_size + 1) * pattern.m_size;
                    string result(newSize);
                    size_t pos = 0;
                    for (size_t i = 0; i < m_size; ++i) {
                        for (size_t j = 0; j < pattern.m_size; ++j) {
                            result.m_data[pos++] = pattern.m_data[j];
                        }
                        result.m_data[pos++] = m_data[i];
                    }
                    for (size_t j = 0; j < pattern.m_size; ++j) {
                        result.m_data[pos++] = pattern.m_data[j];
                    }
                    result.m_data[newSize] = '\0';
                    return result;
                }

                if (search.m_size > m_size) {
                    return string(*this);
                }

                size_t count = 0;
                size_t i = 0;
                while (i <= m_size - search.m_size) {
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

                size_t newSize = m_size - (count * search.m_size) + (count * pattern.m_size);
                string result(newSize);
                size_t readPos = 0;
                size_t writePos = 0;

                while (readPos < m_size) {
                    bool match = false;
                    if (readPos <= m_size - search.m_size) {
                        match = true;
                        for (size_t j = 0; j < search.m_size; ++j) {
                            if (m_data[readPos + j] != search.m_data[j]) {
                                match = false;
                                break;
                            }
                        }
                    }
                    if (match) {
                        for (size_t j = 0; j < pattern.m_size; ++j) {
                            result.m_data[writePos++] = pattern.m_data[j];
                        }
                        readPos += search.m_size;
                    } else {
                        result.m_data[writePos++] = m_data[readPos++];
                    }
                }

                result.m_data[newSize] = '\0';
                return result;
            }

            size_t size() {
                return m_size;
            }

            void size(const size_t size) {
                char* newData = new char[size + 1];
                size_t copyLen = (size < m_size) ? size : m_size;
                for (size_t i = 0; i < copyLen; ++i) {
                    newData[i] = m_data[i];
                }
                for (size_t i = copyLen; i <= size; ++i) {
                    newData[i] = '\0';
                }
                delete[] m_data;
                m_data = newData;
                m_size = size;
            }

            string slice(const size_t start, const size_t end) {
                size_t s = (start > m_size) ? m_size : start;
                size_t e = (end > m_size) ? m_size : end;
                if (s >= e) {
                    return string();
                }

                size_t len = e - s;
                string result(len);
                for (size_t i = 0; i < len; ++i) {
                    result.m_data[i] = m_data[s + i];
                }
                result.m_data[len] = '\0';
                return result;
            }

            bool startsWith(const string& search, const size_t position) {
                if (position > m_size || search.m_size > m_size - position) {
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
                size_t s = (start > m_size) ? m_size : start;
                size_t e = (end > m_size) ? m_size : end;
                if (s > e) {
                    size_t tmp = s;
                    s = e;
                    e = tmp;
                }

                size_t len = e - s;
                string result(len);
                for (size_t i = 0; i < len; ++i) {
                    result.m_data[i] = m_data[s + i];
                }
                result.m_data[len] = '\0';
                return result;
            }

            string toLowerCase() {
                string result(m_size);
                for (size_t i = 0; i < m_size; ++i) {
                    char c = m_data[i];
                    if (c >= 'A' && c <= 'Z') {
                        c = static_cast<char>(c + 32);
                    }
                    result.m_data[i] = c;
                }
                result.m_data[m_size] = '\0';
                return result;
            }

            string toUpperCase() {
                string result(m_size);
                for (size_t i = 0; i < m_size; ++i) {
                    char c = m_data[i];
                    if (c >= 'a' && c <= 'z') {
                        c = static_cast<char>(c - 32);
                    }
                    result.m_data[i] = c;
                }
                result.m_data[m_size] = '\0';
                return result;
            }

            string trim() {
                size_t start = 0;
                while (start < m_size) {
                    char c = m_data[start];
                    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f') {
                        ++start;
                    } else {
                        break;
                    }
                }

                size_t end = m_size;
                while (end > start) {
                    char c = m_data[end - 1];
                    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f') {
                        --end;
                    } else {
                        break;
                    }
                }

                size_t len = end - start;
                string result(len);
                for (size_t i = 0; i < len; ++i) {
                    result.m_data[i] = m_data[start + i];
                }
                result.m_data[len] = '\0';
                return result;
            }

            string trimEnd() {
                size_t end = m_size;
                while (end > 0) {
                    char c = m_data[end - 1];
                    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f') {
                        --end;
                    } else {
                        break;
                    }
                }

                string result(end);
                for (size_t i = 0; i < end; ++i) {
                    result.m_data[i] = m_data[i];
                }
                result.m_data[end] = '\0';
                return result;
            }

            string trimStart() {
                size_t start = 0;
                while (start < m_size) {
                    char c = m_data[start];
                    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f') {
                        ++start;
                    } else {
                        break;
                    }
                }

                size_t len = m_size - start;
                string result(len);
                for (size_t i = 0; i < len; ++i) {
                    result.m_data[i] = m_data[start + i];
                }
                result.m_data[len] = '\0';
                return result;
            }

            char operator[](const size_t index) {
                if (index >= m_size) {
                    return '\0';
                }
                return m_data[index];
            }

            string& operator=(const string& other) {
                if (this == &other) {
                    return *this;
                }

                char* newData = new char[other.m_size + 1];
                for (size_t i = 0; i < other.m_size; ++i) {
                    newData[i] = other.m_data[i];
                }
                newData[other.m_size] = '\0';

                delete[] m_data;
                m_data = newData;
                m_size = other.m_size;
                return *this;
            }

            string& operator=(string&& other) {
                if (this == &other) {
                    return *this;
                }

                delete[] m_data;
                m_size = other.m_size;
                m_data = other.m_data;
                other.m_size = 0;
                other.m_data = nullptr;
                return *this;
            }

            string& operator=(const char* data) {
                if (data == nullptr) {
                    delete[] m_data;
                    m_size = 0;
                    m_data = new char[1];
                    m_data[0] = '\0';
                    return *this;
                }

                size_t len = 0;
                while (data[len] != '\0') {
                    ++len;
                }

                char* newData = new char[len + 1];
                for (size_t i = 0; i < len; ++i) {
                    newData[i] = data[i];
                }
                newData[len] = '\0';

                delete[] m_data;
                m_data = newData;
                m_size = len;
                return *this;
            }

            string operator+(const string& other) {
                string result(m_size + other.m_size);
                for (size_t i = 0; i < m_size; ++i) {
                    result.m_data[i] = m_data[i];
                }
                for (size_t i = 0; i < other.m_size; ++i) {
                    result.m_data[m_size + i] = other.m_data[i];
                }
                result.m_data[result.m_size] = '\0';
                return result;
            }

            string& operator+=(const string& other) {
                size_t newSize = m_size + other.m_size;
                char* newData = new char[newSize + 1];
                for (size_t i = 0; i < m_size; ++i) {
                    newData[i] = m_data[i];
                }
                for (size_t i = 0; i < other.m_size; ++i) {
                    newData[m_size + i] = other.m_data[i];
                }
                newData[newSize] = '\0';

                delete[] m_data;
                m_data = newData;
                m_size = newSize;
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

        };
};

#endif