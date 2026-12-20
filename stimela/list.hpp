#ifndef _stimela_list_hpp_
#define _stimela_list_hpp_

#include <stimela/standard.hpp>

namespace stimela {
    template <typename t>
    class list {
        private:

            struct node_t {
                struct node_t* prev;
                t element;
                struct node_t* next;
            };

            size_t m_capacity;

            size_t m_length;

            struct node_t* m_head;

        protected:

            /* left blank */

        public:


            list() {
                m_capacity = 0;
                m_length = 0;
                m_head = nullptr;
            }

            list(const size_t length) {
                m_length = length;
                if (length == 0) {
                    m_capacity = 0;
                    m_head = nullptr;
                } else {
                    m_capacity = length * 2;
                    m_head = new node_t{ nullptr, t(), nullptr };
                    node_t* curr = m_head;
                    for (size_t i = 1; i < m_capacity; ++i) {
                        node_t* next_node = new node_t{ curr, t(), nullptr };
                        curr->next = next_node;
                        curr = next_node;
                    }
                }
            }

            list(const std::initializer_list<t>& initializer_list) {
                m_length = initializer_list.size();
                if (m_length == 0) {
                    m_capacity = 0;
                    m_head = nullptr;
                } else {
                    m_capacity = m_length * 2;
                    const t* it = initializer_list.begin();
                    m_head = new node_t{ nullptr, *it, nullptr };
                    ++it;
                    node_t* curr = m_head;
                    for (size_t i = 1; i < m_capacity; ++i) {
                        node_t* next_node = new node_t{ curr, (i < m_length ? *it : t()), nullptr };
                        if (i < m_length) {
                            ++it;
                        }
                        curr->next = next_node;
                        curr = next_node;
                    }
                }
            }

            list(const list& other) {
                m_length = other.m_length;
                m_capacity = other.m_capacity;
                if (m_capacity == 0 || other.m_head == nullptr) {
                    m_capacity = 0;
                    m_length = 0;
                    m_head = nullptr;
                } else {
                    node_t* src = other.m_head;
                    m_head = new node_t{ nullptr, (m_length > 0 ? src->element : t()), nullptr };
                    node_t* dst = m_head;
                    src = src->next;
                    for (size_t i = 1; i < m_capacity; ++i) {
                        t val = (i < m_length && src != nullptr) ? src->element : t();
                        node_t* next_node = new node_t{ dst, val, nullptr };
                        dst->next = next_node;
                        dst = next_node;
                        if (src != nullptr) {
                            src = src->next;
                        }
                    }
                }
            }

            list(list&& other) {
                m_capacity = other.m_capacity;
                m_length = other.m_length;
                m_head = other.m_head;
                other.m_capacity = 0;
                other.m_length = 0;
                other.m_head = nullptr;
            }

            ~list() {
                node_t* curr = m_head;
                while (curr != nullptr) {
                    node_t* next = curr->next;
                    delete curr;
                    curr = next;
                }
                m_head = nullptr;
                m_length = 0;
                m_capacity = 0;
            }

            t at(const size_t index) {
                if (index >= m_length || m_head == nullptr) {
                    return t();
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < index; ++i) {
                    curr = curr->next;
                }
                return curr->element;
            }

            size_t capacity() {
                return m_capacity;
            }

            void capacity(const size_t capacity) {
                if (capacity == m_capacity) {
                    return;
                }
                if (capacity == 0) {
                    node_t* curr = m_head;
                    while (curr != nullptr) {
                        node_t* next = curr->next;
                        delete curr;
                        curr = next;
                    }
                    m_head = nullptr;
                    m_capacity = 0;
                    m_length = 0;
                    return;
                }
                if (capacity > m_capacity) {
                    if (m_head == nullptr) {
                        m_head = new node_t{ nullptr, t(), nullptr };
                        node_t* curr = m_head;
                        for (size_t i = 1; i < capacity; ++i) {
                            node_t* next_node = new node_t{ curr, t(), nullptr };
                            curr->next = next_node;
                            curr = next_node;
                        }
                    } else {
                        node_t* tail = m_head;
                        while (tail->next != nullptr) {
                            tail = tail->next;
                        }
                        for (size_t i = m_capacity; i < capacity; ++i) {
                            node_t* next_node = new node_t{ tail, t(), nullptr };
                            tail->next = next_node;
                            tail = next_node;
                        }
                    }
                    m_capacity = capacity;
                } else {
                    node_t* new_tail = m_head;
                    for (size_t i = 1; i < capacity; ++i) {
                        new_tail = new_tail->next;
                    }
                    node_t* curr = new_tail->next;
                    new_tail->next = nullptr;
                    while (curr != nullptr) {
                        node_t* next = curr->next;
                        delete curr;
                        curr = next;
                    }
                    m_capacity = capacity;
                    if (m_length > capacity) {
                        m_length = capacity;
                    }
                }
            }

