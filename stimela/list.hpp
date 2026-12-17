#ifndef _stimela_list_hpp_
#define _stimela_list_hpp_

#include <initializer_list>
#include <stimela/standard.hpp>

namespace stimela {
    template <typename T>
    class list {
        private:

            struct node {
                struct node* prev;
                T element;
                struct node* next;
            };

            size_t m_capacity;

            size_t m_length;

            node* m_head;

        protected:

            /* left blank */

        public:

            list() {
                m_capacity = 0;
                m_length = 0;
                m_head = nullptr;
            }

            ~list() {
                node* current = m_head;
                while (current != nullptr) {
                    node* next = current->next;
                    delete current;
                    current = next;
                }
                m_head = nullptr;
                m_length = 0;
                m_capacity = 0;
            }

            list(const list& other) {
                m_head = nullptr;
                m_length = 0;
                m_capacity = 0;
                node* src = other.m_head;
                node* tail = nullptr;
                while (src != nullptr) {
                    node* newNode = new node{tail, src->element, nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                    src = src->next;
                    ++m_length;
                }
                m_capacity = m_length * 2;
            }

            list(list&& other) noexcept {
                m_capacity = other.m_capacity;
                m_length = other.m_length;
                m_head = other.m_head;
                other.m_capacity = 0;
                other.m_length = 0;
                other.m_head = nullptr;
            }

            list(const size_t length) {
                m_head = nullptr;
                m_length = length;
                m_capacity = m_length * 2;
                node* tail = nullptr;
                for (size_t i = 0; i < m_length; ++i) {
                    node* newNode = new node{tail, T(), nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                }
            }

            list(std::initializer_list<T> i_list) {
                m_head = nullptr;
                m_length = i_list.size();
                m_capacity = m_length * 2;
                node* tail = nullptr;
                for (const T& item : i_list) {
                    node* newNode = new node{tail, item, nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                }
            }

            T at(const size_t index) {
                if (index >= m_length) {
                    return T();
                }
                node* current = m_head;
                for (size_t i = 0; i < index; ++i) {
                    current = current->next;
                }
                return current->element;
            }

            size_t capacity() {
                return m_capacity;
            }

            void capacity(const size_t capacity) {
                if (capacity == m_capacity) {
                    return;
                }
                if (capacity < m_length) {
                    node* current = m_head;
                    for (size_t i = 0; i < capacity; ++i) {
                        current = current->next;
                    }
                    if (current != nullptr && current->prev != nullptr) {
                        current->prev->next = nullptr;
                    }
                    if (capacity == 0) {
                        m_head = nullptr;
                    }
                    while (current != nullptr) {
                        node* next = current->next;
                        delete current;
                        current = next;
                    }
                    m_length = capacity;
                }
                m_capacity = capacity;
            }

            list<T> concat(const list<T>& value) {
                list<T> result(m_length + value.m_length);
                node* dst = result.m_head;
                node* src = m_head;
                while (src != nullptr) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                src = value.m_head;
                while (src != nullptr) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                return result;
            }

            list<T> copyWithin(const size_t target, const size_t start, const size_t end) {
                list<T> result(*this);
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
                node* src = m_head;
                for (size_t i = 0; i < s; ++i) {
                    src = src->next;
                }
                node* dst = result.m_head;
                for (size_t i = 0; i < t; ++i) {
                    dst = dst->next;
                }
                for (size_t i = 0; i < count; ++i) {
                    dst->element = src->element;
                    src = src->next;
                    dst = dst->next;
                }
                return result;
            }

            bool every(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return false;
                }
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    if (!callback(current->element, i)) {
                        return false;
                    }
                    current = current->next;
                    ++i;
                }
                return true;
            }

            list<T> fill(const T& target, const size_t start, const size_t end) {
                list<T> result(*this);
                size_t s = (start > m_length) ? m_length : start;
                size_t e = (end > m_length) ? m_length : end;
                node* current = result.m_head;
                for (size_t i = 0; i < s && current != nullptr; ++i) {
                    current = current->next;
                }
                for (size_t i = s; i < e && current != nullptr; ++i) {
                    current->element = target;
                    current = current->next;
                }
                return result;
            }

            list<T> filter(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return list<T>();
                }
                size_t count = 0;
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    if (callback(current->element, i)) {
                        ++count;
                    }
                    current = current->next;
                    ++i;
                }
                list<T> result(count);
                current = m_head;
                node* dst = result.m_head;
                i = 0;
                while (current != nullptr) {
                    if (callback(current->element, i)) {
                        dst->element = current->element;
                        dst = dst->next;
                    }
                    current = current->next;
                    ++i;
                }
                return result;
            }

