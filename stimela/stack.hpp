#ifndef _stimela_stack_hpp_
#define _stimela_stack_hpp_

#include <stimela/standard.hpp>
#include <stimela/array.hpp>

namespace stimela {
    template <typename T>
    class stack : public array<T> {
        private:

            /* left blank */

        protected:

            /* left blank */

        public:

            stack() : array<T>() {
            }

            ~stack() {
            }

            stack(const stack& other) : array<T>(other) {
            }

            stack(stack&& other) noexcept : array<T>(static_cast<array<T>&&>(other)) {
            }

            void push(const T& element) {
                array<T>::operator=(this->splice(this->length(), 0, element));
            }

            T pop() {
                if (this->length() == 0) {
                    return T();
                }

                size_t newLength = this->length() - 1;
                T top = this->at(newLength);
                this->length(newLength);
                return top;
            }

            stack& operator=(const stack& other) {
                if (this != &other) {
                    array<T>::operator=(other);
                }

                return *(this);
            }

            stack& operator=(stack&& other) noexcept {
                if (this != &other) {
                    array<T>::operator=(static_cast<array<T>&&>(other));
                }

                return *(this);
            }

    };
};

#endif