            list<t> concat(const list<t>& value) {
                size_t total = m_length + value.m_length;
                list<t> result(total);
                node_t* dst = result.m_head;
                node_t* src = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                src = value.m_head;
                for (size_t i = 0; i < value.m_length; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                return result;
            }

            list<t> copy_within(const size_t target, const size_t start, const size_t end) {
                size_t t_idx = target > m_length ? m_length : target;
                size_t s = start > m_length ? m_length : start;
                size_t e = end > m_length ? m_length : end;
                if (t_idx < m_length && s < e) {
                    size_t count = e - s;
                    if (t_idx + count > m_length) {
                        count = m_length - t_idx;
                    }
                    if (t_idx > s && t_idx < s + count) {
                        node_t* dst = m_head;
                        for (size_t i = 0; i < t_idx + count - 1; ++i) {
                            dst = dst->next;
                        }
                        node_t* src = m_head;
                        for (size_t i = 0; i < s + count - 1; ++i) {
                            src = src->next;
                        }
                        for (size_t i = 0; i < count; ++i) {
                            dst->element = src->element;
                            dst = dst->prev;
                            src = src->prev;
                        }
                    } else {
                        node_t* dst = m_head;
                        for (size_t i = 0; i < t_idx; ++i) {
                            dst = dst->next;
                        }
                        node_t* src = m_head;
                        for (size_t i = 0; i < s; ++i) {
                            src = src->next;
                        }
                        for (size_t i = 0; i < count; ++i) {
                            dst->element = src->element;
                            dst = dst->next;
                            src = src->next;
                        }
                    }
                }
                return list<t>(*this);
            }

            bool every(const bool (*callback)(const t& element, size_t index)) {
                if (m_length == 0) {
                    return true;
                }
                if (callback == nullptr) {
                    return false;
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    if (!callback(curr->element, i)) {
                        return false;
                    }
                    curr = curr->next;
                }
                return true;
            }

            list<t> fill(const t& target, const size_t start, const size_t end) {
                size_t s = start > m_length ? m_length : start;
                size_t e = end > m_length ? m_length : end;
                if (s < e) {
                    node_t* curr = m_head;
                    for (size_t i = 0; i < s; ++i) {
                        curr = curr->next;
                    }
                    for (size_t i = s; i < e; ++i) {
                        curr->element = target;
                        curr = curr->next;
                    }
                }
                return list<t>(*this);
            }

            list<t> filter(const bool (*callback)(const t& element, size_t index)) {
                list<t> result;
                if (callback == nullptr || m_length == 0) {
                    return result;
                }
                node_t* curr = m_head;
                node_t* write_ptr = nullptr;
                node_t* tail_ptr = nullptr;
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(curr->element, i)) {
                        if (result.m_length >= result.m_capacity) {
                            size_t new_cap = (result.m_length + 1) * 2;
                            size_t add_count = new_cap - result.m_capacity;
                            for (size_t k = 0; k < add_count; ++k) {
                                node_t* new_node = new node_t{ tail_ptr, t(), nullptr };
                                if (result.m_head == nullptr) {
                                    result.m_head = new_node;
                                    write_ptr = new_node;
                                    tail_ptr = new_node;
                                } else {
                                    tail_ptr->next = new_node;
                                    if (write_ptr == nullptr) {
                                        write_ptr = new_node;
                                    }
                                    tail_ptr = new_node;
                                }
                            }
                            result.m_capacity = new_cap;
                        }
                        write_ptr->element = curr->element;
                        write_ptr = write_ptr->next;
                        ++result.m_length;
                    }
                    curr = curr->next;
                }
                return result;
            }

