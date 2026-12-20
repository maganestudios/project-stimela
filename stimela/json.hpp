#ifndef _stimela_json_hpp_
#define _stimela_json_hpp_

#include <stimela/standard.hpp>
#include <stimela/string.hpp>
#include <stimela/array.hpp>
#include <stimela/map.hpp>
#include <stimela/error.hpp>

namespace stimela {
    namespace json {
        class null;
        class boolean;
        class number;
        class string;
        class array;
        class object;

        class value {
            private:

                enum class type_t {
                    null_type,
                    boolean_type,
                    number_type,
                    string_type,
                    array_type,
                    object_type
                };

                type_t m_type;

                bool m_boolean;

                double m_number;

                stimela::string m_string;

                stimela::array<value>* m_array;

                stimela::map<stimela::string, value>* m_object;

                friend class null;
                friend class boolean;
                friend class number;
                friend class string;
                friend class array;
                friend class object;

            protected:

                /* left blank */

            public:

                value() {
                    this->m_type = type_t::null_type;
                    this->m_boolean = false;
                    this->m_number = 0.0;
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const bool val) {
                    this->m_type = type_t::boolean_type;
                    this->m_boolean = val;
                    this->m_number = 0.0;
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const int val) {
                    this->m_type = type_t::number_type;
                    this->m_boolean = false;
                    this->m_number = static_cast<double>(val);
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const int64_t val) {
                    this->m_type = type_t::number_type;
                    this->m_boolean = false;
                    this->m_number = static_cast<double>(val);
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const uint64_t val) {
                    this->m_type = type_t::number_type;
                    this->m_boolean = false;
                    this->m_number = static_cast<double>(val);
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const double val) {
                    this->m_type = type_t::number_type;
                    this->m_boolean = false;
                    this->m_number = val;
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const char* val) {
                    this->m_type = type_t::string_type;
                    this->m_boolean = false;
                    this->m_number = 0.0;
                    this->m_string = stimela::string(val);
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const stimela::string& val) {
                    this->m_type = type_t::string_type;
                    this->m_boolean = false;
                    this->m_number = 0.0;
                    this->m_string = val;
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                value(const stimela::array<value>& val) {
                    this->m_type = type_t::array_type;
                    this->m_boolean = false;
                    this->m_number = 0.0;
                    this->m_array = new stimela::array<value>(val);
                    this->m_object = nullptr;
                }

                value(const stimela::map<stimela::string, value>& val) {
                    this->m_type = type_t::object_type;
                    this->m_boolean = false;
                    this->m_number = 0.0;
                    this->m_array = nullptr;
                    this->m_object = new stimela::map<stimela::string, value>(val);
                }

                value(const value& other) {
                    this->m_type = other.m_type;
                    this->m_boolean = other.m_boolean;
                    this->m_number = other.m_number;
                    this->m_string = other.m_string;
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                    if (other.m_type == type_t::array_type && other.m_array != nullptr) {
                        this->m_array = new stimela::array<value>(*other.m_array);
                    } else if (other.m_type == type_t::object_type && other.m_object != nullptr) {
                        this->m_object = new stimela::map<stimela::string, value>(*other.m_object);
                    }
                }

                value(value&& other) {
                    this->m_type = other.m_type;
                    this->m_boolean = other.m_boolean;
                    this->m_number = other.m_number;
                    this->m_string = static_cast<stimela::string&&>(other.m_string);
                    this->m_array = other.m_array;
                    this->m_object = other.m_object;

                    other.m_type = type_t::null_type;
                    other.m_boolean = false;
                    other.m_number = 0.0;
                    other.m_array = nullptr;
                    other.m_object = nullptr;
                }

                virtual ~value() {
                    delete this->m_array;
                    delete this->m_object;
                    this->m_array = nullptr;
                    this->m_object = nullptr;
                }

                bool is_null() {
                    return this->m_type == type_t::null_type;
                }

                bool is_boolean() {
                    return this->m_type == type_t::boolean_type;
                }

                bool is_number() {
                    return this->m_type == type_t::number_type;
                }

                bool is_string() {
                    return this->m_type == type_t::string_type;
                }

                bool is_array() {
                    return this->m_type == type_t::array_type;
                }

                bool is_object() {
                    return this->m_type == type_t::object_type;
                }

                bool as_boolean() {
                    if (this->m_type != type_t::boolean_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not a boolean"));
                    }
                    return this->m_boolean;
                }

                double as_number() {
                    if (this->m_type != type_t::number_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not a number"));
                    }
                    return this->m_number;
                }

                stimela::string as_string() {
                    if (this->m_type != type_t::string_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not a string"));
                    }
                    return this->m_string;
                }

                stimela::array<value>& as_array() {
                    if (this->m_type != type_t::array_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not an array"));
                    }
                    if (this->m_array == nullptr) {
                        this->m_array = new stimela::array<value>();
                    }
                    return *this->m_array;
                }

                stimela::map<stimela::string, value>& as_object() {
                    if (this->m_type != type_t::object_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not an object"));
                    }
                    if (this->m_object == nullptr) {
                        this->m_object = new stimela::map<stimela::string, value>();
                    }
                    return *this->m_object;
                }

                virtual stimela::string stringify (const size_t space) {
                    size_t indent_step = space > 10 ? 10 : space;
                    stimela::array<char> out;
                    const char* hex_digits = "0123456789abcdef";

                    struct frame_t {
                        const value* node;
                        size_t index;
                        size_t depth;
                        bool opened;
                        stimela::array<stimela::pair<stimela::string, value>> entries;
                        frame_t* prev;
                    };

                    frame_t* top = new frame_t{ this, 0, 0, false, stimela::array<stimela::pair<stimela::string, value>>(), nullptr };

                    try {
                        while (top != nullptr) {
                            const value* cur = top->node;

                            if (cur->m_type == type_t::null_type) {
                                const char* lit = "null";
                                size_t pos = out.length();
                                out.length(pos + 4);
                                for (size_t i = 0; i < 4; ++i) {
                                    out[pos + i] = lit[i];
                                }
                                frame_t* done = top;
                                top = top->prev;
                                delete done;
                            } else if (cur->m_type == type_t::boolean_type) {
                                const char* lit = cur->m_boolean ? "true" : "false";
                                size_t lit_len = cur->m_boolean ? 4 : 5;
                                size_t pos = out.length();
                                out.length(pos + lit_len);
                                for (size_t i = 0; i < lit_len; ++i) {
                                    out[pos + i] = lit[i];
                                }
                                frame_t* done = top;
                                top = top->prev;
                                delete done;
                            } else if (cur->m_type == type_t::number_type) {
                                double d = cur->m_number;
                                bool is_nan = (d != d);
                                bool is_inf = !is_nan && ((d - d) != 0.0);
                                if (is_nan || is_inf) {
                                    const char* lit = "null";
                                    size_t pos = out.length();
                                    out.length(pos + 4);
                                    for (size_t i = 0; i < 4; ++i) {
                                        out[pos + i] = lit[i];
                                    }
                                } else if (d == 0.0) {
                                    size_t pos = out.length();
                                    out.length(pos + 1);
                                    out[pos] = '0';
                                } else {
                                    char num_buf[64];
                                    size_t nlen = 0;
                                    if (d < 0.0) {
                                        num_buf[nlen++] = '-';
                                        d = -d;
                                    }
                                    if (d < 9007199254740992.0 && static_cast<double>(static_cast<uint64_t>(d)) == d) {
                                        uint64_t iv = static_cast<uint64_t>(d);
                                        char rev[20];
                                        size_t rlen = 0;
                                        while (iv > 0) {
                                            rev[rlen++] = static_cast<char>('0' + (iv % 10ULL));
                                            iv /= 10ULL;
                                        }
                                        for (size_t i = 0; i < rlen; ++i) {
                                            num_buf[nlen++] = rev[rlen - 1 - i];
                                        }
                                    } else {
                                        double m = d;
                                        int exp10 = 0;
                                        if (m >= 1e256) { m /= 1e256; exp10 += 256; }
                                        if (m >= 1e128) { m /= 1e128; exp10 += 128; }
                                        if (m >= 1e64)  { m /= 1e64;  exp10 += 64;  }
                                        if (m >= 1e32)  { m /= 1e32;  exp10 += 32;  }
                                        if (m >= 1e16)  { m /= 1e16;  exp10 += 16;  }
                                        if (m >= 1e8)   { m /= 1e8;   exp10 += 8;   }
                                        if (m >= 1e4)   { m /= 1e4;   exp10 += 4;   }
                                        if (m >= 1e2)   { m /= 1e2;   exp10 += 2;   }
                                        if (m >= 1e1)   { m /= 1e1;   exp10 += 1;   }

                                        if (m < 1e-255) { m *= 1e256; exp10 -= 256; }
                                        if (m < 1e-127) { m *= 1e128; exp10 -= 128; }
                                        if (m < 1e-63)  { m *= 1e64;  exp10 -= 64;  }
                                        if (m < 1e-31)  { m *= 1e32;  exp10 -= 32;  }
                                        if (m < 1e-15)  { m *= 1e16;  exp10 -= 16;  }
                                        if (m < 1e-7)   { m *= 1e8;   exp10 -= 8;   }
                                        if (m < 1e-3)   { m *= 1e4;   exp10 -= 4;   }
                                        if (m < 1e-1)   { m *= 1e2;   exp10 -= 2;   }
                                        if (m < 1.0)    { m *= 1e1;   exp10 -= 1;   }

                                        while (m >= 10.0) { m /= 10.0; ++exp10; }
                                        while (m < 1.0)   { m *= 10.0; --exp10; }

                                        uint64_t scaled = static_cast<uint64_t>(m * 1e14 + 0.5);
                                        if (scaled >= 1000000000000000ULL) {
                                            scaled /= 10ULL;
                                            ++exp10;
                                        }

                                        char digits[15];
                                        for (size_t i = 15; i > 0; --i) {
                                            digits[i - 1] = static_cast<char>('0' + (scaled % 10ULL));
                                            scaled /= 10ULL;
                                        }
                                        size_t sig_len = 15;
                                        while (sig_len > 1 && digits[sig_len - 1] == '0') {
                                            --sig_len;
                                        }

                                        if (exp10 >= -6 && exp10 < 21) {
                                            if (exp10 >= 0) {
                                                size_t int_digits = static_cast<size_t>(exp10) + 1;
                                                if (int_digits >= sig_len) {
                                                    for (size_t i = 0; i < sig_len; ++i) {
                                                        num_buf[nlen++] = digits[i];
                                                    }
                                                    for (size_t i = sig_len; i < int_digits; ++i) {
                                                        num_buf[nlen++] = '0';
                                                    }
                                                } else {
                                                    for (size_t i = 0; i < int_digits; ++i) {
                                                        num_buf[nlen++] = digits[i];
                                                    }
                                                    num_buf[nlen++] = '.';
                                                    for (size_t i = int_digits; i < sig_len; ++i) {
                                                        num_buf[nlen++] = digits[i];
                                                    }
                                                }
                                            } else {
                                                num_buf[nlen++] = '0';
                                                num_buf[nlen++] = '.';
                                                size_t zeros = static_cast<size_t>(-exp10 - 1);
                                                for (size_t i = 0; i < zeros; ++i) {
                                                    num_buf[nlen++] = '0';
                                                }
                                                for (size_t i = 0; i < sig_len; ++i) {
                                                    num_buf[nlen++] = digits[i];
                                                }
                                            }
                                        } else {
                                            num_buf[nlen++] = digits[0];
                                            if (sig_len > 1) {
                                                num_buf[nlen++] = '.';
                                                for (size_t i = 1; i < sig_len; ++i) {
                                                    num_buf[nlen++] = digits[i];
                                                }
                                            }
                                            num_buf[nlen++] = 'e';
                                            int abs_exp = exp10;
                                            if (abs_exp >= 0) {
                                                num_buf[nlen++] = '+';
                                            } else {
                                                num_buf[nlen++] = '-';
                                                abs_exp = -abs_exp;
                                            }
                                            char ebuf[12];
                                            size_t elen = 0;
                                            if (abs_exp == 0) {
                                                ebuf[elen++] = '0';
                                            } else {
                                                while (abs_exp > 0) {
                                                    ebuf[elen++] = static_cast<char>('0' + (abs_exp % 10));
                                                    abs_exp /= 10;
                                                }
                                            }
                                            for (size_t i = 0; i < elen; ++i) {
                                                num_buf[nlen++] = ebuf[elen - 1 - i];
                                            }
                                        }
                                    }

                                    size_t pos = out.length();
                                    out.length(pos + nlen);
                                    for (size_t i = 0; i < nlen; ++i) {
                                        out[pos + i] = num_buf[i];
                                    }
                                }
                                frame_t* done = top;
                                top = top->prev;
                                delete done;
                            } else if (cur->m_type == type_t::string_type) {
                                stimela::string& sref = const_cast<stimela::string&>(cur->m_string);
                                size_t slen = sref.size();
                                size_t pos = out.length();
                                out.length(pos + 1);
                                out[pos] = '"';
                                for (size_t i = 0; i < slen; ++i) {
                                    unsigned char c = static_cast<unsigned char>(sref[i]);
                                    if (c == '"' || c == '\\' || c == '\b' || c == '\f' || c == '\n' || c == '\r' || c == '\t') {
                                        size_t p = out.length();
                                        out.length(p + 2);
                                        out[p] = '\\';
                                        if (c == '"') out[p + 1] = '"';
                                        else if (c == '\\') out[p + 1] = '\\';
                                        else if (c == '\b') out[p + 1] = 'b';
                                        else if (c == '\f') out[p + 1] = 'f';
                                        else if (c == '\n') out[p + 1] = 'n';
                                        else if (c == '\r') out[p + 1] = 'r';
                                        else out[p + 1] = 't';
                                    } else if (c < 0x20) {
                                        size_t p = out.length();
                                        out.length(p + 6);
                                        out[p] = '\\';
                                        out[p + 1] = 'u';
                                        out[p + 2] = '0';
                                        out[p + 3] = '0';
                                        out[p + 4] = hex_digits[(c >> 4) & 0x0F];
                                        out[p + 5] = hex_digits[c & 0x0F];
                                    } else {
                                        size_t p = out.length();
                                        out.length(p + 1);
                                        out[p] = static_cast<char>(c);
                                    }
                                }
                                pos = out.length();
                                out.length(pos + 1);
                                out[pos] = '"';

                                frame_t* done = top;
                                top = top->prev;
                                delete done;
                            } else if (cur->m_type == type_t::array_type) {
                                stimela::array<value>* arr = const_cast<stimela::array<value>*>(cur->m_array);
                                size_t len = (arr != nullptr) ? arr->length() : 0;
                                if (!top->opened) {
                                    if (len == 0) {
                                        size_t pos = out.length();
                                        out.length(pos + 2);
                                        out[pos] = '[';
                                        out[pos + 1] = ']';
                                        frame_t* done = top;
                                        top = top->prev;
                                        delete done;
                                    } else {
                                        size_t pos = out.length();
                                        out.length(pos + 1);
                                        out[pos] = '[';
                                        top->opened = true;
                                        top->index = 0;
                                    }
                                } else if (top->index < len) {
                                    if (top->index > 0) {
                                        size_t pos = out.length();
                                        out.length(pos + 1);
                                        out[pos] = ',';
                                    }
                                    if (indent_step > 0) {
                                        size_t pad = (top->depth + 1) * indent_step;
                                        size_t pos = out.length();
                                        out.length(pos + 1 + pad);
                                        out[pos] = '\n';
                                        for (size_t i = 0; i < pad; ++i) {
                                            out[pos + 1 + i] = ' ';
                                        }
                                    }
                                    const value* elem = &((*arr)[top->index]);
                                    size_t next_depth = top->depth + 1;
                                    ++top->index;
                                    top = new frame_t{ elem, 0, next_depth, false, stimela::array<stimela::pair<stimela::string, value>>(), top };
                                } else {
                                    if (indent_step > 0) {
                                        size_t pad = top->depth * indent_step;
                                        size_t pos = out.length();
                                        out.length(pos + 1 + pad);
                                        out[pos] = '\n';
                                        for (size_t i = 0; i < pad; ++i) {
                                            out[pos + 1 + i] = ' ';
                                        }
                                    }
                                    size_t pos = out.length();
                                    out.length(pos + 1);
                                    out[pos] = ']';
                                    frame_t* done = top;
                                    top = top->prev;
                                    delete done;
                                }
                            } else if (cur->m_type == type_t::object_type) {
                                if (!top->opened) {
                                    if (cur->m_object != nullptr) {
                                        top->entries = const_cast<stimela::map<stimela::string, value>*>(cur->m_object)->entries();
                                    }
                                    if (top->entries.length() == 0) {
                                        size_t pos = out.length();
                                        out.length(pos + 2);
                                        out[pos] = '{';
                                        out[pos + 1] = '}';
                                        frame_t* done = top;
                                        top = top->prev;
                                        delete done;
                                    } else {
                                        size_t pos = out.length();
                                        out.length(pos + 1);
                                        out[pos] = '{';
                                        top->opened = true;
                                        top->index = 0;
                                    }
                                } else if (top->index < top->entries.length()) {
                                    if (top->index > 0) {
                                        size_t pos = out.length();
                                        out.length(pos + 1);
                                        out[pos] = ',';
                                    }
                                    if (indent_step > 0) {
                                        size_t pad = (top->depth + 1) * indent_step;
                                        size_t pos = out.length();
                                        out.length(pos + 1 + pad);
                                        out[pos] = '\n';
                                        for (size_t i = 0; i < pad; ++i) {
                                            out[pos + 1 + i] = ' ';
                                        }
                                    }

                                    stimela::string& kref = top->entries[top->index].key;
                                    size_t klen = kref.size();
                                    size_t pos = out.length();
                                    out.length(pos + 1);
                                    out[pos] = '"';
                                    for (size_t i = 0; i < klen; ++i) {
                                        unsigned char c = static_cast<unsigned char>(kref[i]);
                                        if (c == '"' || c == '\\' || c == '\b' || c == '\f' || c == '\n' || c == '\r' || c == '\t') {
                                            size_t p = out.length();
                                            out.length(p + 2);
                                            out[p] = '\\';
                                            if (c == '"') out[p + 1] = '"';
                                            else if (c == '\\') out[p + 1] = '\\';
                                            else if (c == '\b') out[p + 1] = 'b';
                                            else if (c == '\f') out[p + 1] = 'f';
                                            else if (c == '\n') out[p + 1] = 'n';
                                            else if (c == '\r') out[p + 1] = 'r';
                                            else out[p + 1] = 't';
                                        } else if (c < 0x20) {
                                            size_t p = out.length();
                                            out.length(p + 6);
                                            out[p] = '\\';
                                            out[p + 1] = 'u';
                                            out[p + 2] = '0';
                                            out[p + 3] = '0';
                                            out[p + 4] = hex_digits[(c >> 4) & 0x0F];
                                            out[p + 5] = hex_digits[c & 0x0F];
                                        } else {
                                            size_t p = out.length();
                                            out.length(p + 1);
                                            out[p] = static_cast<char>(c);
                                        }
                                    }
                                    pos = out.length();
                                    if (indent_step > 0) {
                                        out.length(pos + 3);
                                        out[pos] = '"';
                                        out[pos + 1] = ':';
                                        out[pos + 2] = ' ';
                                    } else {
                                        out.length(pos + 2);
                                        out[pos] = '"';
                                        out[pos + 1] = ':';
                                    }

                                    const value* elem = &(top->entries[top->index].value);
                                    size_t next_depth = top->depth + 1;
                                    ++top->index;
                                    top = new frame_t{ elem, 0, next_depth, false, stimela::array<stimela::pair<stimela::string, value>>(), top };
                                } else {
                                    if (indent_step > 0) {
                                        size_t pad = top->depth * indent_step;
                                        size_t pos = out.length();
                                        out.length(pos + 1 + pad);
                                        out[pos] = '\n';
                                        for (size_t i = 0; i < pad; ++i) {
                                            out[pos + 1 + i] = ' ';
                                        }
                                    }
                                    size_t pos = out.length();
                                    out.length(pos + 1);
                                    out[pos] = '}';
                                    frame_t* done = top;
                                    top = top->prev;
                                    delete done;
                                }
                            }
                        }
                    } catch (...) {
                        while (top != nullptr) {
                            frame_t* tmp = top;
                            top = top->prev;
                            delete tmp;
                        }
                        throw;
                    }

                    stimela::string result;
                    size_t total_len = out.length();
                    result.size(total_len);
                    for (size_t i = 0; i < total_len; ++i) {
                        result[i] = out[i];
                    }
                    return result;
                }

                value& operator=(const value& other) {
                    if (this == &other) {
                        return *this;
                    }
                    stimela::array<value>* new_arr = nullptr;
                    stimela::map<stimela::string, value>* new_obj = nullptr;
                    if (other.m_type == type_t::array_type && other.m_array != nullptr) {
                        new_arr = new stimela::array<value>(*other.m_array);
                    } else if (other.m_type == type_t::object_type && other.m_object != nullptr) {
                        new_obj = new stimela::map<stimela::string, value>(*other.m_object);
                    }
                    delete this->m_array;
                    delete this->m_object;
                    this->m_type = other.m_type;
                    this->m_boolean = other.m_boolean;
                    this->m_number = other.m_number;
                    this->m_string = other.m_string;
                    this->m_array = new_arr;
                    this->m_object = new_obj;
                    return *this;
                }

                value& operator=(value&& other) {
                    if (this == &other) {
                        return *this;
                    }
                    delete this->m_array;
                    delete this->m_object;
                    this->m_type = other.m_type;
                    this->m_boolean = other.m_boolean;
                    this->m_number = other.m_number;
                    this->m_string = static_cast<stimela::string&&>(other.m_string);
                    this->m_array = other.m_array;
                    this->m_object = other.m_object;

                    other.m_type = type_t::null_type;
                    other.m_boolean = false;
                    other.m_number = 0.0;
                    other.m_array = nullptr;
                    other.m_object = nullptr;
                    return *this;
                }

                bool operator==(const value& other) {
                    if (this->m_type != other.m_type) {
                        return false;
                    }
                    if (this->m_type == type_t::null_type) {
                        return true;
                    }
                    if (this->m_type == type_t::boolean_type) {
                        return this->m_boolean == other.m_boolean;
                    }
                    if (this->m_type == type_t::number_type) {
                        return this->m_number == other.m_number;
                    }
                    if (this->m_type == type_t::string_type) {
                        return this->m_string == other.m_string;
                    }
                    if (this->m_type == type_t::array_type) {
                        size_t len_a = (this->m_array != nullptr) ? this->m_array->length() : 0;
                        size_t len_b = (other.m_array != nullptr) ? const_cast<stimela::array<value>*>(other.m_array)->length() : 0;
                        if (len_a != len_b) {
                            return false;
                        }
                        if (len_a == 0) {
                            return true;
                        }
                        return (*this->m_array) == (*other.m_array);
                    }
                    if (this->m_type == type_t::object_type) {
                        size_t len_a = (this->m_object != nullptr) ? this->m_object->size() : 0;
                        size_t len_b = (other.m_object != nullptr) ? const_cast<stimela::map<stimela::string, value>*>(other.m_object)->size() : 0;
                        if (len_a != len_b) {
                            return false;
                        }
                        if (len_a == 0) {
                            return true;
                        }
                        return (*this->m_object) == (*other.m_object);
                    }
                    return false;
                }

                bool operator!=(const value& other) {
                    return !(*this == other);
                }

        };

