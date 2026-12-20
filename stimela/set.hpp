#ifndef _stimela_set_hpp_
#define _stimela_set_hpp_

#include <stimela/standard.hpp>
#include <stimela/array.hpp>

namespace stimela {
    template <typename T>
    class set {
        private:

            array<T> m_value;

        protected:

            /* left blank */

        public:

            set() {
            }

            set(const std::initializer_list<T>& initializer_list) {
                for (const T* it = initializer_list.begin(); it != initializer_list.end(); ++it) {
                    bool exists = false;
                    size_t len = m_value.length();
                    for (size_t i = 0; i < len; ++i) {
                        if (m_value[i] == *it) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        m_value.length(len + 1);
                        m_value[len] = *it;
                    }
                }
            }

            set(const set& other) {
                m_value = other.m_value;
            }

            set(set&& other) {
                m_value = static_cast<array<T>&&>(other.m_value);
            }

            ~set() {
            }


            void add(const T& value) {
                size_t len = m_value.length();
                for (size_t i = 0; i < len; ++i) {
                    if (m_value[i] == value) {
                        return;
                    }
                }
                m_value.length(len + 1);
                m_value[len] = value;
            }

            void clear() {
                m_value.length(0);
            }

            bool remove(const T& value) {
                size_t len = m_value.length();
                for (size_t i = 0; i < len; ++i) {
                    if (m_value[i] == value) {
                        m_value = m_value.splice(i, 1);
                        return true;
                    }
                }
                return false;
            }

            set difference(const set& other) {
                set result;
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                size_t other_len = other_val.length();
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < other_len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        size_t res_len = result.m_value.length();
                        result.m_value.length(res_len + 1);
                        result.m_value[res_len] = m_value[i];
                    }
                }
                return result;
            }

            array<T> entries() {
                return array<T>(m_value);
            }

            void forEach(void (*callback)(const T& element, const size_t index)) {
                if (callback == nullptr) {
                    return;
                }
                size_t len = m_value.length();
                for (size_t i = 0; i < len; ++i) {
                    callback(m_value[i], i);
                }
            }

            bool has(const T& value) {
                size_t len = m_value.length();
                for (size_t i = 0; i < len; ++i) {
                    if (m_value[i] == value) {
                        return true;
                    }
                }
                return false;
            }

            set intersection(const set& other) {
                set result;
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                size_t other_len = other_val.length();
                for (size_t i = 0; i < len; ++i) {
                    for (size_t j = 0; j < other_len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            size_t res_len = result.m_value.length();
                            result.m_value.length(res_len + 1);
                            result.m_value[res_len] = m_value[i];
                            break;
                        }
                    }
                }
                return result;
            }

            bool isDisjointFrom(const set& other) {
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                size_t other_len = other_val.length();
                for (size_t i = 0; i < len; ++i) {
                    for (size_t j = 0; j < other_len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            return false;
                        }
                    }
                }
                return true;
            }

            bool isSubsetOf(const set& other) {
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                size_t other_len = other_val.length();
                if (len > other_len) {
                    return false;
                }
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < other_len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        return false;
                    }
                }
                return true;
            }

            bool isSupersetOf(const set& other) {
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                size_t other_len = other_val.length();
                if (len < other_len) {
                    return false;
                }
                for (size_t i = 0; i < other_len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < len; ++j) {
                        if (other_val[i] == m_value[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        return false;
                    }
                }
                return true;
            }

            array<size_t> keys() {
                size_t len = m_value.length();
                array<size_t> result(len);
                for (size_t i = 0; i < len; ++i) {
                    result[i] = i;
                }
                return result;
            }

            size_t size() {
                return m_value.length();
            }

            set symmetricDifference(const set& other) {
                set result;
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                size_t other_len = other_val.length();
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < other_len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        size_t res_len = result.m_value.length();
                        result.m_value.length(res_len + 1);
                        result.m_value[res_len] = m_value[i];
                    }
                }
                for (size_t i = 0; i < other_len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < len; ++j) {
                        if (other_val[i] == m_value[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        size_t res_len = result.m_value.length();
                        result.m_value.length(res_len + 1);
                        result.m_value[res_len] = other_val[i];
                    }
                }
                return result;
            }

            set union_(const set& other) {
                set result(*this);
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t other_len = other_val.length();
                for (size_t i = 0; i < other_len; ++i) {
                    bool exists = false;
                    size_t res_len = result.m_value.length();
                    for (size_t j = 0; j < res_len; ++j) {
                        if (result.m_value[j] == other_val[i]) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        result.m_value.length(res_len + 1);
                        result.m_value[res_len] = other_val[i];
                    }
                }
                return result;
            }

            array<T> values() {
                return array<T>(m_value);
            }

            set& operator=(const set& other) {
                if (this == &other) {
                    return *this;
                }
                m_value = other.m_value;
                return *this;
            }

            set& operator=(set&& other) {
                if (this == &other) {
                    return *this;
                }
                m_value = static_cast<array<T>&&>(other.m_value);
                return *this;
            }

            bool operator==(const set& other) {
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                if (len != other_val.length()) {
                    return false;
                }
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        return false;
                    }
                }
                return true;
            }

            bool operator!=(const set& other) {
                array<T>& other_val = const_cast<array<T>&>(other.m_value);
                size_t len = m_value.length();
                if (len != other_val.length()) {
                    return true;
                }
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < len; ++j) {
                        if (m_value[i] == other_val[j]) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        return true;
                    }
                }
                return false;
            }

    };
};

#endif