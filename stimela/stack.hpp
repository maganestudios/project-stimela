#ifndef _stimela_stack_hpp_
#define _stimela_stack_hpp_

#include <stimela/standard.hpp>

namespace stimela {
    template <typename t>
    class stack {
        private:

            size_t m_capacity;

            size_t m_length;

            t* m_element;

        protected:

            /* left blank */

        public:


            stack() {
                m_capacity = 0;
                m_length = 0;
                m_element = nullptr;
            }

            stack(const size_t length) {
                m_length = length;
                if (length == 0) {
                    m_capacity = 0;
                    m_element = nullptr;
                } else {
                    m_capacity = length * 2;
                    m_element = new t[m_capacity]();
                }
            }

            stack(const std::initializer_list<t>& initializer_list) {
                m_length = initializer_list.size();
                if (m_length == 0) {
                    m_capacity = 0;
                    m_element = nullptr;
                } else {
                    m_capacity = m_length * 2;
                    m_element = new t[m_capacity];
                    size_t i = 0;
                    for (const t* it = initializer_list.begin(); it != initializer_list.end(); ++it) {
                        m_element[i++] = *it;
                    }
                }
            }

            stack(const stack& other) {
                m_length = other.m_length;
                m_capacity = other.m_capacity;
                if (m_capacity == 0) {
                    m_element = nullptr;
                } else {
                    m_element = new t[m_capacity];
                    for (size_t i = 0; i < m_length; ++i) {
                        m_element[i] = other.m_element[i];
                    }
                }
            }

            stack(stack&& other) {
                m_capacity = other.m_capacity;
                m_length = other.m_length;
                m_element = other.m_element;
                other.m_capacity = 0;
                other.m_length = 0;
                other.m_element = nullptr;
            }

            ~stack() {
                delete[] m_element;
                m_element = nullptr;
                m_length = 0;
                m_capacity = 0;
            }

            t at(const size_t index) {
                if (index >= m_length || m_element == nullptr) {
                    return t();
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
                if (capacity == 0) {
                    delete[] m_element;
                    m_element = nullptr;
                    m_capacity = 0;
                    m_length = 0;
                    return;
                }
                t* new_element = new t[capacity]();
                size_t copy_len = m_length < capacity ? m_length : capacity;
                for (size_t i = 0; i < copy_len; ++i) {
                    new_element[i] = m_element[i];
                }
                delete[] m_element;
                m_element = new_element;
                m_capacity = capacity;
                m_length = copy_len;
            }

            stack<t> concat(const stack<t>& value) {
                size_t total = m_length + value.m_length;
                stack<t> result(total);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = m_element[i];
                }
                for (size_t i = 0; i < value.m_length; ++i) {
                    result.m_element[m_length + i] = value.m_element[i];
                }
                return result;
            }

            stack<t> copy_within(const size_t value, const size_t start, const size_t end) {
                size_t target = value > m_length ? m_length : value;
                size_t s = start > m_length ? m_length : start;
                size_t e = end > m_length ? m_length : end;
                if (target < m_length && s < e) {
                    size_t count = e - s;
                    if (target + count > m_length) {
                        count = m_length - target;
                    }
                    if (target > s && target < s + count) {
                        for (size_t i = count; i > 0; --i) {
                            m_element[target + i - 1] = m_element[s + i - 1];
                        }
                    } else {
                        for (size_t i = 0; i < count; ++i) {
                            m_element[target + i] = m_element[s + i];
                        }
                    }
                }
                return stack<t>(*this);
            }

            bool every(const bool (*callback)(const t& element, size_t index)) {
                if (m_length == 0) {
                    return true;
                }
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

            stack<t> fill(const t& value, const size_t start, const size_t end) {
                size_t s = start > m_length ? m_length : start;
                size_t e = end > m_length ? m_length : end;
                for (size_t i = s; i < e; ++i) {
                    m_element[i] = value;
                }
                return stack<t>(*this);
            }

            stack<t> filter(const bool (*callback)(const t& element, size_t index)) {
                stack<t> result;
                if (callback == nullptr) {
                    return result;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        if (result.m_length >= result.m_capacity) {
                            size_t new_cap = (result.m_length + 1) * 2;
                            t* new_element = new t[new_cap];
                            for (size_t j = 0; j < result.m_length; ++j) {
                                new_element[j] = result.m_element[j];
                            }
                            delete[] result.m_element;
                            result.m_element = new_element;
                            result.m_capacity = new_cap;
                        }
                        result.m_element[result.m_length++] = m_element[i];
                    }
                }
                return result;
            }

