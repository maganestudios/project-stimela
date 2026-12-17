#ifndef _stimela_array_hpp_
#define _stimela_array_hpp_

#include <stimela/standard.hpp>

namespace stimela {
    template <typename T>
    class array {
        private:

            size_t m_capacity;

            size_t m_length;

            T* m_element;

        protected:

            /* left blank */

        public:

            array() {
                m_length = 0;
                m_capacity = 0;
                m_element = nullptr;
            }

            ~array() {
                delete[] m_element;
                m_element = nullptr;
                m_length = 0;
                m_capacity = 0;
            }

            array(const array& other) {
                m_length = other.m_length;
                m_capacity = m_length * 2;
                if (m_capacity > 0) {
                    m_element = new T[m_capacity];
                    for (size_t i = 0; i < m_length; ++i) {
                        m_element[i] = other.m_element[i];
                    }
                } else {
                    m_element = nullptr;
                }
            }

            array(array&& other) noexcept {
                m_capacity = other.m_capacity;
                m_length = other.m_length;
                m_element = other.m_element;
                other.m_capacity = 0;
                other.m_length = 0;
                other.m_element = nullptr;
            }

            array(const size_t length) {
                m_length = length;
                m_capacity = m_length * 2;
                if (m_capacity > 0) {
                    m_element = new T[m_capacity];
                    for (size_t i = 0; i < m_length; ++i) {
                        m_element[i] = T();
                    }
                } else {
                    m_element = nullptr;
                }
            }

            array(std::initializer_list<T> i_list) {
                m_length = i_list.size();
                m_capacity = m_length * 2;
                if (m_capacity > 0) {
                    m_element = new T[m_capacity];
                    size_t i = 0;
                    for (const T& item : i_list) {
                        m_element[i++] = item;
                    }
                } else {
                    m_element = nullptr;
                }
            }

            T at(const size_t index) {
                if (index >= m_length) {
                    return T();
                }
                return m_element[index];
            }

            size_t capacity() {
                return m_capacity;
            }

            void capacity(const size_t capacity) {
                if (capacity == m_capacity) {
                    return;
                }
                size_t newLength = (m_length < capacity) ? m_length : capacity;
                T* newElements = (capacity > 0) ? new T[capacity] : nullptr;
                for (size_t i = 0; i < newLength; ++i) {
                    newElements[i] = m_element[i];
                }
                delete[] m_element;
                m_element = newElements;
                m_capacity = capacity;
                m_length = newLength;
            }

            array<T> concat(const array<T>& value) {
                array<T> result(m_length + value.m_length);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = m_element[i];
                }
                for (size_t i = 0; i < value.m_length; ++i) {
                    result.m_element[m_length + i] = value.m_element[i];
                }
                return result;
            }

            array<T> copyWithin(const size_t target, const size_t start, const size_t end) {
                array<T> result(*this);
                size_t t = (target > m_length) ? m_length : target;
                size_t s = (start > m_length) ? m_length : start;
                size_t e = (end > m_length) ? m_length : end;
                if (s >= e || t >= m_length) {
                    return result;
                }
                size_t count = e - s;
                if (count > m_length - t) {
                    count = m_length - t;
                }
                for (size_t i = 0; i < count; ++i) {
                    result.m_element[t + i] = m_element[s + i];
                }
                return result;
            }

