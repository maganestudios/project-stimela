#ifndef _stimela_set_hpp_
#define _stimela_set_hpp_

#include <stimela/standard.hpp>
#include <stimela/array.hpp>

namespace stimela {
    template <typename T>
    class set {
        private:

            array<T> values;

        protected:

            /* left blank */

        public:

            set() : values() {
            }

            ~set() {
            }

            set(const set<T>& other) : values(other.values) {
            }

            set(set&& other) noexcept : values(static_cast<array<T>&&>(other.values)) {
            }

            set(const array<T>& iterable) : values() {
                array<T> temp(iterable);
                for (size_t i = 0; i < temp.length(); ++i) {
                    add(temp.at(i));
                }
            }

            void add(const T& element) {
                if (!has(element)) {
                    values = values.splice(values.length(), 0, element);
                }
            }

            void clear() {
                values.length(0);
            }

            bool remove(const T& element) {
                size_t idx = values.indexOf(element, 0);
                if (idx == static_cast<size_t>(-1)) {
                    return false;
                }
                array<T> left = values.slice(0, idx);
                array<T> right = values.slice(idx + 1, values.length());
                values = left.concat(right);
                return true;
            }

            set<T> difference(const set<T>& other) {
                set<T> result;
                for (size_t i = 0; i < values.length(); ++i) {
                    T current = values.at(i);
                    bool found = false;
                    array<T> otherValues(other.values);
                    for (size_t j = 0; j < otherValues.length(); ++j) {
                        if (otherValues.at(j) == current) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        result.add(current);
                    }
                }
                return result;
            }

            array<T> entries() {
                return array<T>(values);
            }

            bool has(const T& element) {
                return values.includes(element, 0);
            }

            set<T> intersection(const set<T>& other) {
                set<T> result;
                array<T> otherValues(other.values);
                for (size_t i = 0; i < values.length(); ++i) {
                    T current = values.at(i);
                    if (otherValues.includes(current, 0)) {
                        result.add(current);
                    }
                }
                return result;
            }

            bool isDisjointFrom(const set<T>& other) {
                array<T> otherValues(other.values);
                for (size_t i = 0; i < values.length(); ++i) {
                    if (otherValues.includes(values.at(i), 0)) {
                        return false;
                    }
                }
                return true;
            }

            bool isSubsetOf(const set<T>& other) {
                array<T> otherValues(other.values);
                for (size_t i = 0; i < values.length(); ++i) {
                    if (!otherValues.includes(values.at(i), 0)) {
                        return false;
                    }
                }
                return true;
            }

            bool isSupersetOf(const set<T>& other) {
                array<T> otherValues(other.values);
                for (size_t i = 0; i < otherValues.length(); ++i) {
                    if (!values.includes(otherValues.at(i), 0)) {
                        return false;
                    }
                }
                return true;
            }

            size_t size() {
                return values.length();
            }

            set<T> symmetricDifference(const set<T>& other) {
                set<T> result;
                array<T> otherValues(other.values);
                for (size_t i = 0; i < values.length(); ++i) {
                    T current = values.at(i);
                    if (!otherValues.includes(current, 0)) {
                        result.add(current);
                    }
                }
                for (size_t i = 0; i < otherValues.length(); ++i) {
                    T current = otherValues.at(i);
                    if (!values.includes(current, 0)) {
                        result.add(current);
                    }
                }
                return result;
            }

            set<T> setUnion(const set<T>& other) {
                set<T> result(*this);
                array<T> otherValues(other.values);
                for (size_t i = 0; i < otherValues.length(); ++i) {
                    result.add(otherValues.at(i));
                }
                return result;
            }

            set<T>& operator=(const set<T>& other) {
                if (this != &other) {
                    values = other.values;
                }
                return *(this);
            }

            set<T>& operator=(set&& other) noexcept {
                if (this != &other) {
                    values = static_cast<array<T>&&>(other.values);
                }
                return *(this);
            }

            bool operator==(const set<T>& other) {
                array<T> otherValues(other.values);
                if (values.length() != otherValues.length()) {
                    return false;
                }
                for (size_t i = 0; i < values.length(); ++i) {
                    if (!otherValues.includes(values.at(i), 0)) {
                        return false;
                    }
                }
                return true;
            }

            bool operator!=(const set<T>& other) {
                array<T> otherValues(other.values);
                if (values.length() != otherValues.length()) {
                    return true;
                }
                for (size_t i = 0; i < values.length(); ++i) {
                    if (!otherValues.includes(values.at(i), 0)) {
                        return true;
                    }
                }
                return false;
            }

    };
};

#endif