            t find(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return t();
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(curr->element, i)) {
                        return curr->element;
                    }
                    curr = curr->next;
                }
                return t();
            }

            size_t find_index(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return static_cast<size_t>(-1);
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(curr->element, i)) {
                        return i;
                    }
                    curr = curr->next;
                }
                return static_cast<size_t>(-1);
            }

            t find_last(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr || m_length == 0) {
                    return t();
                }
                node_t* curr = m_head;
                for (size_t i = 1; i < m_length; ++i) {
                    curr = curr->next;
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    if (callback(curr->element, idx)) {
                        return curr->element;
                    }
                    curr = curr->prev;
                }
                return t();
            }

            size_t find_last_index(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr || m_length == 0) {
                    return static_cast<size_t>(-1);
                }
                node_t* curr = m_head;
                for (size_t i = 1; i < m_length; ++i) {
                    curr = curr->next;
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    if (callback(curr->element, idx)) {
                        return idx;
                    }
                    curr = curr->prev;
                }
                return static_cast<size_t>(-1);
            }

            void for_each(const void (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return;
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    callback(curr->element, i);
                    curr = curr->next;
                }
            }

            bool includes(const t& search, const size_t position) {
                if (position >= m_length) {
                    return false;
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < position; ++i) {
                    curr = curr->next;
                }
                for (size_t i = position; i < m_length; ++i) {
                    if (curr->element == search) {
                        return true;
                    }
                    curr = curr->next;
                }
                return false;
            }

            size_t index_of(const t& search, const size_t position) {
                if (position >= m_length) {
                    return static_cast<size_t>(-1);
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < position; ++i) {
                    curr = curr->next;
                }
                for (size_t i = position; i < m_length; ++i) {
                    if (curr->element == search) {
                        return i;
                    }
                    curr = curr->next;
                }
                return static_cast<size_t>(-1);
            }

            size_t last_index_of(const t& search, const size_t position) {
                if (m_length == 0) {
                    return static_cast<size_t>(-1);
                }
                size_t start = position < m_length ? position : m_length - 1;
                node_t* curr = m_head;
                for (size_t i = 0; i < start; ++i) {
                    curr = curr->next;
                }
                for (size_t i = start + 1; i > 0; --i) {
                    size_t idx = i - 1;
                    if (curr->element == search) {
                        return idx;
                    }
                    curr = curr->prev;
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
                    node_t* curr = m_head;
                    while (curr != nullptr) {
                        node_t* next = curr->next;
                        delete curr;
                        curr = next;
                    }
                    m_head = nullptr;
                    m_length = 0;
                    m_capacity = 0;
                    return;
                }
                if (length > m_capacity) {
                    size_t new_cap = length * 2;
                    if (m_head == nullptr) {
                        m_head = new node_t{ nullptr, t(), nullptr };
                        node_t* curr = m_head;
                        for (size_t i = 1; i < new_cap; ++i) {
                            node_t* next_node = new node_t{ curr, t(), nullptr };
                            curr->next = next_node;
                            curr = next_node;
                        }
                    } else {
                        node_t* curr = m_head;
                        for (size_t i = 0; i < m_capacity - 1; ++i) {
                            if (i >= m_length) {
                                curr->element = t();
                            }
                            curr = curr->next;
                        }
                        if (m_capacity - 1 >= m_length) {
                            curr->element = t();
                        }
                        for (size_t i = m_capacity; i < new_cap; ++i) {
                            node_t* next_node = new node_t{ curr, t(), nullptr };
                            curr->next = next_node;
                            curr = next_node;
                        }
                    }
                    m_capacity = new_cap;
                    m_length = length;
                } else if (length * 4 <= m_capacity) {
                    size_t new_cap = length * 2;
                    node_t* new_tail = m_head;
                    for (size_t i = 1; i < new_cap; ++i) {
                        new_tail = new_tail->next;
                    }
                    node_t* curr = new_tail->next;
                    new_tail->next = nullptr;
                    while (curr != nullptr) {
                        node_t* next = curr->next;
                        delete curr;
                        curr = next;
                    }
                    m_capacity = new_cap;
                    m_length = length;
                } else {
                    if (length > m_length) {
                        node_t* curr = m_head;
                        for (size_t i = 0; i < m_length; ++i) {
                            curr = curr->next;
                        }
                        for (size_t i = m_length; i < length; ++i) {
                            curr->element = t();
                            curr = curr->next;
                        }
                    }
                    m_length = length;
                }
            }

            list<t> map(const t (*callback)(const t& element, size_t index)) {
                if (callback == nullptr || m_length == 0) {
                    return list<t>();
                }
                list<t> result(m_length);
                node_t* src = m_head;
                node_t* dst = result.m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    dst->element = callback(src->element, i);
                    src = src->next;
                    dst = dst->next;
                }
                return result;
            }

            template <typename u>
            u reduce(const u (*callback)(const u& accumulator, const t& element, const size_t index), const u& initial) {
                u accumulator = initial;
                if (callback == nullptr) {
                    return accumulator;
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    accumulator = callback(accumulator, curr->element, i);
                    curr = curr->next;
                }
                return accumulator;
            }

            template <typename u>
            u reduce_right(const u (*callback)(const u& accumulator, const t& element, const size_t index), const u& initial) {
                u accumulator = initial;
                if (callback == nullptr || m_length == 0) {
                    return accumulator;
                }
                node_t* curr = m_head;
                for (size_t i = 1; i < m_length; ++i) {
                    curr = curr->next;
                }
                for (size_t i = m_length; i > 0; --i) {
                    size_t idx = i - 1;
                    accumulator = callback(accumulator, curr->element, idx);
                    curr = curr->prev;
                }
                return accumulator;
            }

            list<t> reverse() {
                if (m_length > 1) {
                    node_t* left = m_head;
                    node_t* right = m_head;
                    for (size_t i = 1; i < m_length; ++i) {
                        right = right->next;
                    }
                    for (size_t i = 0; i < m_length / 2; ++i) {
                        t temp = left->element;
                        left->element = right->element;
                        right->element = temp;
                        left = left->next;
                        right = right->prev;
                    }
                }
                return list<t>(*this);
            }

            list<t> slice(const size_t start, const size_t end) {
                size_t s = start > m_length ? m_length : start;
                size_t e = end > m_length ? m_length : end;
                if (s >= e) {
                    return list<t>();
                }
                list<t> result(e - s);
                node_t* src = m_head;
                for (size_t i = 0; i < s; ++i) {
                    src = src->next;
                }
                node_t* dst = result.m_head;
                for (size_t i = 0; i < result.m_length; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                return result;
            }

            bool some(const bool (*callback)(const t& element, size_t index)) {
                if (callback == nullptr) {
                    return false;
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    if (callback(curr->element, i)) {
                        return true;
                    }
                    curr = curr->next;
                }
                return false;
            }

            list<t> sort(const bool (*callback)(const t& a, const t& b)) {
                if (callback == nullptr || m_length <= 1) {
                    return list<t>(*this);
                }
                t* arr = new t[m_length];
                t* temp = new t[m_length];
                node_t* curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    arr[i] = curr->element;
                    curr = curr->next;
                }
                for (size_t width = 1; width < m_length; width *= 2) {
                    for (size_t i = 0; i < m_length; i += 2 * width) {
                        size_t left = i;
                        size_t mid = i + width < m_length ? i + width : m_length;
                        size_t right = i + 2 * width < m_length ? i + 2 * width : m_length;
                        size_t l = left;
                        size_t r = mid;
                        size_t k = left;
                        while (l < mid && r < right) {
                            if (callback(arr[r], arr[l])) {
                                temp[k++] = arr[r++];
                            } else {
                                temp[k++] = arr[l++];
                            }
                        }
                        while (l < mid) {
                            temp[k++] = arr[l++];
                        }
                        while (r < right) {
                            temp[k++] = arr[r++];
                        }
                        for (size_t j = left; j < right; ++j) {
                            arr[j] = temp[j];
                        }
                    }
                }
                curr = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    curr->element = arr[i];
                    curr = curr->next;
                }
                delete[] arr;
                delete[] temp;
                return list<t>(*this);
            }

            template <typename... Args>
            list<t> splice(const size_t start, const size_t count, const Args&... value) {
                const size_t insert_count = sizeof...(Args);
                size_t s = start > m_length ? m_length : start;
                size_t del_count = count > m_length - s ? m_length - s : count;
                size_t tail_count = m_length - (s + del_count);
                size_t new_length = m_length - del_count + insert_count;

                if (new_length == 0) {
                    return list<t>();
                }

                list<t> result(new_length);
                node_t* dst = result.m_head;
                node_t* src = m_head;

                for (size_t i = 0; i < s; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }

                for (size_t i = 0; i < del_count; ++i) {
                    src = src->next;
                }

                if constexpr (sizeof...(Args) > 0) {
                    t inserted[insert_count] = { static_cast<t>(value)... };
                    for (size_t i = 0; i < insert_count; ++i) {
                        dst->element = inserted[i];
                        dst = dst->next;
                    }
                }

                for (size_t i = 0; i < tail_count; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }

                return result;
            }

            list<t> with(const size_t index, const t& element) {
                list<t> result(*this);
                if (index < result.m_length) {
                    node_t* curr = result.m_head;
                    for (size_t i = 0; i < index; ++i) {
                        curr = curr->next;
                    }
                    curr->element = element;
                }
                return result;
            }

            list<t> operator+(const list<t>& other) {
                size_t total = m_length + other.m_length;
                list<t> result(total);
                node_t* dst = result.m_head;
                node_t* src = m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                src = other.m_head;
                for (size_t i = 0; i < other.m_length; ++i) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                return result;
            }

            list<t>& operator=(const list& other) {
                if (this == &other) {
                    return *this;
                }
                node_t* new_head = nullptr;
                if (other.m_capacity > 0 && other.m_head != nullptr) {
                    node_t* src = other.m_head;
                    new_head = new node_t{ nullptr, (other.m_length > 0 ? src->element : t()), nullptr };
                    node_t* dst = new_head;
                    src = src->next;
                    for (size_t i = 1; i < other.m_capacity; ++i) {
                        t val = (i < other.m_length && src != nullptr) ? src->element : t();
                        node_t* next_node = new node_t{ dst, val, nullptr };
                        dst->next = next_node;
                        dst = next_node;
                        if (src != nullptr) {
                            src = src->next;
                        }
                    }
                }
                node_t* curr = m_head;
                while (curr != nullptr) {
                    node_t* next = curr->next;
                    delete curr;
                    curr = next;
                }
                m_head = new_head;
                m_length = other.m_length;
                m_capacity = other.m_capacity;
                return *this;
            }

            list<t>& operator=(list&& other) {
                if (this == &other) {
                    return *this;
                }
                node_t* curr = m_head;
                while (curr != nullptr) {
                    node_t* next = curr->next;
                    delete curr;
                    curr = next;
                }
                m_head = other.m_head;
                m_length = other.m_length;
                m_capacity = other.m_capacity;
                other.m_head = nullptr;
                other.m_length = 0;
                other.m_capacity = 0;
                return *this;
            }

            list<t>& operator+=(const list<t>& other) {
                if (other.m_length == 0) {
                    return *this;
                }
                size_t old_len = m_length;
                size_t other_len = other.m_length;
                size_t new_len = old_len + other_len;
                if (new_len > m_capacity) {
                    size_t new_cap = new_len * 2;
                    node_t* new_head = new node_t{ nullptr, t(), nullptr };
                    node_t* dst = new_head;
                    for (size_t i = 1; i < new_cap; ++i) {
                        node_t* next_node = new node_t{ dst, t(), nullptr };
                        dst->next = next_node;
                        dst = next_node;
                    }
                    dst = new_head;
                    node_t* src = m_head;
                    for (size_t i = 0; i < old_len; ++i) {
                        dst->element = src->element;
                        dst = dst->next;
                        src = src->next;
                    }
                    src = other.m_head;
                    for (size_t i = 0; i < other_len; ++i) {
                        dst->element = src->element;
                        dst = dst->next;
                        src = src->next;
                    }
                    node_t* curr = m_head;
                    while (curr != nullptr) {
                        node_t* next = curr->next;
                        delete curr;
                        curr = next;
                    }
                    m_head = new_head;
                    m_capacity = new_cap;
                    m_length = new_len;
                } else {
                    node_t* dst = m_head;
                    for (size_t i = 0; i < old_len; ++i) {
                        dst = dst->next;
                    }
                    node_t* src = other.m_head;
                    for (size_t i = 0; i < other_len; ++i) {
                        dst->element = src->element;
                        dst = dst->next;
                        src = src->next;
                    }
                    m_length = new_len;
                }
                return *this;
            }

            bool operator==(const list<t>& other) {
                if (m_length != other.m_length) {
                    return false;
                }
                node_t* a = m_head;
                node_t* b = other.m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    if (!(a->element == b->element)) {
                        return false;
                    }
                    a = a->next;
                    b = b->next;
                }
                return true;
            }

            bool operator!=(const list<t>& other) {
                if (m_length != other.m_length) {
                    return true;
                }
                node_t* a = m_head;
                node_t* b = other.m_head;
                for (size_t i = 0; i < m_length; ++i) {
                    if (!(a->element == b->element)) {
                        return true;
                    }
                    a = a->next;
                    b = b->next;
                }
                return false;
            }

            t operator[](const size_t index) {
                if (index >= m_length || m_head == nullptr) {
                    return t();
                }
                node_t* curr = m_head;
                for (size_t i = 0; i < index; ++i) {
                    curr = curr->next;
                }
                return curr->element;
            }

    };
};

#endif