        class null : public value {
            private:

                /* left blank */

            protected:

                /* left blank */

            public:

                null() : value() {
                }

                null(const value& other) : value() {
                    if (other.m_type != type_t::null_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not null"));
                    }
                }

                null(const null& other) : value() {
                    (void)other;
                }

                null(null&& other) : value() {
                    (void)other;
                }

                ~null() {
                }

                stimela::string stringify (const size_t space) {
                    (void)space;
                    return stimela::string("null");
                }

                null& operator=(const null& other) {
                    (void)other;
                    return *this;
                }

                null& operator=(null&& other) {
                    (void)other;
                    return *this;
                }

                bool operator==(const null& other) {
                    (void)other;
                    return true;
                }

                bool operator!=(const null& other) {
                    (void)other;
                    return false;
                }

        };

        class boolean : public value {
            private:

                /* left blank */

            protected:

                /* left blank */

            public:

                boolean() : value(false) {
                }

                boolean(const bool val) : value(val) {
                }

                boolean(const value& other) : value(false) {
                    if (other.m_type != type_t::boolean_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not a boolean"));
                    }
                    this->m_boolean = other.m_boolean;
                }

                boolean(const boolean& other) : value(other.m_boolean) {
                }

                boolean(boolean&& other) : value(other.m_boolean) {
                    other.m_boolean = false;
                }

