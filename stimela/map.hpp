#ifndef _stimela_map_hpp_
#define _stimela_map_hpp_

#include <stimela/standard.hpp>
#include <stimela/array.hpp>

namespace stimela {
    template <typename T, typename U>
    struct pair {
        T key;
        U value;
    };

    template <typename T, typename U>
    class map {
        private:

            array<struct pair<T, U>> m_values;

        protected:

            /* left blank */

        public:

            map() : m_values() {
            }

            ~map() {
            }

            map(const map<T, U>& other) : m_values(other.m_values) {
            }

            map(map<T, U>&& other) noexcept : m_values(static_cast<array<struct pair<T, U>>&&>(other.m_values)) {
            }

            static map<T, U> assign(const map<T, U>& target, const map<T, U>& source) {
                map<T, U> result(target);
                array<struct pair<T, U>> sourceEntries(source.m_values);
                for (size_t i = 0; i < sourceEntries.length(); ++i) {
                    struct pair<T, U> entry = sourceEntries.at(i);
                    result.set(entry.key, entry.value);
                }
                return result;
            }

            static map<T, U> fromEntries(const array<struct pair<T, U>>& entries) {
                map<T, U> result;
                array<struct pair<T, U>> temp(entries);
                for (size_t i = 0; i < temp.length(); ++i) {
                    struct pair<T, U> entry = temp.at(i);
                    result.set(entry.key, entry.value);
                }
                return result;
            }

            static map<T, array<U>> groupBy(const array<U>& items, const T (*callback)(const U& element, size_t index)) {
                map<T, array<U>> result;
                if (callback == nullptr) {
                    return result;
                }

                array<U> temp(items);
                for (size_t i = 0; i < temp.length(); ++i) {
                    U item = temp.at(i);
                    T key = callback(item, i);
                    array<U> group = result.get(key);
                    group = group.splice(group.length(), 0, item);
                    result.set(key, group);
                }
                return result;
            }

            void clear() {
                m_values.length(0);
            }

            bool remove(const T& key) {
                for (size_t i = 0; i < m_values.length(); ++i) {
                    if (m_values.at(i).key == key) {
                        array<struct pair<T, U>> left = m_values.slice(0, i);
                        array<struct pair<T, U>> right = m_values.slice(i + 1, m_values.length());
                        m_values = left.concat(right);
                        return true;
                    }
                }
                return false;
            }

            array<struct pair<T, U>> entries() {
                return array<struct pair<T, U>>(m_values);
            }

            U get(const T& key) {
                for (size_t i = 0; i < m_values.length(); ++i) {
                    struct pair<T, U> entry = m_values.at(i);
                    if (entry.key == key) {
                        return entry.value;
                    }
                }
                return U();
            }

            U getOrSet(const T& key, const U& value) {
                for (size_t i = 0; i < m_values.length(); ++i) {
                    struct pair<T, U> entry = m_values.at(i);
                    if (entry.key == key) {
                        return entry.value;
                    }
                }
                struct pair<T, U> entry{key, value};
                m_values = m_values.splice(m_values.length(), 0, entry);
                return value;
            }

            bool has(const T& key) {
                for (size_t i = 0; i < m_values.length(); ++i) {
                    if (m_values.at(i).key == key) {
                        return true;
                    }
                }
                return false;
            }

            array<T> keys() {
                size_t len = m_values.length();
                array<T> result(len);
                for (size_t i = 0; i < len; ++i) {
                    result = result.with(i, m_values.at(i).key);
                }
                return result;
            }

            void set(const T& key, const U& value) {
                struct pair<T, U> entry{key, value};
                for (size_t i = 0; i < m_values.length(); ++i) {
                    if (m_values.at(i).key == key) {
                        m_values = m_values.with(i, entry);
                        return;
                    }
                }
                m_values = m_values.splice(m_values.length(), 0, entry);
            }

            size_t size() {
                return m_values.length();
            }

            array<U> values() {
                size_t len = m_values.length();
                array<U> result(len);
                for (size_t i = 0; i < len; ++i) {
                    result = result.with(i, m_values.at(i).value);
                }
                return result;
            }

            map<T, U>& operator=(const map<T, U>& other) {
                if (this != &other) {
                    m_values = other.m_values;
                }

                return *(this);
            }

            map<T, U>& operator=(map<T, U>&& other) noexcept {
                if (this != &other) {
                    m_values = static_cast<array<struct pair<T, U>>&&>(other.m_values);
                }

                return *(this);
            }

    };
};

#endif