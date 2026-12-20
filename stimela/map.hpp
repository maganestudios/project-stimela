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

            array<T> key;

            array<U> value;

        protected:

            /* left blank */

        public:

            map() {
            }

            map(const std::initializer_list<struct pair<T, U>>& initializer_list) {
                for (const pair<T, U>* it = initializer_list.begin(); it != initializer_list.end(); ++it) {
                    bool exists = false;
                    size_t len = this->key.length();
                    for (size_t i = 0; i < len; ++i) {
                        if (this->key[i] == it->key) {
                            this->value[i] = it->value;
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        this->key.length(len + 1);
                        this->value.length(len + 1);
                        this->key[len] = it->key;
                        this->value[len] = it->value;
                    }
                }
            }

            map(const map& other) {
                this->key = other.key;
                this->value = other.value;
            }

            map(map&& other) {
                this->key = static_cast<array<T>&&>(other.key);
                this->value = static_cast<array<U>&&>(other.value);
            }

            ~map() {
            }

            void clear() {
                this->key.length(0);
                this->value.length(0);
            }

            bool remove(const T& key) {
                size_t len = this->key.length();
                for (size_t i = 0; i < len; ++i) {
                    if (this->key[i] == key) {
                        this->key = this->key.splice(i, 1);
                        this->value = this->value.splice(i, 1);
                        return true;
                    }
                }
                return false;
            }

            array<pair<T, U>> entries() {
                size_t len = this->key.length();
                array<pair<T, U>> result(len);
                for (size_t i = 0; i < len; ++i) {
                    result[i] = pair<T, U>{ this->key[i], this->value[i] };
                }
                return result;
            }

            void forEach(void (*callback)(const pair<T, U>& element, const size_t index)) {
                if (callback == nullptr) {
                    return;
                }
                size_t len = this->key.length();
                for (size_t i = 0; i < len; ++i) {
                    pair<T, U> element{ this->key[i], this->value[i] };
                    callback(element, i);
                }
            }

            U get(const T& key) {
                size_t len = this->key.length();
                for (size_t i = 0; i < len; ++i) {
                    if (this->key[i] == key) {
                        return this->value[i];
                    }
                }
                return U();
            }

            U getOrInsert(const T& key, const U& value) {
                size_t len = this->key.length();
                for (size_t i = 0; i < len; ++i) {
                    if (this->key[i] == key) {
                        return this->value[i];
                    }
                }
                this->key.length(len + 1);
                this->value.length(len + 1);
                this->key[len] = key;
                this->value[len] = value;
                return value;
            }

            bool has(const T& key) {
                size_t len = this->key.length();
                for (size_t i = 0; i < len; ++i) {
                    if (this->key[i] == key) {
                        return true;
                    }
                }
                return false;
            }

            array<T> keys() {
                return array<T>(this->key);
            }

            void set(const T& key, const U& value) {
                size_t len = this->key.length();
                for (size_t i = 0; i < len; ++i) {
                    if (this->key[i] == key) {
                        this->value[i] = value;
                        return;
                    }
                }
                this->key.length(len + 1);
                this->value.length(len + 1);
                this->key[len] = key;
                this->value[len] = value;
            }

            size_t size() {
                return this->key.length();
            }

            array<U> values() {
                return array<U>(this->value);
            }

            map& operator=(const map& other) {
                if (this == &other) {
                    return *this;
                }
                this->key = other.key;
                this->value = other.value;
                return *this;
            }

            map& operator=(map&& other) {
                if (this == &other) {
                    return *this;
                }
                this->key = static_cast<array<T>&&>(other.key);
                this->value = static_cast<array<U>&&>(other.value);
                return *this;
            }

            bool operator==(const map& other) {
                array<T>& other_key = const_cast<array<T>&>(other.key);
                array<U>& other_value = const_cast<array<U>&>(other.value);
                size_t len = this->key.length();
                if (len != other_key.length()) {
                    return false;
                }
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < len; ++j) {
                        if (this->key[i] == other_key[j]) {
                            if (!(this->value[i] == other_value[j])) {
                                return false;
                            }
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

            bool operator!=(const map& other) {
                array<T>& other_key = const_cast<array<T>&>(other.key);
                array<U>& other_value = const_cast<array<U>&>(other.value);
                size_t len = this->key.length();
                if (len != other_key.length()) {
                    return true;
                }
                for (size_t i = 0; i < len; ++i) {
                    bool found = false;
                    for (size_t j = 0; j < len; ++j) {
                        if (this->key[i] == other_key[j]) {
                            if (!(this->value[i] == other_value[j])) {
                                return true;
                            }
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