                ~boolean() {
                }

                bool get() {
                    return this->m_boolean;
                }

                void set(const bool val) {
                    this->m_boolean = val;
                }

                operator bool() {
                    return this->m_boolean;
                }

                stimela::string stringify (const size_t space) {
                    (void)space;
                    return this->m_boolean ? stimela::string("true") : stimela::string("false");
                }

                boolean& operator=(const boolean& other) {
                    if (this == &other) {
                        return *this;
                    }
                    this->m_boolean = other.m_boolean;
                    return *this;
                }

                boolean& operator=(boolean&& other) {
                    if (this == &other) {
                        return *this;
                    }
                    this->m_boolean = other.m_boolean;
                    other.m_boolean = false;
                    return *this;
                }

                bool operator==(const boolean& other) {
                    return this->m_boolean == other.m_boolean;
                }

                bool operator!=(const boolean& other) {
                    return this->m_boolean != other.m_boolean;
                }

        };

        class number : public value {
            private:

                /* left blank */

            protected:

                /* left blank */

            public:

                number() : value(0.0) {
                }

                number(const int val) : value(static_cast<double>(val)) {
                }

                number(const int64_t val) : value(static_cast<double>(val)) {
                }

                number(const uint64_t val) : value(static_cast<double>(val)) {
                }