            t find(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return t();
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(m_element[i], i)) {
                        return m_element[i];
                    }
                }
                return t();
            }

            size_t find_index(const bool (*callback)(const t& element, size_t index)) {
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

            t find_last(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return t();
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    if (callback(m_element[idx], idx)) {
                        return m_element[idx];
                    }
                }
                return t();
            }

            size_t find_last_index(const bool (*callback)(const t& element, size_t index)) {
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

            void for_each(const void (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    callback(m_element[i], i);
                }
            }

            bool includes(const t& search, const size_t position) {
                for (size_t i = position; i < m_length; ++i) {
                    if (m_element[i] == search) {
                        return true;
                    }
                }
                return false;
            }

            size_t index_of(const t& search, const size_t position) {
                for (size_t i = position; i < m_length; ++i) {
                    if (m_element[i] == search) {
                        return i;
                    }
                }
                return static_cast<size_t>(-1);
            }

            size_t last_index_of(const t& search, const size_t position) {
                if (m_length == 0) {
                    return static_cast<size_t>(-1);
                }
                size_t start = position < m_length ? position : m_length - 1;
                for (size_t i = start + 1; i > 0; --i) {
                    size_t idx = i - 1;
                    if (m_element[idx] == search) {
                        return idx;
                    }
                }
                return static_cast<size_t>(-1);
            }

            size_t length() {
                return m_length;
            }

            void length(const size_t length) {
                if (length == m_length) {
                    return;
                }
                if (length == 0) {
                    delete[] m_element;
                    m_element = nullptr;
                    m_length = 0;
                    m_capacity = 0;
                    return;
                }
                if (length > m_capacity || length * 4 <= m_capacity) {
                    size_t new_cap = length * 2;
                    t* new_element = new t[new_cap]();
                    size_t copy_len = m_length < length ? m_length : length;
                    for (size_t i = 0; i < copy_len; ++i) {
                        new_element[i] = m_element[i];
                    }
                    delete[] m_element;
                    m_element = new_element;
                    m_capacity = new_cap;
                    m_length = length;
                } else {
                    for (size_t i = m_length; i < length; ++i) {
                        m_element[i] = t();
                    }
                    m_length = length;
                }
            }

            stack<t> map(const t (*callback)(const t& element, size_t index)) {
                if (callback == nullptr || m_length == 0) {
                    return stack<t>();
                }
                stack<t> result(m_length);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = callback(m_element[i], i);
                }
                return result;
            }

            t pop() {
                if (m_length == 0 || m_element == nullptr) {
                    return t();
                }
                t popped = m_element[m_length - 1];
                --m_length;
                if (m_length == 0) {
                    delete[] m_element;
                    m_element = nullptr;
                    m_capacity = 0;
                } else if (m_length * 4 <= m_capacity) {
                    size_t new_cap = m_length * 2;
                    t* new_element = new t[new_cap];
                    for (size_t i = 0; i < m_length; ++i) {
                        new_element[i] = m_element[i];
                    }
                    delete[] m_element;
                    m_element = new_element;
                    m_capacity = new_cap;
                }
                return popped;
            }

            void push(const t& value) {
                if (m_length >= m_capacity) {
                    size_t new_cap = (m_length + 1) * 2;
                    t* new_element = new t[new_cap];
                    for (size_t i = 0; i < m_length; ++i) {
                        new_element[i] = m_element[i];
                    }
                    new_element[m_length] = value;
                    delete[] m_element;
                    m_element = new_element;
                    m_capacity = new_cap;
                    ++m_length;
                } else {
                    m_element[m_length++] = value;
                }
            }

            template <typename u>
            u reduce(const u (*callback)(const u& accumulator, const t& element, const size_t index), const u& initial) {
                u accumulator = initial;
                if (callback == nullptr) {
                    return accumulator;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    accumulator = callback(accumulator, m_element[i], i);
                }
                return accumulator;
            }

            template <typename u>
            u reduce_right(const u (*callback)(const u& accumulator, const t& element, const size_t index), const u& initial) {
                u accumulator = initial;
                if (callback == nullptr) {
                    return accumulator;
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    accumulator = callback(accumulator, m_element[idx], idx);
                }
                return accumulator;
            }

            stack<t> reverse() {
                for (size_t i = 0; i < m_length / 2; ++i) {
                    t temp = m_element[i];
                    m_element[i] = m_element[m_length - 1 - i];
                    m_element[m_length - 1 - i] = temp;
                }
                return stack<t>(*this);
            }

            stack<t> slice(const size_t start, const size_t end) {
                size_t s = start > m_length ? m_length : start;
                size_t e = end > m_length ? m_length : end;
                if (s >= e) {
                    return stack<t>();
                }
                stack<t> result(e - s);
                for (size_t i = 0; i < result.m_length; ++i) {
                    result.m_element[i] = m_element[s + i];
                }
                return result;
            }

            bool some(const bool (*callback)(const t& element, size_t index)) {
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

            stack<t> sort(const bool (*callback)(const t& a, const t& b)) {
                if (callback == nullptr || m_length <= 1) {
                    return stack<t>(*this);
                }
                t* temp = new t[m_length];
                for (size_t width = 1; width < m_length; width *= 2) {
                    for (size_t i = 0; i < m_length; i += 2 * width) {
                        size_t left = i;
                        size_t mid = i + width < m_length ? i + width : m_length;
                        size_t right = i + 2 * width < m_length ? i + 2 * width : m_length;
                        size_t l = left;
                        size_t r = mid;
                        size_t k = left;
                        while (l < mid && r < right) {
                            if (callback(m_element[r], m_element[l])) {
                                temp[k++] = m_element[r++];
                            } else {
                                temp[k++] = m_element[l++];
                            }
                        }
                        while (l < mid) {
                            temp[k++] = m_element[l++];
                        }
                        while (r < right) {
                            temp[k++] = m_element[r++];
                        }
                        for (size_t j = left; j < right; ++j) {
                            m_element[j] = temp[j];
                        }
                    }
                }
                delete[] temp;
                return stack<t>(*this);
            }

            template <typename... Args>
            stack<t> splice(const size_t start, const size_t count, const Args&... value) {
                const size_t insert_count = sizeof...(Args);
                size_t s = start > m_length ? m_length : start;
                size_t del_count = count > m_length - s ? m_length - s : count;
                size_t tail_count = m_length - (s + del_count);
                size_t new_length = s + insert_count + tail_count;

                if (new_length == 0) {
                    return stack<t>();
                }

                stack<t> result(new_length);
                for (size_t i = 0; i < s; ++i) {
                    result.m_element[i] = m_element[i];
                }

                if constexpr (sizeof...(Args) > 0) {
                    t inserted[sizeof...(Args)] = { static_cast<t>(value)... };
                    for (size_t i = 0; i < insert_count; ++i) {
                        result.m_element[s + i] = inserted[i];
                    }
                }

                for (size_t i = 0; i < tail_count; ++i) {
                    result.m_element[s + insert_count + i] = m_element[s + del_count + i];
                }

                return result;
            }

            stack<t> with(const size_t index, const t& element) {
                stack<t> result(*this);
                if (index < result.m_length) {
                    result.m_element[index] = element;
                }
                return result;
            }

            stack<t> operator+(const stack<t>& other) {
                size_t total = m_length + other.m_length;
                stack<t> result(total);
                for (size_t i = 0; i < m_length; ++i) {
                    result.m_element[i] = m_element[i];
                }
                for (size_t i = 0; i < other.m_length; ++i) {
                    result.m_element[m_length + i] = other.m_element[i];
                }
                return result;
            }

            stack<t>& operator=(const stack& other) {
                if (this == &other) {
                    return *this;
                }
                t* new_element = nullptr;
                if (other.m_capacity > 0) {
                    new_element = new t[other.m_capacity];
                    for (size_t i = 0; i < other.m_length; ++i) {
                        new_element[i] = other.m_element[i];
                    }
                }
                delete[] m_element;
                m_element = new_element;
                m_length = other.m_length;
                m_capacity = other.m_capacity;
                return *this;
            }

            stack<t>& operator=(stack&& other) {
                if (this == &other) {
                    return *this;
                }
                delete[] m_element;
                m_element = other.m_element;
                m_length = other.m_length;
                m_capacity = other.m_capacity;
                other.m_element = nullptr;
                other.m_length = 0;
                other.m_capacity = 0;
                return *this;
            }

            stack<t>& operator+=(const stack<t>& other) {
                if (other.m_length == 0) {
                    return *this;
                }
                size_t old_len = m_length;
                size_t other_len = other.m_length;
                size_t new_len = old_len + other_len;
                if (new_len > m_capacity) {
                    size_t new_cap = new_len * 2;
                    t* new_element = new t[new_cap];
                    for (size_t i = 0; i < old_len; ++i) {
                        new_element[i] = m_element[i];
                    }
                    for (size_t i = 0; i < other_len; ++i) {
                        new_element[old_len + i] = other.m_element[i];
                    }
                    delete[] m_element;
                    m_element = new_element;
                    m_capacity = new_cap;
                    m_length = new_len;
                } else {
                    for (size_t i = 0; i < other_len; ++i) {
                        m_element[old_len + i] = other.m_element[i];
                    }
                    m_length = new_len;
                }
                return *this;
            }

            bool operator==(const stack<t>& other) {
                if (m_length != other.m_length) {
                    return false;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (!(m_element[i] == other.m_element[i])) {
                        return false;
                    }
                }
                return true;
            }

            bool operator!=(const stack<t>& other) {
                if (m_length != other.m_length) {
                    return true;
                }
                for (size_t i = 0; i < m_length; ++i) {
                    if (!(m_element[i] == other.m_element[i])) {
                        return true;
                    }
                }
                return false;
            }

            t& operator[](const size_t index) {
                return m_element[index];
            }

    };
};

#endif