            T find(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return T();
                }
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    if (callback(current->element, i)) {
                        return current->element;
                    }
                    current = current->next;
                    ++i;
                }
                return T();
            }

            size_t findIndex(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return static_cast<size_t>(-1);
                }
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    if (callback(current->element, i)) {
                        return i;
                    }
                    current = current->next;
                    ++i;
                }
                return static_cast<size_t>(-1);
            }

            T findLast(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr || m_head == nullptr) {
                    return T();
                }
                node* current = m_head;
                size_t idx = 0;
                while (current->next != nullptr) {
                    current = current->next;
                    ++idx;
                }
                while (current != nullptr) {
                    if (callback(current->element, idx)) {
                        return current->element;
                    }
                    current = current->prev;
                    if (idx > 0) {
                        --idx;
                    }
                }
                return T();
            }

            size_t findLastIndex(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr || m_head == nullptr) {
                    return static_cast<size_t>(-1);
                }
                node* current = m_head;
                size_t idx = 0;
                while (current->next != nullptr) {
                    current = current->next;
                    ++idx;
                }
                while (current != nullptr) {
                    if (callback(current->element, idx)) {
                        return idx;
                    }
                    current = current->prev;
                    if (idx > 0) {
                        --idx;
                    }
                }
                return static_cast<size_t>(-1);
            }

            void forEach(const void (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return;
                }
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    callback(current->element, i);
                    current = current->next;
                    ++i;
                }
            }

            bool includes(const T& search, const size_t position) {
                if (position >= m_length) {
                    return false;
                }
                node* current = m_head;
                for (size_t i = 0; i < position; ++i) {
                    current = current->next;
                }
                while (current != nullptr) {
                    if (current->element == search) {
                        return true;
                    }
                    current = current->next;
                }
                return false;
            }

            size_t indexOf(const T& search, const size_t position) {
                if (position >= m_length) {
                    return static_cast<size_t>(-1);
                }
                node* current = m_head;
                for (size_t i = 0; i < position; ++i) {
                    current = current->next;
                }
                size_t idx = position;
                while (current != nullptr) {
                    if (current->element == search) {
                        return idx;
                    }
                    current = current->next;
                    ++idx;
                }
                return static_cast<size_t>(-1);
            }

            list<T> lastIndexOf(const T& search, const size_t position) {
                if (m_length == 0 || m_head == nullptr) {
                    return list<T>();
                }
                size_t start = (position >= m_length) ? (m_length - 1) : position;
                node* current = m_head;
                for (size_t i = 0; i < start; ++i) {
                    current = current->next;
                }
                size_t idx = start;
                while (current != nullptr) {
                    if (current->element == search) {
                        list<T> result(1);
                        result.m_head->element = static_cast<T>(idx);
                        return result;
                    }
                    current = current->prev;
                    if (idx > 0) {
                        --idx;
                    }
                }
                return list<T>();
            }

            size_t length() {
                return m_length;
            }

            void length(const size_t length) {
                if (length == 0) {
                    node* current = m_head;
                    while (current != nullptr) {
                        node* next = current->next;
                        delete current;
                        current = next;
                    }
                    m_head = nullptr;
                    m_length = 0;
                    m_capacity = 0;
                    return;
                }
                if (length < m_length) {
                    node* current = m_head;
                    for (size_t i = 0; i < length; ++i) {
                        current = current->next;
                    }
                    if (current != nullptr && current->prev != nullptr) {
                        current->prev->next = nullptr;
                    }
                    while (current != nullptr) {
                        node* next = current->next;
                        delete current;
                        current = next;
                    }
                } else if (length > m_length) {
                    node* tail = m_head;
                    if (tail != nullptr) {
                        while (tail->next != nullptr) {
                            tail = tail->next;
                        }
                    }
                    for (size_t i = m_length; i < length; ++i) {
                        node* newNode = new node{tail, T(), nullptr};
                        if (m_head == nullptr) {
                            m_head = newNode;
                        } else {
                            tail->next = newNode;
                        }
                        tail = newNode;
                    }
                }
                m_length = length;
                m_capacity = m_length * 2;
            }

            list<T> map(const T (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return list<T>();
                }
                list<T> result(m_length);
                node* src = m_head;
                node* dst = result.m_head;
                size_t i = 0;
                while (src != nullptr) {
                    dst->element = callback(src->element, i);
                    src = src->next;
                    dst = dst->next;
                    ++i;
                }
                return result;
            }

            template <typename U>
            U reduce(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial) {
                U accumulator = initial;
                if (callback == nullptr) {
                    return accumulator;
                }
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    accumulator = callback(accumulator, current->element, i);
                    current = current->next;
                    ++i;
                }
                return accumulator;
            }

            template <typename U>
            list<T> reduceRight(const U (*callback)(const U& accumulator, const T& element, const size_t index), const U& initial) {
                U accumulator = initial;
                if (callback != nullptr && m_head != nullptr) {
                    node* current = m_head;
                    size_t idx = 0;
                    while (current->next != nullptr) {
                        current = current->next;
                        ++idx;
                    }
                    while (current != nullptr) {
                        accumulator = callback(accumulator, current->element, idx);
                        current = current->prev;
                        if (idx > 0) {
                            --idx;
                        }
                    }
                }
                list<T> result(1);
                result.m_head->element = static_cast<T>(accumulator);
                return result;
            }

            list<T> reverse() {
                list<T> result(m_length);
                if (m_head == nullptr) {
                    return result;
                }
                node* src = m_head;
                while (src->next != nullptr) {
                    src = src->next;
                }
                node* dst = result.m_head;
                while (src != nullptr) {
                    dst->element = src->element;
                    src = src->prev;
                    dst = dst->next;
                }
                return result;
            }

            list<T> slice(const size_t start, const size_t end) {
                size_t s = (start > m_length) ? m_length : start;
                size_t e = (end > m_length) ? m_length : end;
                if (s >= e) {
                    return list<T>();
                }
                size_t len = e - s;
                list<T> result(len);
                node* src = m_head;
                for (size_t i = 0; i < s; ++i) {
                    src = src->next;
                }
                node* dst = result.m_head;
                for (size_t i = 0; i < len; ++i) {
                    dst->element = src->element;
                    src = src->next;
                    dst = dst->next;
                }
                return result;
            }

            bool some(const bool (*callback)(const T& element, size_t index)) {
                if (callback == nullptr) {
                    return false;
                }
                node* current = m_head;
                size_t i = 0;
                while (current != nullptr) {
                    if (callback(current->element, i)) {
                        return true;
                    }
                    current = current->next;
                    ++i;
                }
                return false;
            }

            list<T> sort(const bool (*callback)(const T& a, const T& b)) {
                list<T> result(*this);
                if (result.m_length < 2) {
                    return result;
                }
                for (size_t i = 0; i < result.m_length; ++i) {
                    node* current = result.m_head;
                    for (size_t j = 0; j + 1 < result.m_length - i; ++j) {
                        node* nextNode = current->next;
                        bool shouldSwap = false;
                        if (callback != nullptr) {
                            shouldSwap = callback(nextNode->element, current->element);
                        } else {
                            shouldSwap = nextNode->element < current->element;
                        }
                        if (shouldSwap) {
                            T temp = current->element;
                            current->element = nextNode->element;
                            nextNode->element = temp;
                        }
                        current = nextNode;
                    }
                }
                return result;
            }

            list<T> splice(const size_t start, const size_t count, const T& element) {
                size_t s = (start > m_length) ? m_length : start;
                size_t deleteCount = (count > m_length - s) ? (m_length - s) : count;
                size_t newLength = m_length - deleteCount + 1;
                list<T> result(newLength);
                node* src = m_head;
                node* dst = result.m_head;
                for (size_t i = 0; i < s; ++i) {
                    dst->element = src->element;
                    src = src->next;
                    dst = dst->next;
                }
                dst->element = element;
                dst = dst->next;
                for (size_t i = 0; i < deleteCount && src != nullptr; ++i) {
                    src = src->next;
                }
                while (src != nullptr) {
                    dst->element = src->element;
                    src = src->next;
                    dst = dst->next;
                }
                return result;
            }

            list<T> with(const size_t index, const T& element) {
                list<T> result(*this);
                if (index < m_length) {
                    node* current = result.m_head;
                    for (size_t i = 0; i < index; ++i) {
                        current = current->next;
                    }
                    current->element = element;
                }
                return result;
            }

            list<T>& operator=(const list& other) {
                if (this == &other) {
                    return *(this);
                }
                node* current = m_head;
                while (current != nullptr) {
                    node* next = current->next;
                    delete current;
                    current = next;
                }
                m_head = nullptr;
                m_length = 0;
                m_capacity = 0;
                node* src = other.m_head;
                node* tail = nullptr;
                while (src != nullptr) {
                    node* newNode = new node{tail, src->element, nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                    src = src->next;
                    ++m_length;
                }
                m_capacity = m_length * 2;
                return *(this);
            }

            list<T>& operator=(list&& other) noexcept {
                if (this == &other) {
                    return *(this);
                }
                node* current = m_head;
                while (current != nullptr) {
                    node* next = current->next;
                    delete current;
                    current = next;
                }
                m_capacity = other.m_capacity;
                m_length = other.m_length;
                m_head = other.m_head;
                other.m_capacity = 0;
                other.m_length = 0;
                other.m_head = nullptr;
                return *(this);
            }

            list<T>& operator=(const size_t length) {
                node* current = m_head;
                while (current != nullptr) {
                    node* next = current->next;
                    delete current;
                    current = next;
                }
                m_head = nullptr;
                m_length = length;
                m_capacity = m_length * 2;
                node* tail = nullptr;
                for (size_t i = 0; i < m_length; ++i) {
                    node* newNode = new node{tail, T(), nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                }
                return *(this);
            }

            list<T>& operator=(std::initializer_list<T> i_list) {
                node* current = m_head;
                while (current != nullptr) {
                    node* next = current->next;
                    delete current;
                    current = next;
                }
                m_head = nullptr;
                m_length = i_list.size();
                m_capacity = m_length * 2;
                node* tail = nullptr;
                for (const T& item : i_list) {
                    node* newNode = new node{tail, item, nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                }
                return *(this);
            }

            T operator[](const size_t index) {
                if (index >= m_length) {
                    return T();
                }
                node* current = m_head;
                for (size_t i = 0; i < index; ++i) {
                    current = current->next;
                }
                return current->element;
            }

            list<T> operator+(const list<T>& other) {
                list<T> result(m_length + other.m_length);
                node* dst = result.m_head;
                node* src = m_head;
                while (src != nullptr) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                src = other.m_head;
                while (src != nullptr) {
                    dst->element = src->element;
                    dst = dst->next;
                    src = src->next;
                }
                return result;
            }

            list<T>& operator+=(const list<T>& other) {
                node* tail = m_head;
                if (tail != nullptr) {
                    while (tail->next != nullptr) {
                        tail = tail->next;
                    }
                }
                node* src = other.m_head;
                while (src != nullptr) {
                    node* newNode = new node{tail, src->element, nullptr};
                    if (m_head == nullptr) {
                        m_head = newNode;
                    } else {
                        tail->next = newNode;
                    }
                    tail = newNode;
                    src = src->next;
                    ++m_length;
                }
                m_capacity = m_length * 2;
                return *(this);
            }

            bool operator==(const list<T>& other) {
                if (m_length != other.m_length) {
                    return false;
                }
                node* a = m_head;
                node* b = other.m_head;
                while (a != nullptr && b != nullptr) {
                    if (a->element != b->element) {
                        return false;
                    }
                    a = a->next;
                    b = b->next;
                }
                return true;
            }

            bool operator!=(const list<T>& other) {
                if (m_length != other.m_length) {
                    return true;
                }
                node* a = m_head;
                node* b = other.m_head;
                while (a != nullptr && b != nullptr) {
                    if (a->element != b->element) {
                        return true;
                    }
                    a = a->next;
                    b = b->next;
                }
                return false;
            }
    };
};

#endif