                number(const double val) : value(val) {
                }

                number(const value& other) : value(0.0) {
                    if (other.m_type != type_t::number_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not a number"));
                    }
                    this->m_number = other.m_number;
                }

                number(const number& other) : value(other.m_number) {
                }

                number(number&& other) : value(other.m_number) {
                    other.m_number = 0.0;
                }

                ~number() {
                }

                double get() {
                    return this->m_number;
                }

                void set(const double val) {
                    this->m_number = val;
                }

                operator double() {
                    return this->m_number;
                }

                stimela::string stringify (const size_t space) {
                    (void)space;
                    double d = this->m_number;
                    bool is_nan = (d != d);
                    bool is_inf = !is_nan && ((d - d) != 0.0);
                    if (is_nan || is_inf) {
                        return stimela::string("null");
                    }
                    if (d == 0.0) {
                        return stimela::string("0");
                    }

                    char num_buf[64];
                    size_t nlen = 0;
                    if (d < 0.0) {
                        num_buf[nlen++] = '-';
                        d = -d;
                    }

                    if (d < 9007199254740992.0 && static_cast<double>(static_cast<uint64_t>(d)) == d) {
                        uint64_t iv = static_cast<uint64_t>(d);
                        char rev[20];
                        size_t rlen = 0;
                        while (iv > 0) {
                            rev[rlen++] = static_cast<char>('0' + (iv % 10ULL));
                            iv /= 10ULL;
                        }
                        for (size_t i = 0; i < rlen; ++i) {
                            num_buf[nlen++] = rev[rlen - 1 - i];
                        }
                    } else {
                        double m = d;
                        int exp10 = 0;
                        if (m >= 1e256) { m /= 1e256; exp10 += 256; }
                        if (m >= 1e128) { m /= 1e128; exp10 += 128; }
                        if (m >= 1e64)  { m /= 1e64;  exp10 += 64;  }
                        if (m >= 1e32)  { m /= 1e32;  exp10 += 32;  }
                        if (m >= 1e16)  { m /= 1e16;  exp10 += 16;  }
                        if (m >= 1e8)   { m /= 1e8;   exp10 += 8;   }
                        if (m >= 1e4)   { m /= 1e4;   exp10 += 4;   }
                        if (m >= 1e2)   { m /= 1e2;   exp10 += 2;   }
                        if (m >= 1e1)   { m /= 1e1;   exp10 += 1;   }

                        if (m < 1e-255) { m *= 1e256; exp10 -= 256; }
                        if (m < 1e-127) { m *= 1e128; exp10 -= 128; }
                        if (m < 1e-63)  { m *= 1e64;  exp10 -= 64;  }
                        if (m < 1e-31)  { m *= 1e32;  exp10 -= 32;  }
                        if (m < 1e-15)  { m *= 1e16;  exp10 -= 16;  }
                        if (m < 1e-7)   { m *= 1e8;   exp10 -= 8;   }
                        if (m < 1e-3)   { m *= 1e4;   exp10 -= 4;   }
                        if (m < 1e-1)   { m *= 1e2;   exp10 -= 2;   }
                        if (m < 1.0)    { m *= 1e1;   exp10 -= 1;   }

                        while (m >= 10.0) { m /= 10.0; ++exp10; }
                        while (m < 1.0)   { m *= 10.0; --exp10; }

                        uint64_t scaled = static_cast<uint64_t>(m * 1e14 + 0.5);
                        if (scaled >= 1000000000000000ULL) {
                            scaled /= 10ULL;
                            ++exp10;
                        }

                        char digits[15];
                        for (size_t i = 15; i > 0; --i) {
                            digits[i - 1] = static_cast<char>('0' + (scaled % 10ULL));
                            scaled /= 10ULL;
                        }
                        size_t sig_len = 15;
                        while (sig_len > 1 && digits[sig_len - 1] == '0') {
                            --sig_len;
                        }

                        if (exp10 >= -6 && exp10 < 21) {
                            if (exp10 >= 0) {
                                size_t int_digits = static_cast<size_t>(exp10) + 1;
                                if (int_digits >= sig_len) {
                                    for (size_t i = 0; i < sig_len; ++i) {
                                        num_buf[nlen++] = digits[i];
                                    }
                                    for (size_t i = sig_len; i < int_digits; ++i) {
                                        num_buf[nlen++] = '0';
                                    }
                                } else {
                                    for (size_t i = 0; i < int_digits; ++i) {
                                        num_buf[nlen++] = digits[i];
                                    }
                                    num_buf[nlen++] = '.';
                                    for (size_t i = int_digits; i < sig_len; ++i) {
                                        num_buf[nlen++] = digits[i];
                                    }
                                }
                            } else {
                                num_buf[nlen++] = '0';
                                num_buf[nlen++] = '.';
                                size_t zeros = static_cast<size_t>(-exp10 - 1);
                                for (size_t i = 0; i < zeros; ++i) {
                                    num_buf[nlen++] = '0';
                                }
                                for (size_t i = 0; i < sig_len; ++i) {
                                    num_buf[nlen++] = digits[i];
                                }
                            }
                        } else {
                            num_buf[nlen++] = digits[0];
                            if (sig_len > 1) {
                                num_buf[nlen++] = '.';
                                for (size_t i = 1; i < sig_len; ++i) {
                                    num_buf[nlen++] = digits[i];
                                }
                            }
                            num_buf[nlen++] = 'e';
                            int abs_exp = exp10;
                            if (abs_exp >= 0) {
                                num_buf[nlen++] = '+';
                            } else {
                                num_buf[nlen++] = '-';
                                abs_exp = -abs_exp;
                            }
                            char ebuf[12];
                            size_t elen = 0;
                            if (abs_exp == 0) {
                                ebuf[elen++] = '0';
                            } else {
                                while (abs_exp > 0) {
                                    ebuf[elen++] = static_cast<char>('0' + (abs_exp % 10));
                                    abs_exp /= 10;
                                }
                            }
                            for (size_t i = 0; i < elen; ++i) {
                                num_buf[nlen++] = ebuf[elen - 1 - i];
                            }
                        }
                    }

                    stimela::string result;
                    result.size(nlen);
                    for (size_t i = 0; i < nlen; ++i) {
                        result[i] = num_buf[i];
                    }
                    return result;
                }

