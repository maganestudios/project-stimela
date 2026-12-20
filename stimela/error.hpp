#ifndef _stimela_error_hpp_
#define _stimela_error_hpp_

#include <stimela/standard.hpp>
#include <stimela/string.hpp>

namespace stimela {
    class error {
        private:

            string m_name;

            string m_message;

        protected:

            /* left blank */

        public:

            error() {
                m_name = string();
                m_message = string();
            }

            error(const string& name) {
                m_name = name;
                m_message = string();
            }

            error(const string& name, const string& message) {
                m_name = name;
                m_message = message;
            }

            error(const error& other) {
                m_name = other.m_name;
                m_message = other.m_message;
            }

            error(error&& other) {
                m_name = static_cast<string&&>(other.m_name);
                m_message = static_cast<string&&>(other.m_message);
            }

            ~error() {
            }

            string name() {
                return m_name;
            }

            void name(const string& name) {
                m_name = name;
            }

            string message() {
                return m_message;
            }

            void message(const string& message) {
                m_message = message;
            }

            error& operator=(const error& other) {
                if (this == &other) {
                    return *this;
                }
                m_name = other.m_name;
                m_message = other.m_message;
                return *this;
            }

            error& operator=(error&& other) {
                if (this == &other) {
                    return *this;
                }
                m_name = static_cast<string&&>(other.m_name);
                m_message = static_cast<string&&>(other.m_message);
                return *this;
            }

            bool operator==(const error& other) {
                return m_name == other.m_name && m_message == other.m_message;
            }

            bool operator!=(const error& other) {
                return m_name != other.m_name || m_message != other.m_message;
            }

    };
};

#endif