            bool every(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return false;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (!callback(m_element[i], i)) {
                        return false;
                    }
                }
                return true;
            }

            array<T> fill(const T& target, const size_t start, const size_t end) {
                array<T> result(*this);
                size_t s = (start > m_length) ? m_length : start;
                size_t e = (end > m_length) ? m_length : end;
                for (size_t i = s; i < e; ++i) {
                    result.m_element[i] = target;
                }
                return result;
            }

            array<T> filter(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return array<T>();
                }
                size_t count = 0;
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        ++count;
                    }
                }
                array<T> result(count);
                size_t pos = 0;
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        result.m_element[pos++] = m_element[i];
                    }
                }
                return result;
            }

            T find(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return T();
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        return m_element[i];
                    }
                }
                return T();
            }

            size_t findIndex(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return static_cast<size_t>(-1);
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        return i;
                    }
                }
                return static_cast<size_t>(-1);
            }

            T findLast(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return T();
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    if (callback(m_element[idx], idx)) {
                        return m_element[idx];
                    }
                }
                return T();
            }

            size_t findLastIndex(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return static_cast<size_t>(-1);
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    if (callback(m_element[idx], idx)) {
                        return idx;
                    }
                }
                return static_cast<size_t>(-1);
            }

            void forEach(const void (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    callback(m_element[i], i);
                }
            }

            bool includes(const T& search, const size_t position) {
                if (position >= m_length) {
                    return false;
                }
                for (size_t i = position; i < m_length; ++i) {
                    if (m_element[i] == search) {
                        return true;
                    }
                }
                return false;
            }

            size_t indexOf(const T& search, const size_t position) {
                if (position >= m_length) {
                    return static_cast<size_t>(-1);
                }
                for (size_t i = position; i < m_length; ++i) {
                    if (m_element[i] == search) {
                        return i;
                    }
                }
                return static_cast<size_t>(-1);
            }

            array<T> lastIndexOf(const T& search, const size_t position) {
                if (m_length == 0) {
                    return array<T>();
                }
                size_t start = (position >= m_length) ? (m_length - 1) : position;
                for (size_t i = start + 1; i > 0; --i) {
                    size_t idx = i - 1;
                    if (m_element[idx] == search) {
                        array<T> result(1);
                        result.m_element[0] = static_cast<T>(idx);
                        return result;
                    }
                }
                return array<T>();
            }

            size_t length() {
                return m_length;
            }

            void length(const size_t length) {
                size_t newCapacity = length * 2;
                T* newElements = (newCapacity > 0) ? new T[newCapacity] : nullptr;
                size_t copyCount = (length < m_length) ? length : m_length;
                for (size_t i = 0; i < copyCount; ++i) {
                    newElements[i] = m_element[i];
                }
                for (size_t i = copyCount; i < length; ++i) {
                    newElements[i] = T();
                }
                delete[] m_element;
                m_element = newElements;
                m_length = length;
                m_capacity = newCapacity;
            }

            array<T> map(const T (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return array<T>();
                }
                array<T> result(m_length);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = callback(m_element[i], i);
                }
                return result;
            }

            template <typename U>
            U reduce(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial) {
                U accumulator = initial;
                if (callback == nullptr) {
                    return accumulator;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    accumulator = callback(accumulator, m_element[i], i);
                }
                return accumulator;
            }

            template <typename U>
            array<T> reduceRight(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial) {
                U accumulator = initial;
                if (callback != nullptr) {
                    for (size_t i = m_length; i > 0; --i) {
                        size_t idx = i - 1;
                        accumulator = callback(accumulator, m_element[idx], idx);
                    }
                }
                array<T> result(1);
                result.m_element[0] = static_cast<T>(accumulator);
                return result;
            }

            array<T> reverse() {
                array<T> result(m_length);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = m_element[m_length - 1 - i];
                }
                return result;
            }

            array<T> slice(const size_t start, const size_t end) {
                size_t s = (start > m_length) ? m_length : start;
                size_t e = (end > m_length) ? m_length : end;
                if (s >= e) {
                    return array<T>();
                }
                size_t len = e - s;
                array<T> result(len);
                for (size_t i = 0; i < len; ++i) {
                    result.m_element[i] = m_element[s + i];
                }
                return result;
            }

            bool some(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return false;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        return true;
                    }
                }
                return false;
            }

            array<T> sort(const bool (*callback)(const T& a, const T& b)) {
                array<T> result(*this);
                for (size_t i = 0; i < result.m_length; ++i) {
                    for (size_t j = 0; j + 1 < result.m_length - i; ++j) {
                        bool shouldSwap = false;
                        if (callback != nullptr) {
                            shouldSwap = callback(result.m_element[j + 1], result.m_element[j]);
                        } else {
                            shouldSwap = result.m_element[j + 1] < result.m_element[j];
                        }
                        if (shouldSwap) {
                            T temp = result.m_element[j];
                            result.m_element[j] = result.m_element[j + 1];
                            result.m_element[j + 1] = temp;
                        }
                    }
                }
                return result;
            }

            array<T> splice(const size_t start, const size_t count, const T& element) {
                size_t s = (start > m_length) ? m_length : start;
                size_t deleteCount = (count > m_length - s) ? (m_length - s) : count;
                size_t newLength = m_length - deleteCount + 1;
                array<T> result(newLength);
                size_t writePos = 0;
                for (size_t i = 0; i < s; ++i) {
                    result.m_element[writePos++] = m_element[i];
                }
                result.m_element[writePos++] = element;
                for (size_t i = s + deleteCount; i < m_length; ++i) {
                    result.m_element[writePos++] = m_element[i];
                }
                return result;
            }

            array<T> with(const size_t index, const T& element) {
                array<T> result(*this);
                if (index < m_length) {
                    result.m_element[index] = element;
                }
                return result;
            }

            array<T>& operator=(const array& other) {
                if (this != &other) {
                    size_t newLength = other.m_length;
                    size_t newCapacity = newLength * 2;
                    T* newElements = (newCapacity > 0) ? new T[newCapacity] : nullptr;
                    for (size_t i = 0; i < newLength; ++i) {
                        newElements[i] = other.m_element[i];
                    }
                    delete[] m_element;
                    m_element = newElements;
                    m_length = newLength;
                    m_capacity = newCapacity;
                }
                return *(this);
            }

            array<T>& operator=(array&& other) noexcept {
                if (this != &other) {
                    delete[] m_element;
                    m_capacity = other.m_capacity;
                    m_length = other.m_length;
                    m_element = other.m_element;
                    other.m_capacity = 0;
                    other.m_length = 0;
                    other.m_element = nullptr;
                }
                return *(this);
            }

            array<T>& operator=(const size_t length) {
                size_t newCapacity = length * 2;
                T* newElements = (newCapacity > 0) ? new T[newCapacity] : nullptr;
                for (size_t i = 0; i < length; ++i) {
                    newElements[i] = T();
                }
                delete[] m_element;
                m_element = newElements;
                m_length = length;
                m_capacity = newCapacity;
                return *(this);
            }

            array<T>& operator=(std::initializer_list<T> i_list) {
                size_t newLength = i_list.size();
                size_t newCapacity = newLength * 2;
                T* newElements = (newCapacity > 0) ? new T[newCapacity] : nullptr;
                size_t i = 0;
                for (const T& item : i_list) {
                    newElements[i++] = item;
                }
                delete[] m_element;
                m_element = newElements;
                m_length = newLength;
                m_capacity = newCapacity;
                return *(this);
            }

            T operator[](const size_t index) {
                if (index >= m_length) {
                    return T();
                }
                return m_element[index];
            }

            array<T> operator+(const array<T>& other) {
                array<T> result(m_length + other.m_length);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = m_element[i];
                }
                for (size_t i = 0; i < other.m_length; ++i) {
                    result.m_element[m_length + i] = other.m_element[i];
                }
                return result;
            }

            array<T>& operator+=(const array<T>& other) {
                size_t newLength = m_length + other.m_length;
                size_t newCapacity = newLength * 2;
                T* newElements = (newCapacity > 0) ? new T[newCapacity] : nullptr;
                for (size_t i = 0; i < m_length; ++i) {
                    newElements[i] = m_element[i];
                }
                for (size_t i = 0; i < other.m_length; ++i) {
                    newElements[m_length + i] = other.m_element[i];
                }
                delete[] m_element;
                m_element = newElements;
                m_length = newLength;
                m_capacity = newCapacity;
                return *(this);
            }

            bool operator==(const array<T>& other) {
                if (m_length != other.m_length) {
                    return false;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (m_element[i] != other.m_element[i]) {
                        return false;
                    }
                }
                return true;
            }

            bool operator!=(const array<T>& other) {
                if (m_length != other.m_length) {
                    return true;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (m_element[i] != other.m_element[i]) {
                        return true;
                    }
                }
                return false;
            }
    };
};

#endif