                number& operator=(const number& other) {
                    if (this == &other) {
                        return *this;
                    }
                    this->m_number = other.m_number;
                    return *this;
                }

                number& operator=(number&& other) {
                    if (this == &other) {
                        return *this;
                    }
                    this->m_number = other.m_number;
                    other.m_number = 0.0;
                    return *this;
                }

                bool operator==(const number& other) {
                    return this->m_number == other.m_number;
                }

                bool operator!=(const number& other) {
                    return this->m_number != other.m_number;
                }

        };

        class string : public value {
            private:

                /* left blank */

            protected:

                /* left blank */

            public:

                string() : value(stimela::string()) {
                }

                string(const char* val) : value(val) {
                }

                string(const stimela::string& val) : value(val) {
                }

                string(const value& other) : value(stimela::string()) {
                    if (other.m_type != type_t::string_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not a string"));
                    }
                    this->m_string = other.m_string;
                }

                string(const string& other) : value(other.m_string) {
                }

                string(string&& other) : value(stimela::string()) {
                    this->m_string = static_cast<stimela::string&&>(other.m_string);
                    other.m_string = stimela::string();
                }

                ~string() {
                }

                stimela::string get() {
                    return this->m_string;
                }

                void set(const stimela::string& val) {
                    this->m_string = val;
                }

                size_t size() {
                    return this->m_string.size();
                }

                operator stimela::string() {
                    return this->m_string;
                }

                stimela::string stringify (const size_t space) {
                    (void)space;
                    const char* hex_digits = "0123456789abcdef";
                    stimela::array<char> out;
                    size_t slen = this->m_string.size();
                    out.length(1);
                    out[0] = '"';
                    for (size_t i = 0; i < slen; ++i) {
                        unsigned char c = static_cast<unsigned char>(this->m_string[i]);
                        if (c == '"' || c == '\\' || c == '\b' || c == '\f' || c == '\n' || c == '\r' || c == '\t') {
                            size_t p = out.length();
                            out.length(p + 2);
                            out[p] = '\\';
                            if (c == '"') out[p + 1] = '"';
                            else if (c == '\\') out[p + 1] = '\\';
                            else if (c == '\b') out[p + 1] = 'b';
                            else if (c == '\f') out[p + 1] = 'f';
                            else if (c == '\n') out[p + 1] = 'n';
                            else if (c == '\r') out[p + 1] = 'r';
                            else out[p + 1] = 't';
                        } else if (c < 0x20) {
                            size_t p = out.length();
                            out.length(p + 6);
                            out[p] = '\\';
                            out[p + 1] = 'u';
                            out[p + 2] = '0';
                            out[p + 3] = '0';
                            out[p + 4] = hex_digits[(c >> 4) & 0x0F];
                            out[p + 5] = hex_digits[c & 0x0F];
                        } else {
                            size_t p = out.length();
                            out.length(p + 1);
                            out[p] = static_cast<char>(c);
                        }
                    }
                    size_t p = out.length();
                    out.length(p + 1);
                    out[p] = '"';

                    stimela::string result;
                    size_t total = out.length();
                    result.size(total);
                    for (size_t i = 0; i < total; ++i) {
                        result[i] = out[i];
                    }
                    return result;
                }

                string& operator=(const string& other) {
                    if (this == &other) {
                        return *this;
                    }
                    this->m_string = other.m_string;
                    return *this;
                }

                string& operator=(string&& other) {
                    if (this == &other) {
                        return *this;
                    }
                    this->m_string = static_cast<stimela::string&&>(other.m_string);
                    other.m_string = stimela::string();
                    return *this;
                }

                bool operator==(const string& other) {
                    return this->m_string == other.m_string;
                }

