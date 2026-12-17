#ifndef _stimela_queue_hpp_
#define _stimela_queue_hpp_

#include <stimela/standard.hpp>
#include <stimela/array.hpp>

namespace stimela {
    template <typename T>
    class queue : public array<T> {
        private:

            /* left blank */

        protected:

            /* left blank */

        public:

            queue() : array<T>() {
            }

            ~queue() {
            }

            queue(const queue& other) : array<T>(other) {
            }

            queue(queue&& other) noexcept : array<T>(static_cast<array<T>&&>(other)) {
            }

            void push(const T& element) {
                array<T>::operator=(this->splice(this->length(), 0, element));
            }

            T pop() {
                if (this->length() == 0) {
                    return T();
                }

                T front = this->at(0);
                array<T>::operator=(this->slice(1, this->length()));
                return front;
            }

            queue& operator=(const queue& other) {
                if (this != &other) {
                    array<T>::operator=(other);
                }

                return *(this);
            }

            queue& operator=(queue&& other) noexcept {
                if (this != &other) {
                    array<T>::operator=(static_cast<array<T>&&>(other));
                }

                return *(this);
            }

    };
};

#endif