                bool operator!=(const string& other) {
                    return this->m_string != other.m_string;
                }

        };

        class array : public value {
            private:

                /* left blank */

            protected:

                /* left blank */

            public:

                array() : value(stimela::array<value>()) {
                }

                array(const stimela::array<value>& val) : value(val) {
                }

                array(const std::initializer_list<value>& initializer_list) : value(stimela::array<value>(initializer_list)) {
                }

                array(const value& other) : value() {
                    if (other.m_type != type_t::array_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not an array"));
                    }
                    this->m_type = type_t::array_type;
                    this->m_array = (other.m_array != nullptr) ? new stimela::array<value>(*other.m_array) : new stimela::array<value>();
                }

                array(const array& other) : value() {
                    this->m_type = type_t::array_type;
                    this->m_array = (other.m_array != nullptr) ? new stimela::array<value>(*other.m_array) : new stimela::array<value>();
                }

                array(array&& other) : value() {
                    this->m_type = type_t::array_type;
                    this->m_array = other.m_array;
                    other.m_array = nullptr;
                    other.m_type = type_t::array_type;
                }

                ~array() {
                }

                size_t length() {
                    return (this->m_array != nullptr) ? this->m_array->length() : 0;
                }

                void push(const value& val) {
                    if (this->m_array == nullptr) {
                        this->m_array = new stimela::array<value>();
                    }
                    size_t len = this->m_array->length();
                    this->m_array->length(len + 1);
                    (*this->m_array)[len] = val;
                }

                value pop() {
                    if (this->m_array == nullptr || this->m_array->length() == 0) {
                        return value();
                    }
                    size_t len = this->m_array->length();
                    value popped = (*this->m_array)[len - 1];
                    this->m_array->length(len - 1);
                    return popped;
                }

                value at(const size_t index) {
                    if (this->m_array == nullptr || index >= this->m_array->length()) {
                        return value();
                    }
                    return (*this->m_array)[index];
                }

                void clear() {
                    if (this->m_array != nullptr) {
                        this->m_array->length(0);
                    }
                }

                stimela::array<value>& get() {
                    if (this->m_array == nullptr) {
                        this->m_array = new stimela::array<value>();
                    }
                    return *this->m_array;
                }

                value& operator[](const size_t index) {
                    if (this->m_array == nullptr || index >= this->m_array->length()) {
                        throw stimela::error(stimela::string("RangeError"), stimela::string("JSON array index out of bounds"));
                    }
                    return (*this->m_array)[index];
                }

                stimela::string stringify (const size_t space) {
                    return value::stringify(space);
                }

                array& operator=(const array& other) {
                    if (this == &other) {
                        return *this;
                    }
                    stimela::array<value>* new_arr = (other.m_array != nullptr) ? new stimela::array<value>(*other.m_array) : new stimela::array<value>();
                    delete this->m_array;
                    this->m_array = new_arr;
                    this->m_type = type_t::array_type;
                    return *this;
                }

                array& operator=(array&& other) {
                    if (this == &other) {
                        return *this;
                    }
                    delete this->m_array;
                    this->m_array = other.m_array;
                    this->m_type = type_t::array_type;
                    other.m_array = nullptr;
                    other.m_type = type_t::array_type;
                    return *this;
                }

                bool operator==(const array& other) {
                    size_t len_a = (this->m_array != nullptr) ? this->m_array->length() : 0;
                    size_t len_b = (other.m_array != nullptr) ? const_cast<stimela::array<value>*>(other.m_array)->length() : 0;
                    if (len_a != len_b) {
                        return false;
                    }
                    if (len_a == 0) {
                        return true;
                    }
                    return (*this->m_array) == (*other.m_array);
                }

                bool operator!=(const array& other) {
                    return !(*this == other);
                }

        };

        class object : public value {
            private:

                /* left blank */

            protected:

                /* left blank */

            public:

                object() : value(stimela::map<stimela::string, value>()) {
                }

                object(const stimela::map<stimela::string, value>& val) : value(val) {
                }

                object(const std::initializer_list<stimela::pair<stimela::string, value>>& initializer_list)
                    : value(stimela::map<stimela::string, value>(initializer_list)) {
                }

                object(const value& other) : value() {
                    if (other.m_type != type_t::object_type) {
                        throw stimela::error(stimela::string("TypeError"), stimela::string("JSON value is not an object"));
                    }
                    this->m_type = type_t::object_type;
                    this->m_object = (other.m_object != nullptr) ? new stimela::map<stimela::string, value>(*other.m_object) : new stimela::map<stimela::string, value>();
                }

                object(const object& other) : value() {
                    this->m_type = type_t::object_type;
                    this->m_object = (other.m_object != nullptr) ? new stimela::map<stimela::string, value>(*other.m_object) : new stimela::map<stimela::string, value>();
                }

                object(object&& other) : value() {
                    this->m_type = type_t::object_type;
                    this->m_object = other.m_object;
                    other.m_object = nullptr;
                    other.m_type = type_t::object_type;
                }

                ~object() {
                }

                size_t size() {
                    return (this->m_object != nullptr) ? this->m_object->size() : 0;
                }

                bool has(const stimela::string& key) {
                    return (this->m_object != nullptr) ? this->m_object->has(key) : false;
                }

                value get(const stimela::string& key) {
                    if (this->m_object == nullptr) {
                        return value();
                    }
                    return this->m_object->get(key);
                }

                void set(const stimela::string& key, const value& val) {
                    if (this->m_object == nullptr) {
                        this->m_object = new stimela::map<stimela::string, value>();
                    }
                    this->m_object->set(key, val);
                }

                bool remove(const stimela::string& key) {
                    if (this->m_object == nullptr) {
                        return false;
                    }
                    return this->m_object->remove(key);
                }

                void clear() {
                    if (this->m_object != nullptr) {
                        this->m_object->clear();
                    }
                }

                stimela::array<stimela::string> keys() {
                    if (this->m_object == nullptr) {
                        return stimela::array<stimela::string>();
                    }
                    return this->m_object->keys();
                }

                stimela::array<value> values() {
                    if (this->m_object == nullptr) {
                        return stimela::array<value>();
                    }
                    return this->m_object->values();
                }

                stimela::array<stimela::pair<stimela::string, value>> entries() {
                    if (this->m_object == nullptr) {
                        return stimela::array<stimela::pair<stimela::string, value>>();
                    }
                    return this->m_object->entries();
                }

                value operator[](const stimela::string& key) {
                    if (this->m_object == nullptr) {
                        return value();
                    }
                    return this->m_object->get(key);
                }

                stimela::string stringify (const size_t space) {
                    return value::stringify(space);
                }

                object& operator=(const object& other) {
                    if (this == &other) {
                        return *this;
                    }
                    stimela::map<stimela::string, value>* new_obj = (other.m_object != nullptr)
                        ? new stimela::map<stimela::string, value>(*other.m_object)
                        : new stimela::map<stimela::string, value>();
                    delete this->m_object;
                    this->m_object = new_obj;
                    this->m_type = type_t::object_type;
                    return *this;
                }

                object& operator=(object&& other) {
                    if (this == &other) {
                        return *this;
                    }
                    delete this->m_object;
                    this->m_object = other.m_object;
                    this->m_type = type_t::object_type;
                    other.m_object = nullptr;
                    other.m_type = type_t::object_type;
                    return *this;
                }

                bool operator==(const object& other) {
                    size_t len_a = (this->m_object != nullptr) ? this->m_object->size() : 0;
                    size_t len_b = (other.m_object != nullptr) ? const_cast<stimela::map<stimela::string, value>*>(other.m_object)->size() : 0;
                    if (len_a != len_b) {
                        return false;
                    }
                    if (len_a == 0) {
                        return true;
                    }
                    return (*this->m_object) == (*other.m_object);
                }

                bool operator!=(const object& other) {
                    return !(*this == other);
                }

        };

        value parse(const stimela::string& pattern) {
            stimela::string& s = const_cast<stimela::string&>(pattern);
            size_t len = s.size();
            size_t pos = 0;

            struct parse_frame_t {
                bool is_object;
                value container;
                stimela::string pending_key;
                parse_frame_t* prev;
            };

            enum class state_t {
                expect_value,
                expect_key
            };

            parse_frame_t* top = nullptr;
            state_t state = state_t::expect_value;
            value root;
            bool done = false;

            try {
                while (!done) {
                    while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                        ++pos;
                    }
                    if (pos >= len) {
                        throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unexpected end of JSON input"));
                    }

                    value completed;
                    bool has_completed = false;
                    char ch = s[pos];

                    if (state == state_t::expect_key || ch == '"') {
                        if (ch != '"') {
                            throw stimela::error(stimela::string("SyntaxError"), stimela::string("Expected property name string in JSON"));
                        }
                        ++pos;
                        stimela::array<char> str_buf;
                        bool closed = false;
                        while (pos < len) {
                            unsigned char c = static_cast<unsigned char>(s[pos++]);
                            if (c == '"') {
                                closed = true;
                                break;
                            }
                            if (c < 0x20) {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unescaped control character in JSON string"));
                            }
                            if (c == '\\') {
                                if (pos >= len) {
                                    throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unterminated escape sequence in JSON string"));
                                }
                                char esc = s[pos++];
                                if (esc == '"' || esc == '\\' || esc == '/' || esc == 'b' || esc == 'f' || esc == 'n' || esc == 'r' || esc == 't') {
                                    char decoded = esc;
                                    if (esc == 'b') decoded = '\b';
                                    else if (esc == 'f') decoded = '\f';
                                    else if (esc == 'n') decoded = '\n';
                                    else if (esc == 'r') decoded = '\r';
                                    else if (esc == 't') decoded = '\t';
                                    size_t p = str_buf.length();
                                    str_buf.length(p + 1);
                                    str_buf[p] = decoded;
                                } else if (esc == 'u') {
                                    if (pos + 4 > len) {
                                        throw stimela::error(stimela::string("SyntaxError"), stimela::string("Incomplete unicode escape in JSON string"));
                                    }
                                    uint32_t cp = 0;
                                    for (size_t k = 0; k < 4; ++k) {
                                        char hc = s[pos++];
                                        uint32_t hv = 0;
                                        if (hc >= '0' && hc <= '9') hv = static_cast<uint32_t>(hc - '0');
                                        else if (hc >= 'a' && hc <= 'f') hv = static_cast<uint32_t>(hc - 'a' + 10);
                                        else if (hc >= 'A' && hc <= 'F') hv = static_cast<uint32_t>(hc - 'A' + 10);
                                        else throw stimela::error(stimela::string("SyntaxError"), stimela::string("Invalid hex digit in unicode escape"));
                                        cp = (cp << 4) | hv;
                                    }
                                    if (cp >= 0xD800u && cp <= 0xDBFFu && pos + 6 <= len && s[pos] == '\\' && s[pos + 1] == 'u') {
                                        uint32_t low = 0;
                                        bool valid_low = true;
                                        for (size_t k = 0; k < 4; ++k) {
                                            char hc = s[pos + 2 + k];
                                            uint32_t hv = 0;
                                            if (hc >= '0' && hc <= '9') hv = static_cast<uint32_t>(hc - '0');
                                            else if (hc >= 'a' && hc <= 'f') hv = static_cast<uint32_t>(hc - 'a' + 10);
                                            else if (hc >= 'A' && hc <= 'F') hv = static_cast<uint32_t>(hc - 'A' + 10);
                                            else { valid_low = false; break; }
                                            low = (low << 4) | hv;
                                        }
                                        if (valid_low && low >= 0xDC00u && low <= 0xDFFFu) {
                                            pos += 6;
                                            cp = 0x10000u + ((cp - 0xD800u) << 10) + (low - 0xDC00u);
                                        }
                                    }
                                    if (cp <= 0x7Fu) {
                                        size_t p = str_buf.length();
                                        str_buf.length(p + 1);
                                        str_buf[p] = static_cast<char>(cp);
                                    } else if (cp <= 0x7FFu) {
                                        size_t p = str_buf.length();
                                        str_buf.length(p + 2);
                                        str_buf[p] = static_cast<char>(0xC0u | (cp >> 6));
                                        str_buf[p + 1] = static_cast<char>(0x80u | (cp & 0x3Fu));
                                    } else if (cp <= 0xFFFFu) {
                                        size_t p = str_buf.length();
                                        str_buf.length(p + 3);
                                        str_buf[p] = static_cast<char>(0xE0u | (cp >> 12));
                                        str_buf[p + 1] = static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu));
                                        str_buf[p + 2] = static_cast<char>(0x80u | (cp & 0x3Fu));
                                    } else {
                                        size_t p = str_buf.length();
                                        str_buf.length(p + 4);
                                        str_buf[p] = static_cast<char>(0xF0u | (cp >> 18));
                                        str_buf[p + 1] = static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu));
                                        str_buf[p + 2] = static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu));
                                        str_buf[p + 3] = static_cast<char>(0x80u | (cp & 0x3Fu));
                                    }
                                } else {
                                    throw stimela::error(stimela::string("SyntaxError"), stimela::string("Invalid escape sequence in JSON string"));
                                }
                            } else {
                                size_t p = str_buf.length();
                                str_buf.length(p + 1);
                                str_buf[p] = static_cast<char>(c);
                            }
                        }
                        if (!closed) {
                            throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unterminated string in JSON"));
                        }

                        stimela::string parsed_str;
                        size_t out_len = str_buf.length();
                        parsed_str.size(out_len);
                        for (size_t i = 0; i < out_len; ++i) {
                            parsed_str[i] = str_buf[i];
                        }

                        if (state == state_t::expect_key) {
                            while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                                ++pos;
                            }
                            if (pos >= len || s[pos] != ':') {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Expected ':' after property name in JSON"));
                            }
                            ++pos;
                            top->pending_key = static_cast<stimela::string&&>(parsed_str);
                            state = state_t::expect_value;
                        } else {
                            completed = value(parsed_str);
                            has_completed = true;
                        }
                    } else if (ch == '{') {
                        ++pos;
                        while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                            ++pos;
                        }
                        if (pos < len && s[pos] == '}') {
                            ++pos;
                            completed = object();
                            has_completed = true;
                        } else {
                            top = new parse_frame_t{ true, object(), stimela::string(), top };
                            state = state_t::expect_key;
                        }
                    } else if (ch == '[') {
                        ++pos;
                        while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                            ++pos;
                        }
                        if (pos < len && s[pos] == ']') {
                            ++pos;
                            completed = array();
                            has_completed = true;
                        } else {
                            top = new parse_frame_t{ false, array(), stimela::string(), top };
                            state = state_t::expect_value;
                        }
                    } else if (ch == 't') {
                        if (pos + 4 > len || s[pos + 1] != 'r' || s[pos + 2] != 'u' || s[pos + 3] != 'e') {
                            throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unexpected token in JSON"));
                        }
                        pos += 4;
                        completed = boolean(true);
                        has_completed = true;
                    } else if (ch == 'f') {
                        if (pos + 5 > len || s[pos + 1] != 'a' || s[pos + 2] != 'l' || s[pos + 3] != 's' || s[pos + 4] != 'e') {
                            throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unexpected token in JSON"));
                        }
                        pos += 5;
                        completed = boolean(false);
                        has_completed = true;
                    } else if (ch == 'n') {
                        if (pos + 4 > len || s[pos + 1] != 'u' || s[pos + 2] != 'l' || s[pos + 3] != 'l') {
                            throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unexpected token in JSON"));
                        }
                        pos += 4;
                        completed = null();
                        has_completed = true;
                    } else if (ch == '-' || (ch >= '0' && ch <= '9')) {
                        bool neg = false;
                        if (ch == '-') {
                            neg = true;
                            ++pos;
                            if (pos >= len) {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Invalid number in JSON"));
                            }
                        }

                        uint64_t mantissa = 0;
                        size_t sig_digits = 0;
                        int64_t exp_adj = 0;

                        if (s[pos] == '0') {
                            ++pos;
                            if (pos < len && s[pos] >= '0' && s[pos] <= '9') {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Leading zero not allowed in JSON number"));
                            }
                        } else if (s[pos] >= '1' && s[pos] <= '9') {
                            while (pos < len && s[pos] >= '0' && s[pos] <= '9') {
                                uint64_t dig = static_cast<uint64_t>(s[pos++] - '0');
                                if (sig_digits < 19) {
                                    mantissa = mantissa * 10ULL + dig;
                                    ++sig_digits;
                                } else {
                                    ++exp_adj;
                                }
                            }
                        } else {
                            throw stimela::error(stimela::string("SyntaxError"), stimela::string("Invalid number in JSON"));
                        }

                        if (pos < len && s[pos] == '.') {
                            ++pos;
                            if (pos >= len || s[pos] < '0' || s[pos] > '9') {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unterminated fractional number in JSON"));
                            }
                            while (pos < len && s[pos] >= '0' && s[pos] <= '9') {
                                uint64_t dig = static_cast<uint64_t>(s[pos++] - '0');
                                if (mantissa == 0 && dig == 0) {
                                    --exp_adj;
                                } else if (sig_digits < 19) {
                                    mantissa = mantissa * 10ULL + dig;
                                    ++sig_digits;
                                    --exp_adj;
                                }
                            }
                        }

                        int64_t exp_val = 0;
                        if (pos < len && (s[pos] == 'e' || s[pos] == 'E')) {
                            ++pos;
                            bool exp_neg = false;
                            if (pos < len && (s[pos] == '+' || s[pos] == '-')) {
                                exp_neg = (s[pos] == '-');
                                ++pos;
                            }
                            if (pos >= len || s[pos] < '0' || s[pos] > '9') {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Invalid exponent in JSON number"));
                            }
                            while (pos < len && s[pos] >= '0' && s[pos] <= '9') {
                                if (exp_val < 10000) {
                                    exp_val = exp_val * 10 + static_cast<int64_t>(s[pos] - '0');
                                }
                                ++pos;
                            }
                            if (exp_neg) {
                                exp_val = -exp_val;
                            }
                        }

                        double num = 0.0;
                        if (mantissa == 0) {
                            num = neg ? -0.0 : 0.0;
                        } else {
                            num = static_cast<double>(mantissa);
                            int64_t total_exp = exp_val + exp_adj;
                            if (total_exp > 308) {
                                num = 1e308 * 1e308;
                            } else if (total_exp < -324) {
                                num = 0.0;
                            } else if (total_exp > 0) {
                                uint64_t e = static_cast<uint64_t>(total_exp);
                                if (e & 1ULL)   num *= 1e1;
                                if (e & 2ULL)   num *= 1e2;
                                if (e & 4ULL)   num *= 1e4;
                                if (e & 8ULL)   num *= 1e8;
                                if (e & 16ULL)  num *= 1e16;
                                if (e & 32ULL)  num *= 1e32;
                                if (e & 64ULL)  num *= 1e64;
                                if (e & 128ULL) num *= 1e128;
                                if (e & 256ULL) num *= 1e256;
                            } else if (total_exp < 0) {
                                uint64_t e = static_cast<uint64_t>(-total_exp);
                                if (e & 1ULL)   num /= 1e1;
                                if (e & 2ULL)   num /= 1e2;
                                if (e & 4ULL)   num /= 1e4;
                                if (e & 8ULL)   num /= 1e8;
                                if (e & 16ULL)  num /= 1e16;
                                if (e & 32ULL)  num /= 1e32;
                                if (e & 64ULL)  num /= 1e64;
                                if (e & 128ULL) num /= 1e128;
                                if (e & 256ULL) num /= 1e256;
                            }
                            if (neg) {
                                num = -num;
                            }
                        }

                        completed = number(num);
                        has_completed = true;
                    } else {
                        throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unexpected token in JSON"));
                    }

                    while (has_completed) {
                        if (top == nullptr) {
                            root = static_cast<value&&>(completed);
                            done = true;
                            has_completed = false;
                        } else if (top->is_object) {
                            top->container.as_object().set(top->pending_key, completed);
                            while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                                ++pos;
                            }
                            if (pos < len && s[pos] == ',') {
                                ++pos;
                                state = state_t::expect_key;
                                has_completed = false;
                            } else if (pos < len && s[pos] == '}') {
                                ++pos;
                                completed = static_cast<value&&>(top->container);
                                parse_frame_t* old = top;
                                top = top->prev;
                                delete old;
                            } else {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Expected ',' or '}' in JSON object"));
                            }
                        } else {
                            stimela::array<value>& arr = top->container.as_array();
                            size_t alen = arr.length();
                            arr.length(alen + 1);
                            arr[alen] = static_cast<value&&>(completed);
                            while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                                ++pos;
                            }
                            if (pos < len && s[pos] == ',') {
                                ++pos;
                                state = state_t::expect_value;
                                has_completed = false;
                            } else if (pos < len && s[pos] == ']') {
                                ++pos;
                                completed = static_cast<value&&>(top->container);
                                parse_frame_t* old = top;
                                top = top->prev;
                                delete old;
                            } else {
                                throw stimela::error(stimela::string("SyntaxError"), stimela::string("Expected ',' or ']' in JSON array"));
                            }
                        }
                    }
                }

                while (pos < len && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) {
                    ++pos;
                }
                if (pos != len) {
                    throw stimela::error(stimela::string("SyntaxError"), stimela::string("Unexpected non-whitespace character after JSON data"));
                }
            } catch (...) {
                while (top != nullptr) {
                    parse_frame_t* tmp = top;
                    top = top->prev;
                    delete tmp;
                }
                throw;
            }

            return root;
        }

    };
};

#endif