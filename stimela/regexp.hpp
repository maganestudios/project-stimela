#ifndef _stimela_regexp_hpp_
#define _stimela_regexp_hpp_

#include <stimela/standard.hpp>
#include <stimela/string.hpp>
#include <stimela/error.hpp>

namespace stimela {
    class regexp {
        private:

            enum op_t {
                OP_CHAR,
                OP_ANY,
                OP_CLASS,
                OP_BOL,
                OP_EOL,
                OP_WB,
                OP_NWB,
                OP_JMP,
                OP_SPLIT,
                OP_MATCH
            };

            struct inst_t {
                op_t op;
                size_t x;
                size_t y;
            };

            struct cclass_t {
                uint64_t bits[4];
            };

            string m_source;

            string m_flags;

            bool m_global;

            bool m_ignore_case;

            bool m_multiline;

            bool m_dot_all;

            bool m_unicode;

            bool m_unicode_sets;

            bool m_sticky;

            bool m_has_indices;

            inst_t* m_prog;

            size_t m_prog_len;

            cclass_t* m_classes;

            size_t m_class_len;

        protected:

            /* left blank */

        public:

            regexp() : regexp(string(), string()) {
            }

            regexp(const string& search) : regexp(search, string()) {
            }

            regexp(const string& search, const string& flags) {
                this->m_source = search;
                this->m_flags = flags;
                this->m_global = false;
                this->m_ignore_case = false;
                this->m_multiline = false;
                this->m_dot_all = false;
                this->m_unicode = false;
                this->m_unicode_sets = false;
                this->m_sticky = false;
                this->m_has_indices = false;
                this->m_prog = nullptr;
                this->m_prog_len = 0;
                this->m_classes = nullptr;
                this->m_class_len = 0;

                string& fl = const_cast<string&>(flags);
                size_t fl_len = fl.size();
                for (size_t i = 0; i < fl_len; ++i) {
                    char fc = fl[i];
                    if (fc == 'g') {
                        if (this->m_global) throw error(string("SyntaxError"), string("Duplicate regular expression flag"));
                        this->m_global = true;
                    } else if (fc == 'i') {
                        if (this->m_ignore_case) throw error(string("SyntaxError"), string("Duplicate regular expression flag"));
                        this->m_ignore_case = true;
                    } else if (fc == 'm') {
                        if (this->m_multiline) throw error(string("SyntaxError"), string("Duplicate regular expression flag"));
                        this->m_multiline = true;
                    } else if (fc == 's') {
                        if (this->m_dot_all) throw error(string("SyntaxError"), string("Duplicate regular expression flag"));
                        this->m_dot_all = true;
                    } else if (fc == 'u') {
                        if (this->m_unicode || this->m_unicode_sets) throw error(string("SyntaxError"), string("Invalid regular expression flags"));
                        this->m_unicode = true;
                    } else if (fc == 'v') {
                        if (this->m_unicode_sets || this->m_unicode) throw error(string("SyntaxError"), string("Invalid regular expression flags"));
                        this->m_unicode_sets = true;
                    } else if (fc == 'y') {
                        if (this->m_sticky) throw error(string("SyntaxError"), string("Duplicate regular expression flag"));
                        this->m_sticky = true;
                    } else if (fc == 'd') {
                        if (this->m_has_indices) throw error(string("SyntaxError"), string("Duplicate regular expression flag"));
                        this->m_has_indices = true;
                    } else {
                        throw error(string("SyntaxError"), string("Invalid regular expression flag"));
                    }
                }

                struct group_frame_t {
                    size_t group_start;
                    size_t curr_alt_start;
                    size_t prev_split;
                    size_t last_atom_start;
                    bool has_atom;
                    size_t* end_jmps;
                    size_t end_jmp_len;
                    size_t end_jmp_cap;
                };

                const size_t invalid_idx = static_cast<size_t>(-1);
                const size_t max_prog_limit = 65536;

                inst_t* prog = nullptr;
                size_t prog_len = 0;
                size_t prog_cap = 32;

                cclass_t* classes = nullptr;
                size_t class_len = 0;
                size_t class_cap = 8;

                group_frame_t* frames = nullptr;
                size_t frame_depth = 0;
                size_t frame_cap = 16;

                inst_t* orig_atom = nullptr;

                try {
                    prog = new inst_t[prog_cap];
                    classes = new cclass_t[class_cap];
                    frames = new group_frame_t[frame_cap];

                    prog[prog_len++] = inst_t{ OP_JMP, 1, 0 };
                    frames[frame_depth++] = group_frame_t{ 0, 1, invalid_idx, 1, false, nullptr, 0, 0 };

                    string& pat = const_cast<string&>(search);
                    size_t pat_len = pat.size();
                    size_t i = 0;

                    while (i < pat_len) {
                        char c = pat[i];

                        if (c == '(') {
                            ++i;
                            if (i < pat_len && pat[i] == '?') {
                                ++i;
                                if (i >= pat_len) {
                                    throw error(string("SyntaxError"), string("Invalid group in regular expression"));
                                }
                                if (pat[i] == ':') {
                                    ++i;
                                } else if (pat[i] == '<' && (i + 1 < pat_len && pat[i + 1] != '=' && pat[i + 1] != '!')) {
                                    ++i;
                                    size_t name_start = i;
                                    while (i < pat_len && pat[i] != '>') {
                                        ++i;
                                    }
                                    if (i >= pat_len || i == name_start) {
                                        throw error(string("SyntaxError"), string("Invalid capture group name"));
                                    }
                                    ++i;
                                } else {
                                    throw error(string("SyntaxError"), string("Unsupported or invalid group syntax in regular expression"));
                                }
                            }

                            if (prog_len >= prog_cap) {
                                size_t new_cap = prog_cap * 2;
                                inst_t* np = new inst_t[new_cap];
                                for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                delete[] prog;
                                prog = np;
                                prog_cap = new_cap;
                            }
                            size_t gstart = prog_len;
                            prog[prog_len++] = inst_t{ OP_JMP, gstart + 1, 0 };

                            if (frame_depth >= frame_cap) {
                                size_t new_cap = frame_cap * 2;
                                group_frame_t* nf = new group_frame_t[new_cap];
                                for (size_t k = 0; k < frame_depth; ++k) nf[k] = frames[k];
                                delete[] frames;
                                frames = nf;
                                frame_cap = new_cap;
                            }
                            frames[frame_depth++] = group_frame_t{ gstart, gstart + 1, invalid_idx, gstart + 1, false, nullptr, 0, 0 };
                        } else if (c == ')') {
                            if (frame_depth <= 1) {
                                throw error(string("SyntaxError"), string("Unmatched ')' in regular expression"));
                            }
                            group_frame_t closed = frames[--frame_depth];
                            size_t gend = prog_len;
                            for (size_t k = 0; k < closed.end_jmp_len; ++k) {
                                prog[closed.end_jmps[k]].x = gend;
                            }
                            delete[] closed.end_jmps;

                            frames[frame_depth - 1].last_atom_start = closed.group_start;
                            frames[frame_depth - 1].has_atom = true;
                            ++i;
                        } else if (c == '|') {
                            group_frame_t& top = frames[frame_depth - 1];
                            if (prog_len + 2 > prog_cap) {
                                size_t new_cap = prog_cap * 2;
                                while (new_cap < prog_len + 2) new_cap *= 2;
                                inst_t* np = new inst_t[new_cap];
                                for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                delete[] prog;
                                prog = np;
                                prog_cap = new_cap;
                            }
                            size_t end_jmp = prog_len;
                            prog[prog_len++] = inst_t{ OP_JMP, 0, 0 };

                            if (top.end_jmp_len >= top.end_jmp_cap) {
                                size_t new_cap = top.end_jmp_cap == 0 ? 4 : top.end_jmp_cap * 2;
                                size_t* nj = new size_t[new_cap];
                                for (size_t k = 0; k < top.end_jmp_len; ++k) nj[k] = top.end_jmps[k];
                                delete[] top.end_jmps;
                                top.end_jmps = nj;
                                top.end_jmp_cap = new_cap;
                            }
                            top.end_jmps[top.end_jmp_len++] = end_jmp;

                            size_t split_idx = prog_len;
                            prog[prog_len++] = inst_t{ OP_SPLIT, top.curr_alt_start, split_idx + 1 };

                            if (top.prev_split == invalid_idx) {
                                prog[top.group_start].x = split_idx;
                            } else {
                                prog[top.prev_split].y = split_idx;
                            }
                            top.prev_split = split_idx;
                            top.curr_alt_start = split_idx + 1;
                            top.last_atom_start = top.curr_alt_start;
                            top.has_atom = false;
                            ++i;
                        } else if (c == '*' || c == '+' || c == '?' || c == '{') {
                            bool is_quant = true;
                            size_t min_rep = 0;
                            size_t max_rep = 0;
                            bool has_max = false;
                            size_t next_i = i + 1;

                            if (c == '*') {
                                min_rep = 0;
                                has_max = false;
                            } else if (c == '+') {
                                min_rep = 1;
                                has_max = false;
                            } else if (c == '?') {
                                min_rep = 0;
                                max_rep = 1;
                                has_max = true;
                            } else {
                                size_t p = i + 1;
                                bool valid_brace = false;
                                if (p < pat_len && pat[p] >= '0' && pat[p] <= '9') {
                                    size_t v1 = 0;
                                    bool overflow = false;
                                    while (p < pat_len && pat[p] >= '0' && pat[p] <= '9') {
                                        size_t dig = static_cast<size_t>(pat[p++] - '0');
                                        if (v1 > max_prog_limit) overflow = true;
                                        else v1 = v1 * 10 + dig;
                                    }
                                    if (p < pat_len && pat[p] == '}') {
                                        if (overflow) throw error(string("RangeError"), string("Quantifier value too large"));
                                        min_rep = v1;
                                        max_rep = v1;
                                        has_max = true;
                                        next_i = p + 1;
                                        valid_brace = true;
                                    } else if (p < pat_len && pat[p] == ',') {
                                        ++p;
                                        if (p < pat_len && pat[p] == '}') {
                                            if (overflow) throw error(string("RangeError"), string("Quantifier value too large"));
                                            min_rep = v1;
                                            has_max = false;
                                            next_i = p + 1;
                                            valid_brace = true;
                                        } else if (p < pat_len && pat[p] >= '0' && pat[p] <= '9') {
                                            size_t v2 = 0;
                                            while (p < pat_len && pat[p] >= '0' && pat[p] <= '9') {
                                                size_t dig = static_cast<size_t>(pat[p++] - '0');
                                                if (v2 > max_prog_limit) overflow = true;
                                                else v2 = v2 * 10 + dig;
                                            }
                                            if (p < pat_len && pat[p] == '}') {
                                                if (overflow) throw error(string("RangeError"), string("Quantifier value too large"));
                                                min_rep = v1;
                                                max_rep = v2;
                                                has_max = true;
                                                next_i = p + 1;
                                                valid_brace = true;
                                            }
                                        }
                                    }
                                }
                                if (!valid_brace) {
                                    if (this->m_unicode || this->m_unicode_sets) {
                                        throw error(string("SyntaxError"), string("Lone quantifier bracket in regular expression"));
                                    }
                                    is_quant = false;
                                }
                            }

                            if (!is_quant) {
                                if (prog_len >= prog_cap) {
                                    size_t new_cap = prog_cap * 2;
                                    inst_t* np = new inst_t[new_cap];
                                    for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                    delete[] prog;
                                    prog = np;
                                    prog_cap = new_cap;
                                }
                                group_frame_t& top = frames[frame_depth - 1];
                                top.last_atom_start = prog_len;
                                top.has_atom = true;
                                prog[prog_len++] = inst_t{ OP_CHAR, static_cast<size_t>(static_cast<unsigned char>('{')), 0 };
                                ++i;
                            } else {
                                group_frame_t& top = frames[frame_depth - 1];
                                if (!top.has_atom) {
                                    throw error(string("SyntaxError"), string("Nothing to repeat in regular expression"));
                                }
                                if (has_max && min_rep > max_rep) {
                                    throw error(string("SyntaxError"), string("Numbers out of order in {} quantifier"));
                                }

                                bool lazy = false;
                                if (next_i < pat_len && pat[next_i] == '?') {
                                    lazy = true;
                                    ++next_i;
                                }
                                i = next_i;

                                size_t atom_start = top.last_atom_start;
                                size_t atom_len = prog_len - atom_start;

                                if (min_rep == 0 && has_max && max_rep == 0) {
                                    prog_len = atom_start;
                                } else if (min_rep == 0 && !has_max) {
                                    if (prog_len + 2 > prog_cap) {
                                        size_t new_cap = prog_cap * 2;
                                        while (new_cap < prog_len + 2) new_cap *= 2;
                                        inst_t* np = new inst_t[new_cap];
                                        for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                        delete[] prog;
                                        prog = np;
                                        prog_cap = new_cap;
                                    }
                                    for (size_t k = prog_len; k > atom_start; --k) {
                                        prog[k] = prog[k - 1];
                                        if (prog[k].op == OP_JMP) {
                                            prog[k].x += 1;
                                        } else if (prog[k].op == OP_SPLIT) {
                                            prog[k].x += 1;
                                            prog[k].y += 1;
                                        }
                                    }
                                    ++prog_len;
                                    size_t loop_jmp = prog_len;
                                    prog[prog_len++] = inst_t{ OP_JMP, atom_start, 0 };
                                    if (lazy) {
                                        prog[atom_start] = inst_t{ OP_SPLIT, loop_jmp + 1, atom_start + 1 };
                                    } else {
                                        prog[atom_start] = inst_t{ OP_SPLIT, atom_start + 1, loop_jmp + 1 };
                                    }
                                } else if (min_rep == 1 && !has_max) {
                                    if (prog_len + 1 > prog_cap) {
                                        size_t new_cap = prog_cap * 2;
                                        inst_t* np = new inst_t[new_cap];
                                        for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                        delete[] prog;
                                        prog = np;
                                        prog_cap = new_cap;
                                    }
                                    size_t exit_pc = prog_len + 1;
                                    if (lazy) {
                                        prog[prog_len++] = inst_t{ OP_SPLIT, exit_pc, atom_start };
                                    } else {
                                        prog[prog_len++] = inst_t{ OP_SPLIT, atom_start, exit_pc };
                                    }
                                } else if (min_rep == 0 && has_max && max_rep == 1) {
                                    if (prog_len + 1 > prog_cap) {
                                        size_t new_cap = prog_cap * 2;
                                        inst_t* np = new inst_t[new_cap];
                                        for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                        delete[] prog;
                                        prog = np;
                                        prog_cap = new_cap;
                                    }
                                    for (size_t k = prog_len; k > atom_start; --k) {
                                        prog[k] = prog[k - 1];
                                        if (prog[k].op == OP_JMP) {
                                            prog[k].x += 1;
                                        } else if (prog[k].op == OP_SPLIT) {
                                            prog[k].x += 1;
                                            prog[k].y += 1;
                                        }
                                    }
                                    ++prog_len;
                                    if (lazy) {
                                        prog[atom_start] = inst_t{ OP_SPLIT, prog_len, atom_start + 1 };
                                    } else {
                                        prog[atom_start] = inst_t{ OP_SPLIT, atom_start + 1, prog_len };
                                    }
                                } else {
                                    size_t opt_count = has_max ? (max_rep - min_rep) : 0;
                                    size_t needed = atom_start + min_rep * atom_len + (has_max ? opt_count * (atom_len + 1) : 1);
                                    if (needed > max_prog_limit) {
                                        throw error(string("RangeError"), string("Regular expression too large"));
                                    }
                                    if (needed > prog_cap) {
                                        size_t new_cap = prog_cap * 2;
                                        while (new_cap < needed) new_cap *= 2;
                                        inst_t* np = new inst_t[new_cap];
                                        for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                        delete[] prog;
                                        prog = np;
                                        prog_cap = new_cap;
                                    }

                                    orig_atom = new inst_t[atom_len];
                                    for (size_t k = 0; k < atom_len; ++k) {
                                        orig_atom[k] = prog[atom_start + k];
                                        if (orig_atom[k].op == OP_JMP) {
                                            orig_atom[k].x -= atom_start;
                                        } else if (orig_atom[k].op == OP_SPLIT) {
                                            orig_atom[k].x -= atom_start;
                                            orig_atom[k].y -= atom_start;
                                        }
                                    }

                                    prog_len = atom_start;
                                    for (size_t r = 0; r < min_rep; ++r) {
                                        size_t dst = prog_len;
                                        for (size_t k = 0; k < atom_len; ++k) {
                                            inst_t ins = orig_atom[k];
                                            if (ins.op == OP_JMP) {
                                                ins.x += dst;
                                            } else if (ins.op == OP_SPLIT) {
                                                ins.x += dst;
                                                ins.y += dst;
                                            }
                                            prog[prog_len++] = ins;
                                        }
                                    }

                                    if (!has_max) {
                                        size_t last_start = prog_len - atom_len;
                                        size_t exit_pc = prog_len + 1;
                                        if (lazy) {
                                            prog[prog_len++] = inst_t{ OP_SPLIT, exit_pc, last_start };
                                        } else {
                                            prog[prog_len++] = inst_t{ OP_SPLIT, last_start, exit_pc };
                                        }
                                    } else if (opt_count > 0) {
                                        size_t final_exit = prog_len + opt_count * (atom_len + 1);
                                        for (size_t r = 0; r < opt_count; ++r) {
                                            size_t body_pc = prog_len + 1;
                                            if (lazy) {
                                                prog[prog_len++] = inst_t{ OP_SPLIT, final_exit, body_pc };
                                            } else {
                                                prog[prog_len++] = inst_t{ OP_SPLIT, body_pc, final_exit };
                                            }
                                            for (size_t k = 0; k < atom_len; ++k) {
                                                inst_t ins = orig_atom[k];
                                                if (ins.op == OP_JMP) {
                                                    ins.x += body_pc;
                                                } else if (ins.op == OP_SPLIT) {
                                                    ins.x += body_pc;
                                                    ins.y += body_pc;
                                                }
                                                prog[prog_len++] = ins;
                                            }
                                        }
                                    }

                                    delete[] orig_atom;
                                    orig_atom = nullptr;
                                }

                                top.has_atom = false;
                            }
                        } else if (c == '[') {
                            ++i;
                            bool negate = false;
                            if (i < pat_len && pat[i] == '^') {
                                negate = true;
                                ++i;
                            }

                            cclass_t cls;
                            cls.bits[0] = 0ULL;
                            cls.bits[1] = 0ULL;
                            cls.bits[2] = 0ULL;
                            cls.bits[3] = 0ULL;

                            bool has_prev = false;
                            unsigned char prev_ch = 0;
                            bool closed = false;

                            while (i < pat_len) {
                                if (pat[i] == ']') {
                                    closed = true;
                                    ++i;
                                    break;
                                }

                                bool is_range = false;
                                if (pat[i] == '-' && has_prev && (i + 1 < pat_len && pat[i + 1] != ']')) {
                                    is_range = true;
                                    ++i;
                                }

                                bool is_shorthand = false;
                                unsigned char cur_ch = 0;
                                cclass_t sh_cls;
                                sh_cls.bits[0] = 0ULL;
                                sh_cls.bits[1] = 0ULL;
                                sh_cls.bits[2] = 0ULL;
                                sh_cls.bits[3] = 0ULL;

                                if (pat[i] == '\\') {
                                    ++i;
                                    if (i >= pat_len) {
                                        throw error(string("SyntaxError"), string("Unterminated character class"));
                                    }
                                    char ec = pat[i++];
                                    if (ec == 'd' || ec == 'D' || ec == 'w' || ec == 'W' || ec == 's' || ec == 'S') {
                                        is_shorthand = true;
                                        if (ec == 'd' || ec == 'D') {
                                            for (size_t b = '0'; b <= '9'; ++b) sh_cls.bits[b >> 6] |= (1ULL << (b & 63));
                                            if (ec == 'D') {
                                                for (size_t w = 0; w < 4; ++w) sh_cls.bits[w] = ~sh_cls.bits[w];
                                            }
                                        } else if (ec == 'w' || ec == 'W') {
                                            for (size_t b = '0'; b <= '9'; ++b) sh_cls.bits[b >> 6] |= (1ULL << (b & 63));
                                            for (size_t b = 'A'; b <= 'Z'; ++b) sh_cls.bits[b >> 6] |= (1ULL << (b & 63));
                                            for (size_t b = 'a'; b <= 'z'; ++b) sh_cls.bits[b >> 6] |= (1ULL << (b & 63));
                                            sh_cls.bits[static_cast<unsigned char>('_') >> 6] |= (1ULL << (static_cast<unsigned char>('_') & 63));
                                            if (ec == 'W') {
                                                for (size_t w = 0; w < 4; ++w) sh_cls.bits[w] = ~sh_cls.bits[w];
                                            }
                                        } else {
                                            const unsigned char ws[6] = { ' ', '\t', '\n', '\r', '\v', '\f' };
                                            for (size_t k = 0; k < 6; ++k) sh_cls.bits[ws[k] >> 6] |= (1ULL << (ws[k] & 63));
                                            if (ec == 'S') {
                                                for (size_t w = 0; w < 4; ++w) sh_cls.bits[w] = ~sh_cls.bits[w];
                                            }
                                        }
                                    } else if (ec == 'b') { cur_ch = '\b'; }
                                    else if (ec == 'n') { cur_ch = '\n'; }
                                    else if (ec == 'r') { cur_ch = '\r'; }
                                    else if (ec == 't') { cur_ch = '\t'; }
                                    else if (ec == 'f') { cur_ch = '\f'; }
                                    else if (ec == 'v') { cur_ch = '\v'; }
                                    else if (ec == '0') { cur_ch = '\0'; }
                                    else if (ec == 'c' && i < pat_len && ((pat[i] >= 'A' && pat[i] <= 'Z') || (pat[i] >= 'a' && pat[i] <= 'z'))) {
                                        cur_ch = static_cast<unsigned char>(pat[i++] & 0x1F);
                                    } else if (ec == 'x' && i + 2 <= pat_len) {
                                        unsigned int val = 0;
                                        bool ok = true;
                                        for (size_t k = 0; k < 2; ++k) {
                                            char hc = pat[i + k];
                                            if (hc >= '0' && hc <= '9') val = (val << 4) | static_cast<unsigned int>(hc - '0');
                                            else if (hc >= 'a' && hc <= 'f') val = (val << 4) | static_cast<unsigned int>(hc - 'a' + 10);
                                            else if (hc >= 'A' && hc <= 'F') val = (val << 4) | static_cast<unsigned int>(hc - 'A' + 10);
                                            else { ok = false; break; }
                                        }
                                        if (ok) {
                                            cur_ch = static_cast<unsigned char>(val);
                                            i += 2;
                                        } else {
                                            cur_ch = 'x';
                                        }
                                    } else if (ec == 'u' && i + 4 <= pat_len) {
                                        unsigned int val = 0;
                                        bool ok = true;
                                        for (size_t k = 0; k < 4; ++k) {
                                            char hc = pat[i + k];
                                            if (hc >= '0' && hc <= '9') val = (val << 4) | static_cast<unsigned int>(hc - '0');
                                            else if (hc >= 'a' && hc <= 'f') val = (val << 4) | static_cast<unsigned int>(hc - 'a' + 10);
                                            else if (hc >= 'A' && hc <= 'F') val = (val << 4) | static_cast<unsigned int>(hc - 'A' + 10);
                                            else { ok = false; break; }
                                        }
                                        if (ok) {
                                            cur_ch = static_cast<unsigned char>(val & 0xFFu);
                                            i += 4;
                                        } else {
                                            cur_ch = 'u';
                                        }
                                    } else {
                                        cur_ch = static_cast<unsigned char>(ec);
                                    }
                                } else {
                                    cur_ch = static_cast<unsigned char>(pat[i++]);
                                }

                                if (is_range) {
                                    if (is_shorthand) {
                                        if (this->m_unicode || this->m_unicode_sets) {
                                            throw error(string("SyntaxError"), string("Invalid range in character class"));
                                        }
                                        unsigned char dash = static_cast<unsigned char>('-');
                                        cls.bits[dash >> 6] |= (1ULL << (dash & 63));
                                        for (size_t w = 0; w < 4; ++w) cls.bits[w] |= sh_cls.bits[w];
                                        has_prev = false;
                                    } else {
                                        if (prev_ch > cur_ch) {
                                            throw error(string("SyntaxError"), string("Range out of order in character class"));
                                        }
                                        for (size_t b = prev_ch; b <= cur_ch; ++b) {
                                            cls.bits[b >> 6] |= (1ULL << (b & 63));
                                        }
                                        has_prev = false;
                                    }
                                } else if (is_shorthand) {
                                    for (size_t w = 0; w < 4; ++w) cls.bits[w] |= sh_cls.bits[w];
                                    has_prev = false;
                                } else {
                                    cls.bits[cur_ch >> 6] |= (1ULL << (cur_ch & 63));
                                    prev_ch = cur_ch;
                                    has_prev = true;
                                }
                            }

                            if (!closed) {
                                throw error(string("SyntaxError"), string("Unterminated character class"));
                            }

                            if (this->m_ignore_case) {
                                for (size_t b = 'a'; b <= 'z'; ++b) {
                                    size_t up = b - ('a' - 'A');
                                    bool lo_set = (cls.bits[b >> 6] & (1ULL << (b & 63))) != 0ULL;
                                    bool up_set = (cls.bits[up >> 6] & (1ULL << (up & 63))) != 0ULL;
                                    if (lo_set || up_set) {
                                        cls.bits[b >> 6] |= (1ULL << (b & 63));
                                        cls.bits[up >> 6] |= (1ULL << (up & 63));
                                    }
                                }
                            }

                            if (negate) {
                                for (size_t w = 0; w < 4; ++w) {
                                    cls.bits[w] = ~cls.bits[w];
                                }
                            }

                            if (class_len >= class_cap) {
                                size_t new_cap = class_cap * 2;
                                cclass_t* nc = new cclass_t[new_cap];
                                for (size_t k = 0; k < class_len; ++k) nc[k] = classes[k];
                                delete[] classes;
                                classes = nc;
                                class_cap = new_cap;
                            }
                            size_t cls_idx = class_len;
                            classes[class_len++] = cls;

                            if (prog_len >= prog_cap) {
                                size_t new_cap = prog_cap * 2;
                                inst_t* np = new inst_t[new_cap];
                                for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                delete[] prog;
                                prog = np;
                                prog_cap = new_cap;
                            }
                            group_frame_t& top = frames[frame_depth - 1];
                            top.last_atom_start = prog_len;
                            top.has_atom = true;
                            prog[prog_len++] = inst_t{ OP_CLASS, cls_idx, 0 };
                        } else if (c == '\\') {
                            ++i;
                            if (i >= pat_len) {
                                throw error(string("SyntaxError"), string("\\ at end of regular expression"));
                            }
                            char ec = pat[i++];
                            group_frame_t& top = frames[frame_depth - 1];

                            if (ec == 'b' || ec == 'B') {
                                if (prog_len >= prog_cap) {
                                    size_t new_cap = prog_cap * 2;
                                    inst_t* np = new inst_t[new_cap];
                                    for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                    delete[] prog;
                                    prog = np;
                                    prog_cap = new_cap;
                                }
                                top.last_atom_start = prog_len;
                                top.has_atom = !(this->m_unicode || this->m_unicode_sets);
                                prog[prog_len++] = inst_t{ ec == 'b' ? OP_WB : OP_NWB, 0, 0 };
                            } else if (ec == 'd' || ec == 'D' || ec == 'w' || ec == 'W' || ec == 's' || ec == 'S') {
                                cclass_t cls;
                                cls.bits[0] = 0ULL;
                                cls.bits[1] = 0ULL;
                                cls.bits[2] = 0ULL;
                                cls.bits[3] = 0ULL;
                                if (ec == 'd' || ec == 'D') {
                                    for (size_t b = '0'; b <= '9'; ++b) cls.bits[b >> 6] |= (1ULL << (b & 63));
                                    if (ec == 'D') {
                                        for (size_t w = 0; w < 4; ++w) cls.bits[w] = ~cls.bits[w];
                                    }
                                } else if (ec == 'w' || ec == 'W') {
                                    for (size_t b = '0'; b <= '9'; ++b) cls.bits[b >> 6] |= (1ULL << (b & 63));
                                    for (size_t b = 'A'; b <= 'Z'; ++b) cls.bits[b >> 6] |= (1ULL << (b & 63));
                                    for (size_t b = 'a'; b <= 'z'; ++b) cls.bits[b >> 6] |= (1ULL << (b & 63));
                                    cls.bits[static_cast<unsigned char>('_') >> 6] |= (1ULL << (static_cast<unsigned char>('_') & 63));
                                    if (ec == 'W') {
                                        for (size_t w = 0; w < 4; ++w) cls.bits[w] = ~cls.bits[w];
                                    }
                                } else {
                                    const unsigned char ws[6] = { ' ', '\t', '\n', '\r', '\v', '\f' };
                                    for (size_t k = 0; k < 6; ++k) cls.bits[ws[k] >> 6] |= (1ULL << (ws[k] & 63));
                                    if (ec == 'S') {
                                        for (size_t w = 0; w < 4; ++w) cls.bits[w] = ~cls.bits[w];
                                    }
                                }
                                if (class_len >= class_cap) {
                                    size_t new_cap = class_cap * 2;
                                    cclass_t* nc = new cclass_t[new_cap];
                                    for (size_t k = 0; k < class_len; ++k) nc[k] = classes[k];
                                    delete[] classes;
                                    classes = nc;
                                    class_cap = new_cap;
                                }
                                size_t cls_idx = class_len;
                                classes[class_len++] = cls;

                                if (prog_len >= prog_cap) {
                                    size_t new_cap = prog_cap * 2;
                                    inst_t* np = new inst_t[new_cap];
                                    for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                    delete[] prog;
                                    prog = np;
                                    prog_cap = new_cap;
                                }
                                top.last_atom_start = prog_len;
                                top.has_atom = true;
                                prog[prog_len++] = inst_t{ OP_CLASS, cls_idx, 0 };
                            } else {
                                unsigned char bytes[4];
                                size_t byte_len = 1;
                                if (ec == 'n') bytes[0] = '\n';
                                else if (ec == 'r') bytes[0] = '\r';
                                else if (ec == 't') bytes[0] = '\t';
                                else if (ec == 'f') bytes[0] = '\f';
                                else if (ec == 'v') bytes[0] = '\v';
                                else if (ec == '0') bytes[0] = '\0';
                                else if (ec == 'c' && i < pat_len && ((pat[i] >= 'A' && pat[i] <= 'Z') || (pat[i] >= 'a' && pat[i] <= 'z'))) {
                                    bytes[0] = static_cast<unsigned char>(pat[i++] & 0x1F);
                                } else if (ec == 'x' && i + 2 <= pat_len) {
                                    unsigned int val = 0;
                                    bool ok = true;
                                    for (size_t k = 0; k < 2; ++k) {
                                        char hc = pat[i + k];
                                        if (hc >= '0' && hc <= '9') val = (val << 4) | static_cast<unsigned int>(hc - '0');
                                        else if (hc >= 'a' && hc <= 'f') val = (val << 4) | static_cast<unsigned int>(hc - 'a' + 10);
                                        else if (hc >= 'A' && hc <= 'F') val = (val << 4) | static_cast<unsigned int>(hc - 'A' + 10);
                                        else { ok = false; break; }
                                    }
                                    if (ok) {
                                        bytes[0] = static_cast<unsigned char>(val);
                                        i += 2;
                                    } else {
                                        bytes[0] = 'x';
                                    }
                                } else if (ec == 'u' && i + 4 <= pat_len) {
                                    uint32_t cp = 0;
                                    bool ok = true;
                                    for (size_t k = 0; k < 4; ++k) {
                                        char hc = pat[i + k];
                                        if (hc >= '0' && hc <= '9') cp = (cp << 4) | static_cast<uint32_t>(hc - '0');
                                        else if (hc >= 'a' && hc <= 'f') cp = (cp << 4) | static_cast<uint32_t>(hc - 'a' + 10);
                                        else if (hc >= 'A' && hc <= 'F') cp = (cp << 4) | static_cast<uint32_t>(hc - 'A' + 10);
                                        else { ok = false; break; }
                                    }
                                    if (ok) {
                                        i += 4;
                                        if (cp <= 0x7Fu) {
                                            bytes[0] = static_cast<unsigned char>(cp);
                                            byte_len = 1;
                                        } else if (cp <= 0x7FFu) {
                                            bytes[0] = static_cast<unsigned char>(0xC0u | (cp >> 6));
                                            bytes[1] = static_cast<unsigned char>(0x80u | (cp & 0x3Fu));
                                            byte_len = 2;
                                        } else {
                                            bytes[0] = static_cast<unsigned char>(0xE0u | (cp >> 12));
                                            bytes[1] = static_cast<unsigned char>(0x80u | ((cp >> 6) & 0x3Fu));
                                            bytes[2] = static_cast<unsigned char>(0x80u | (cp & 0x3Fu));
                                            byte_len = 3;
                                        }
                                    } else {
                                        bytes[0] = 'u';
                                    }
                                } else {
                                    bytes[0] = static_cast<unsigned char>(ec);
                                }

                                if (prog_len + byte_len > prog_cap) {
                                    size_t new_cap = prog_cap * 2;
                                    while (new_cap < prog_len + byte_len) new_cap *= 2;
                                    inst_t* np = new inst_t[new_cap];
                                    for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                    delete[] prog;
                                    prog = np;
                                    prog_cap = new_cap;
                                }
                                top.last_atom_start = prog_len;
                                top.has_atom = true;
                                for (size_t b = 0; b < byte_len; ++b) {
                                    unsigned char ch = bytes[b];
                                    if (this->m_ignore_case && ch >= 'A' && ch <= 'Z') {
                                        ch = static_cast<unsigned char>(ch + ('a' - 'A'));
                                    }
                                    prog[prog_len++] = inst_t{ OP_CHAR, static_cast<size_t>(ch), 0 };
                                }
                            }
                        } else if (c == '.' || c == '^' || c == '$') {
                            if (prog_len >= prog_cap) {
                                size_t new_cap = prog_cap * 2;
                                inst_t* np = new inst_t[new_cap];
                                for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                delete[] prog;
                                prog = np;
                                prog_cap = new_cap;
                            }
                            group_frame_t& top = frames[frame_depth - 1];
                            top.last_atom_start = prog_len;
                            if (c == '.') {
                                top.has_atom = true;
                                prog[prog_len++] = inst_t{ OP_ANY, 0, 0 };
                            } else if (c == '^') {
                                top.has_atom = !(this->m_unicode || this->m_unicode_sets);
                                prog[prog_len++] = inst_t{ OP_BOL, 0, 0 };
                            } else {
                                top.has_atom = !(this->m_unicode || this->m_unicode_sets);
                                prog[prog_len++] = inst_t{ OP_EOL, 0, 0 };
                            }
                            ++i;
                        } else {
                            if (prog_len >= prog_cap) {
                                size_t new_cap = prog_cap * 2;
                                inst_t* np = new inst_t[new_cap];
                                for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                                delete[] prog;
                                prog = np;
                                prog_cap = new_cap;
                            }
                            unsigned char ch = static_cast<unsigned char>(c);
                            if (this->m_ignore_case && ch >= 'A' && ch <= 'Z') {
                                ch = static_cast<unsigned char>(ch + ('a' - 'A'));
                            }
                            group_frame_t& top = frames[frame_depth - 1];
                            top.last_atom_start = prog_len;
                            top.has_atom = true;
                            prog[prog_len++] = inst_t{ OP_CHAR, static_cast<size_t>(ch), 0 };
                            ++i;
                        }
                    }

                    if (frame_depth != 1) {
                        throw error(string("SyntaxError"), string("Unterminated group in regular expression"));
                    }

                    group_frame_t& root = frames[0];
                    for (size_t k = 0; k < root.end_jmp_len; ++k) {
                        prog[root.end_jmps[k]].x = prog_len;
                    }
                    delete[] root.end_jmps;
                    root.end_jmps = nullptr;

                    if (prog_len >= prog_cap) {
                        size_t new_cap = prog_cap * 2;
                        inst_t* np = new inst_t[new_cap];
                        for (size_t k = 0; k < prog_len; ++k) np[k] = prog[k];
                        delete[] prog;
                        prog = np;
                        prog_cap = new_cap;
                    }
                    prog[prog_len++] = inst_t{ OP_MATCH, 0, 0 };

                    delete[] frames;
                    frames = nullptr;

                    this->m_prog = prog;
                    this->m_prog_len = prog_len;
                    this->m_classes = classes;
                    this->m_class_len = class_len;
                } catch (...) {
                    delete[] orig_atom;
                    if (frames != nullptr) {
                        for (size_t k = 0; k < frame_depth; ++k) {
                            delete[] frames[k].end_jmps;
                        }
                        delete[] frames;
                    }
                    delete[] prog;
                    delete[] classes;
                    throw;
                }
            }

            regexp(const regexp& other) {
                this->m_source = other.m_source;
                this->m_flags = other.m_flags;
                this->m_global = other.m_global;
                this->m_ignore_case = other.m_ignore_case;
                this->m_multiline = other.m_multiline;
                this->m_dot_all = other.m_dot_all;
                this->m_unicode = other.m_unicode;
                this->m_unicode_sets = other.m_unicode_sets;
                this->m_sticky = other.m_sticky;
                this->m_has_indices = other.m_has_indices;
                this->m_prog = nullptr;
                this->m_prog_len = 0;
                this->m_classes = nullptr;
                this->m_class_len = 0;

                try {
                    if (other.m_prog_len > 0 && other.m_prog != nullptr) {
                        this->m_prog = new inst_t[other.m_prog_len];
                        for (size_t i = 0; i < other.m_prog_len; ++i) {
                            this->m_prog[i] = other.m_prog[i];
                        }
                        this->m_prog_len = other.m_prog_len;
                    }
                    if (other.m_class_len > 0 && other.m_classes != nullptr) {
                        this->m_classes = new cclass_t[other.m_class_len];
                        for (size_t i = 0; i < other.m_class_len; ++i) {
                            this->m_classes[i] = other.m_classes[i];
                        }
                        this->m_class_len = other.m_class_len;
                    }
                } catch (...) {
                    delete[] this->m_prog;
                    delete[] this->m_classes;
                    this->m_prog = nullptr;
                    this->m_prog_len = 0;
                    this->m_classes = nullptr;
                    this->m_class_len = 0;
                    throw;
                }
            }

            regexp(regexp&& other) {
                this->m_source = static_cast<string&&>(other.m_source);
                this->m_flags = static_cast<string&&>(other.m_flags);
                this->m_global = other.m_global;
                this->m_ignore_case = other.m_ignore_case;
                this->m_multiline = other.m_multiline;
                this->m_dot_all = other.m_dot_all;
                this->m_unicode = other.m_unicode;
                this->m_unicode_sets = other.m_unicode_sets;
                this->m_sticky = other.m_sticky;
                this->m_has_indices = other.m_has_indices;
                this->m_prog = other.m_prog;
                this->m_prog_len = other.m_prog_len;
                this->m_classes = other.m_classes;
                this->m_class_len = other.m_class_len;

                other.m_global = false;
                other.m_ignore_case = false;
                other.m_multiline = false;
                other.m_dot_all = false;
                other.m_unicode = false;
                other.m_unicode_sets = false;
                other.m_sticky = false;
                other.m_has_indices = false;
                other.m_prog = nullptr;
                other.m_prog_len = 0;
                other.m_classes = nullptr;
                other.m_class_len = 0;
            }

            ~regexp() {
                delete[] this->m_prog;
                delete[] this->m_classes;
                this->m_prog = nullptr;
                this->m_prog_len = 0;
                this->m_classes = nullptr;
                this->m_class_len = 0;
            }

            size_t index_of(const string& pattern) {
                if (this->m_prog == nullptr || this->m_prog_len == 0) {
                    return 0;
                }
                string& s = const_cast<string&>(pattern);
                size_t len = s.size();
                size_t stride = len + 1;
                size_t total_states = this->m_prog_len * stride;
                size_t num_words = (total_states + 63) / 64;

                struct vm_state_t {
                    size_t pc;
                    size_t sp;
                };

                uint64_t* visited = nullptr;
                size_t* dirty_words = nullptr;
                size_t dirty_len = 0;
                size_t dirty_cap = 64;
                vm_state_t* stack = nullptr;
                size_t stack_cap = 64;
                size_t found = static_cast<size_t>(-1);

                try {
                    visited = new uint64_t[num_words]();
                    dirty_words = new size_t[dirty_cap];
                    stack = new vm_state_t[stack_cap];

                    size_t max_start = this->m_sticky ? 0 : len;
                    for (size_t start = 0; start <= max_start; ++start) {
                        size_t stack_len = 0;
                        stack[stack_len++] = vm_state_t{ 0, start };
                        bool matched = false;

                        while (stack_len > 0) {
                            vm_state_t st = stack[--stack_len];
                            size_t state_id = st.pc * stride + st.sp;
                            size_t w = state_id >> 6;
                            uint64_t mask = 1ULL << (state_id & 63);
                            if ((visited[w] & mask) != 0ULL) {
                                continue;
                            }
                            if (visited[w] == 0ULL) {
                                if (dirty_len >= dirty_cap) {
                                    size_t new_cap = dirty_cap * 2;
                                    size_t* nw = new size_t[new_cap];
                                    for (size_t k = 0; k < dirty_len; ++k) nw[k] = dirty_words[k];
                                    delete[] dirty_words;
                                    dirty_words = nw;
                                    dirty_cap = new_cap;
                                }
                                dirty_words[dirty_len++] = w;
                            }
                            visited[w] |= mask;

                            const inst_t& ins = this->m_prog[st.pc];
                            if (ins.op == OP_MATCH) {
                                matched = true;
                                break;
                            } else if (ins.op == OP_JMP) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_SPLIT) {
                                if (stack_len + 2 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    while (new_cap < stack_len + 2) new_cap *= 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.y, st.sp };
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_CHAR) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_ignore_case && sc >= 'A' && sc <= 'Z') {
                                        sc = static_cast<unsigned char>(sc + ('a' - 'A'));
                                    }
                                    if (sc == static_cast<unsigned char>(ins.x)) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_ANY) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_dot_all || (sc != '\n' && sc != '\r')) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_CLASS) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if ((this->m_classes[ins.x].bits[sc >> 6] & (1ULL << (sc & 63))) != 0ULL) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_BOL) {
                                if (st.sp == 0 || (this->m_multiline && (s[st.sp - 1] == '\n' || s[st.sp - 1] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_EOL) {
                                if (st.sp == len || (this->m_multiline && (s[st.sp] == '\n' || s[st.sp] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_WB || ins.op == OP_NWB) {
                                bool lw = false;
                                if (st.sp > 0) {
                                    char lc = s[st.sp - 1];
                                    lw = (lc >= '0' && lc <= '9') || (lc >= 'A' && lc <= 'Z') || (lc >= 'a' && lc <= 'z') || lc == '_';
                                }
                                bool rw = false;
                                if (st.sp < len) {
                                    char rc = s[st.sp];
                                    rw = (rc >= '0' && rc <= '9') || (rc >= 'A' && rc <= 'Z') || (rc >= 'a' && rc <= 'z') || rc == '_';
                                }
                                bool ok = (ins.op == OP_WB) ? (lw != rw) : (lw == rw);
                                if (ok) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            }
                        }

                        for (size_t d = 0; d < dirty_len; ++d) {
                            visited[dirty_words[d]] = 0ULL;
                        }
                        dirty_len = 0;

                        if (matched) {
                            found = start;
                            break;
                        }
                    }

                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                } catch (...) {
                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    throw;
                }

                return found;
            }

            size_t last_index_of(const string& pattern) {
                string& s = const_cast<string&>(pattern);
                size_t len = s.size();
                if (this->m_prog == nullptr || this->m_prog_len == 0) {
                    return this->m_sticky ? 0 : len;
                }
                size_t stride = len + 1;
                size_t total_states = this->m_prog_len * stride;
                size_t num_words = (total_states + 63) / 64;

                struct vm_state_t {
                    size_t pc;
                    size_t sp;
                };

                uint64_t* visited = nullptr;
                size_t* dirty_words = nullptr;
                size_t dirty_len = 0;
                size_t dirty_cap = 64;
                vm_state_t* stack = nullptr;
                size_t stack_cap = 64;
                size_t found = static_cast<size_t>(-1);

                try {
                    visited = new uint64_t[num_words]();
                    dirty_words = new size_t[dirty_cap];
                    stack = new vm_state_t[stack_cap];

                    size_t start_begin = this->m_sticky ? 0 : len;
                    for (size_t rev = start_begin + 1; rev > 0; --rev) {
                        size_t start = rev - 1;
                        size_t stack_len = 0;
                        stack[stack_len++] = vm_state_t{ 0, start };
                        bool matched = false;

                        while (stack_len > 0) {
                            vm_state_t st = stack[--stack_len];
                            size_t state_id = st.pc * stride + st.sp;
                            size_t w = state_id >> 6;
                            uint64_t mask = 1ULL << (state_id & 63);
                            if ((visited[w] & mask) != 0ULL) {
                                continue;
                            }
                            if (visited[w] == 0ULL) {
                                if (dirty_len >= dirty_cap) {
                                    size_t new_cap = dirty_cap * 2;
                                    size_t* nw = new size_t[new_cap];
                                    for (size_t k = 0; k < dirty_len; ++k) nw[k] = dirty_words[k];
                                    delete[] dirty_words;
                                    dirty_words = nw;
                                    dirty_cap = new_cap;
                                }
                                dirty_words[dirty_len++] = w;
                            }
                            visited[w] |= mask;

                            const inst_t& ins = this->m_prog[st.pc];
                            if (ins.op == OP_MATCH) {
                                matched = true;
                                break;
                            } else if (ins.op == OP_JMP) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_SPLIT) {
                                if (stack_len + 2 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    while (new_cap < stack_len + 2) new_cap *= 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.y, st.sp };
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_CHAR) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_ignore_case && sc >= 'A' && sc <= 'Z') {
                                        sc = static_cast<unsigned char>(sc + ('a' - 'A'));
                                    }
                                    if (sc == static_cast<unsigned char>(ins.x)) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_ANY) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_dot_all || (sc != '\n' && sc != '\r')) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_CLASS) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if ((this->m_classes[ins.x].bits[sc >> 6] & (1ULL << (sc & 63))) != 0ULL) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_BOL) {
                                if (st.sp == 0 || (this->m_multiline && (s[st.sp - 1] == '\n' || s[st.sp - 1] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_EOL) {
                                if (st.sp == len || (this->m_multiline && (s[st.sp] == '\n' || s[st.sp] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_WB || ins.op == OP_NWB) {
                                bool lw = false;
                                if (st.sp > 0) {
                                    char lc = s[st.sp - 1];
                                    lw = (lc >= '0' && lc <= '9') || (lc >= 'A' && lc <= 'Z') || (lc >= 'a' && lc <= 'z') || lc == '_';
                                }
                                bool rw = false;
                                if (st.sp < len) {
                                    char rc = s[st.sp];
                                    rw = (rc >= '0' && rc <= '9') || (rc >= 'A' && rc <= 'Z') || (rc >= 'a' && rc <= 'z') || rc == '_';
                                }
                                bool ok = (ins.op == OP_WB) ? (lw != rw) : (lw == rw);
                                if (ok) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            }
                        }

                        for (size_t d = 0; d < dirty_len; ++d) {
                            visited[dirty_words[d]] = 0ULL;
                        }
                        dirty_len = 0;

                        if (matched) {
                            found = start;
                            break;
                        }
                    }

                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                } catch (...) {
                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    throw;
                }

                return found;
            }

            bool match(const string& pattern) {
                string& s = const_cast<string&>(pattern);
                size_t len = s.size();
                if (this->m_prog == nullptr || this->m_prog_len == 0) {
                    return len == 0;
                }
                size_t stride = len + 1;
                size_t total_states = this->m_prog_len * stride;
                size_t num_words = (total_states + 63) / 64;

                struct vm_state_t {
                    size_t pc;
                    size_t sp;
                };

                uint64_t* visited = nullptr;
                vm_state_t* stack = nullptr;
                size_t stack_cap = 64;
                bool matched = false;

                try {
                    visited = new uint64_t[num_words]();
                    stack = new vm_state_t[stack_cap];

                    size_t stack_len = 0;
                    stack[stack_len++] = vm_state_t{ 0, 0 };

                    while (stack_len > 0) {
                        vm_state_t st = stack[--stack_len];
                        size_t state_id = st.pc * stride + st.sp;
                        size_t w = state_id >> 6;
                        uint64_t mask = 1ULL << (state_id & 63);
                        if ((visited[w] & mask) != 0ULL) {
                            continue;
                        }
                        visited[w] |= mask;

                        const inst_t& ins = this->m_prog[st.pc];
                        if (ins.op == OP_MATCH) {
                            if (st.sp == len) {
                                matched = true;
                                break;
                            }
                        } else if (ins.op == OP_JMP) {
                            if (stack_len + 1 > stack_cap) {
                                size_t new_cap = stack_cap * 2;
                                vm_state_t* ns = new vm_state_t[new_cap];
                                for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                delete[] stack;
                                stack = ns;
                                stack_cap = new_cap;
                            }
                            stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                        } else if (ins.op == OP_SPLIT) {
                            if (stack_len + 2 > stack_cap) {
                                size_t new_cap = stack_cap * 2;
                                while (new_cap < stack_len + 2) new_cap *= 2;
                                vm_state_t* ns = new vm_state_t[new_cap];
                                for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                delete[] stack;
                                stack = ns;
                                stack_cap = new_cap;
                            }
                            stack[stack_len++] = vm_state_t{ ins.y, st.sp };
                            stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                        } else if (ins.op == OP_CHAR) {
                            if (st.sp < len) {
                                unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                if (this->m_ignore_case && sc >= 'A' && sc <= 'Z') {
                                    sc = static_cast<unsigned char>(sc + ('a' - 'A'));
                                }
                                if (sc == static_cast<unsigned char>(ins.x)) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                }
                            }
                        } else if (ins.op == OP_ANY) {
                            if (st.sp < len) {
                                unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                if (this->m_dot_all || (sc != '\n' && sc != '\r')) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                }
                            }
                        } else if (ins.op == OP_CLASS) {
                            if (st.sp < len) {
                                unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                if ((this->m_classes[ins.x].bits[sc >> 6] & (1ULL << (sc & 63))) != 0ULL) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                }
                            }
                        } else if (ins.op == OP_BOL) {
                            if (st.sp == 0 || (this->m_multiline && (s[st.sp - 1] == '\n' || s[st.sp - 1] == '\r'))) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                            }
                        } else if (ins.op == OP_EOL) {
                            if (st.sp == len || (this->m_multiline && (s[st.sp] == '\n' || s[st.sp] == '\r'))) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                            }
                        } else if (ins.op == OP_WB || ins.op == OP_NWB) {
                            bool lw = false;
                            if (st.sp > 0) {
                                char lc = s[st.sp - 1];
                                lw = (lc >= '0' && lc <= '9') || (lc >= 'A' && lc <= 'Z') || (lc >= 'a' && lc <= 'z') || lc == '_';
                            }
                            bool rw = false;
                            if (st.sp < len) {
                                char rc = s[st.sp];
                                rw = (rc >= '0' && rc <= '9') || (rc >= 'A' && rc <= 'Z') || (rc >= 'a' && rc <= 'z') || rc == '_';
                            }
                            bool ok = (ins.op == OP_WB) ? (lw != rw) : (lw == rw);
                            if (ok) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                            }
                        }
                    }

                    delete[] visited;
                    delete[] stack;
                } catch (...) {
                    delete[] visited;
                    delete[] stack;
                    throw;
                }

                return matched;
            }

            string replace(const string& pattern) {
                if (this->m_prog == nullptr || this->m_prog_len == 0) {
                    return string(pattern);
                }
                string& s = const_cast<string&>(pattern);
                size_t len = s.size();
                size_t stride = len + 1;
                size_t total_states = this->m_prog_len * stride;
                size_t num_words = (total_states + 63) / 64;

                struct vm_state_t {
                    size_t pc;
                    size_t sp;
                };

                uint64_t* visited = nullptr;
                size_t* dirty_words = nullptr;
                size_t dirty_len = 0;
                size_t dirty_cap = 64;
                vm_state_t* stack = nullptr;
                size_t stack_cap = 64;
                char* out_buf = nullptr;
                size_t out_len = 0;

                try {
                    visited = new uint64_t[num_words]();
                    dirty_words = new size_t[dirty_cap];
                    stack = new vm_state_t[stack_cap];
                    out_buf = new char[len + 1];

                    size_t pos = 0;
                    bool replaced_once = false;

                    while (pos <= len) {
                        size_t stack_len = 0;
                        stack[stack_len++] = vm_state_t{ 0, pos };
                        bool matched = false;
                        size_t match_end = pos;

                        while (stack_len > 0) {
                            vm_state_t st = stack[--stack_len];
                            size_t state_id = st.pc * stride + st.sp;
                            size_t w = state_id >> 6;
                            uint64_t mask = 1ULL << (state_id & 63);
                            if ((visited[w] & mask) != 0ULL) {
                                continue;
                            }
                            if (visited[w] == 0ULL) {
                                if (dirty_len >= dirty_cap) {
                                    size_t new_cap = dirty_cap * 2;
                                    size_t* nw = new size_t[new_cap];
                                    for (size_t k = 0; k < dirty_len; ++k) nw[k] = dirty_words[k];
                                    delete[] dirty_words;
                                    dirty_words = nw;
                                    dirty_cap = new_cap;
                                }
                                dirty_words[dirty_len++] = w;
                            }
                            visited[w] |= mask;

                            const inst_t& ins = this->m_prog[st.pc];
                            if (ins.op == OP_MATCH) {
                                matched = true;
                                match_end = st.sp;
                                break;
                            } else if (ins.op == OP_JMP) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_SPLIT) {
                                if (stack_len + 2 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    while (new_cap < stack_len + 2) new_cap *= 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.y, st.sp };
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_CHAR) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_ignore_case && sc >= 'A' && sc <= 'Z') {
                                        sc = static_cast<unsigned char>(sc + ('a' - 'A'));
                                    }
                                    if (sc == static_cast<unsigned char>(ins.x)) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_ANY) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_dot_all || (sc != '\n' && sc != '\r')) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_CLASS) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if ((this->m_classes[ins.x].bits[sc >> 6] & (1ULL << (sc & 63))) != 0ULL) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_BOL) {
                                if (st.sp == 0 || (this->m_multiline && (s[st.sp - 1] == '\n' || s[st.sp - 1] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_EOL) {
                                if (st.sp == len || (this->m_multiline && (s[st.sp] == '\n' || s[st.sp] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_WB || ins.op == OP_NWB) {
                                bool lw = false;
                                if (st.sp > 0) {
                                    char lc = s[st.sp - 1];
                                    lw = (lc >= '0' && lc <= '9') || (lc >= 'A' && lc <= 'Z') || (lc >= 'a' && lc <= 'z') || lc == '_';
                                }
                                bool rw = false;
                                if (st.sp < len) {
                                    char rc = s[st.sp];
                                    rw = (rc >= '0' && rc <= '9') || (rc >= 'A' && rc <= 'Z') || (rc >= 'a' && rc <= 'z') || rc == '_';
                                }
                                bool ok = (ins.op == OP_WB) ? (lw != rw) : (lw == rw);
                                if (ok) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            }
                        }

                        for (size_t d = 0; d < dirty_len; ++d) {
                            visited[dirty_words[d]] = 0ULL;
                        }
                        dirty_len = 0;

                        if (matched) {
                            replaced_once = true;
                            if (!this->m_global) {
                                for (size_t k = match_end; k < len; ++k) {
                                    out_buf[out_len++] = s[k];
                                }
                                break;
                            }
                            if (match_end > pos) {
                                pos = match_end;
                            } else if (pos < len) {
                                out_buf[out_len++] = s[pos++];
                            } else {
                                break;
                            }
                        } else {
                            if (this->m_sticky) {
                                for (size_t k = pos; k < len; ++k) {
                                    out_buf[out_len++] = s[k];
                                }
                                break;
                            }
                            if (pos < len) {
                                out_buf[out_len++] = s[pos++];
                            } else {
                                break;
                            }
                        }
                    }

                    string result;
                    if (!replaced_once) {
                        result = string(pattern);
                    } else {
                        result.size(out_len);
                        for (size_t k = 0; k < out_len; ++k) {
                            result[k] = out_buf[k];
                        }
                    }

                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    delete[] out_buf;
                    return result;
                } catch (...) {
                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    delete[] out_buf;
                    throw;
                }
            }

            string replaceAll(const string& pattern) {
                if (this->m_prog == nullptr || this->m_prog_len == 0) {
                    return string(pattern);
                }
                string& s = const_cast<string&>(pattern);
                size_t len = s.size();
                size_t stride = len + 1;
                size_t total_states = this->m_prog_len * stride;
                size_t num_words = (total_states + 63) / 64;

                struct vm_state_t {
                    size_t pc;
                    size_t sp;
                };

                uint64_t* visited = nullptr;
                size_t* dirty_words = nullptr;
                size_t dirty_len = 0;
                size_t dirty_cap = 64;
                vm_state_t* stack = nullptr;
                size_t stack_cap = 64;
                char* out_buf = nullptr;
                size_t out_len = 0;

                try {
                    visited = new uint64_t[num_words]();
                    dirty_words = new size_t[dirty_cap];
                    stack = new vm_state_t[stack_cap];
                    out_buf = new char[len + 1];

                    size_t pos = 0;
                    bool replaced_any = false;

                    while (pos <= len) {
                        size_t stack_len = 0;
                        stack[stack_len++] = vm_state_t{ 0, pos };
                        bool matched = false;
                        size_t match_end = pos;

                        while (stack_len > 0) {
                            vm_state_t st = stack[--stack_len];
                            size_t state_id = st.pc * stride + st.sp;
                            size_t w = state_id >> 6;
                            uint64_t mask = 1ULL << (state_id & 63);
                            if ((visited[w] & mask) != 0ULL) {
                                continue;
                            }
                            if (visited[w] == 0ULL) {
                                if (dirty_len >= dirty_cap) {
                                    size_t new_cap = dirty_cap * 2;
                                    size_t* nw = new size_t[new_cap];
                                    for (size_t k = 0; k < dirty_len; ++k) nw[k] = dirty_words[k];
                                    delete[] dirty_words;
                                    dirty_words = nw;
                                    dirty_cap = new_cap;
                                }
                                dirty_words[dirty_len++] = w;
                            }
                            visited[w] |= mask;

                            const inst_t& ins = this->m_prog[st.pc];
                            if (ins.op == OP_MATCH) {
                                matched = true;
                                match_end = st.sp;
                                break;
                            } else if (ins.op == OP_JMP) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_SPLIT) {
                                if (stack_len + 2 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    while (new_cap < stack_len + 2) new_cap *= 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.y, st.sp };
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_CHAR) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_ignore_case && sc >= 'A' && sc <= 'Z') {
                                        sc = static_cast<unsigned char>(sc + ('a' - 'A'));
                                    }
                                    if (sc == static_cast<unsigned char>(ins.x)) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_ANY) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_dot_all || (sc != '\n' && sc != '\r')) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_CLASS) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if ((this->m_classes[ins.x].bits[sc >> 6] & (1ULL << (sc & 63))) != 0ULL) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_BOL) {
                                if (st.sp == 0 || (this->m_multiline && (s[st.sp - 1] == '\n' || s[st.sp - 1] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_EOL) {
                                if (st.sp == len || (this->m_multiline && (s[st.sp] == '\n' || s[st.sp] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_WB || ins.op == OP_NWB) {
                                bool lw = false;
                                if (st.sp > 0) {
                                    char lc = s[st.sp - 1];
                                    lw = (lc >= '0' && lc <= '9') || (lc >= 'A' && lc <= 'Z') || (lc >= 'a' && lc <= 'z') || lc == '_';
                                }
                                bool rw = false;
                                if (st.sp < len) {
                                    char rc = s[st.sp];
                                    rw = (rc >= '0' && rc <= '9') || (rc >= 'A' && rc <= 'Z') || (rc >= 'a' && rc <= 'z') || rc == '_';
                                }
                                bool ok = (ins.op == OP_WB) ? (lw != rw) : (lw == rw);
                                if (ok) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            }
                        }

                        for (size_t d = 0; d < dirty_len; ++d) {
                            visited[dirty_words[d]] = 0ULL;
                        }
                        dirty_len = 0;

                        if (matched) {
                            replaced_any = true;
                            if (match_end > pos) {
                                pos = match_end;
                            } else if (pos < len) {
                                out_buf[out_len++] = s[pos++];
                            } else {
                                break;
                            }
                        } else {
                            if (this->m_sticky) {
                                for (size_t k = pos; k < len; ++k) {
                                    out_buf[out_len++] = s[k];
                                }
                                break;
                            }
                            if (pos < len) {
                                out_buf[out_len++] = s[pos++];
                            } else {
                                break;
                            }
                        }
                    }

                    string result;
                    if (!replaced_any) {
                        result = string(pattern);
                    } else {
                        result.size(out_len);
                        for (size_t k = 0; k < out_len; ++k) {
                            result[k] = out_buf[k];
                        }
                    }

                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    delete[] out_buf;
                    return result;
                } catch (...) {
                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    delete[] out_buf;
                    throw;
                }
            }

            bool search(const string& pattern) {
                if (this->m_prog == nullptr || this->m_prog_len == 0) {
                    return true;
                }
                string& s = const_cast<string&>(pattern);
                size_t len = s.size();
                size_t stride = len + 1;
                size_t total_states = this->m_prog_len * stride;
                size_t num_words = (total_states + 63) / 64;

                struct vm_state_t {
                    size_t pc;
                    size_t sp;
                };

                uint64_t* visited = nullptr;
                size_t* dirty_words = nullptr;
                size_t dirty_len = 0;
                size_t dirty_cap = 64;
                vm_state_t* stack = nullptr;
                size_t stack_cap = 64;
                bool found = false;

                try {
                    visited = new uint64_t[num_words]();
                    dirty_words = new size_t[dirty_cap];
                    stack = new vm_state_t[stack_cap];

                    size_t max_start = this->m_sticky ? 0 : len;
                    for (size_t start = 0; start <= max_start; ++start) {
                        size_t stack_len = 0;
                        stack[stack_len++] = vm_state_t{ 0, start };
                        bool matched = false;

                        while (stack_len > 0) {
                            vm_state_t st = stack[--stack_len];
                            size_t state_id = st.pc * stride + st.sp;
                            size_t w = state_id >> 6;
                            uint64_t mask = 1ULL << (state_id & 63);
                            if ((visited[w] & mask) != 0ULL) {
                                continue;
                            }
                            if (visited[w] == 0ULL) {
                                if (dirty_len >= dirty_cap) {
                                    size_t new_cap = dirty_cap * 2;
                                    size_t* nw = new size_t[new_cap];
                                    for (size_t k = 0; k < dirty_len; ++k) nw[k] = dirty_words[k];
                                    delete[] dirty_words;
                                    dirty_words = nw;
                                    dirty_cap = new_cap;
                                }
                                dirty_words[dirty_len++] = w;
                            }
                            visited[w] |= mask;

                            const inst_t& ins = this->m_prog[st.pc];
                            if (ins.op == OP_MATCH) {
                                matched = true;
                                break;
                            } else if (ins.op == OP_JMP) {
                                if (stack_len + 1 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_SPLIT) {
                                if (stack_len + 2 > stack_cap) {
                                    size_t new_cap = stack_cap * 2;
                                    while (new_cap < stack_len + 2) new_cap *= 2;
                                    vm_state_t* ns = new vm_state_t[new_cap];
                                    for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                    delete[] stack;
                                    stack = ns;
                                    stack_cap = new_cap;
                                }
                                stack[stack_len++] = vm_state_t{ ins.y, st.sp };
                                stack[stack_len++] = vm_state_t{ ins.x, st.sp };
                            } else if (ins.op == OP_CHAR) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_ignore_case && sc >= 'A' && sc <= 'Z') {
                                        sc = static_cast<unsigned char>(sc + ('a' - 'A'));
                                    }
                                    if (sc == static_cast<unsigned char>(ins.x)) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_ANY) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if (this->m_dot_all || (sc != '\n' && sc != '\r')) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_CLASS) {
                                if (st.sp < len) {
                                    unsigned char sc = static_cast<unsigned char>(s[st.sp]);
                                    if ((this->m_classes[ins.x].bits[sc >> 6] & (1ULL << (sc & 63))) != 0ULL) {
                                        if (stack_len + 1 > stack_cap) {
                                            size_t new_cap = stack_cap * 2;
                                            vm_state_t* ns = new vm_state_t[new_cap];
                                            for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                            delete[] stack;
                                            stack = ns;
                                            stack_cap = new_cap;
                                        }
                                        stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp + 1 };
                                    }
                                }
                            } else if (ins.op == OP_BOL) {
                                if (st.sp == 0 || (this->m_multiline && (s[st.sp - 1] == '\n' || s[st.sp - 1] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_EOL) {
                                if (st.sp == len || (this->m_multiline && (s[st.sp] == '\n' || s[st.sp] == '\r'))) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            } else if (ins.op == OP_WB || ins.op == OP_NWB) {
                                bool lw = false;
                                if (st.sp > 0) {
                                    char lc = s[st.sp - 1];
                                    lw = (lc >= '0' && lc <= '9') || (lc >= 'A' && lc <= 'Z') || (lc >= 'a' && lc <= 'z') || lc == '_';
                                }
                                bool rw = false;
                                if (st.sp < len) {
                                    char rc = s[st.sp];
                                    rw = (rc >= '0' && rc <= '9') || (rc >= 'A' && rc <= 'Z') || (rc >= 'a' && rc <= 'z') || rc == '_';
                                }
                                bool ok = (ins.op == OP_WB) ? (lw != rw) : (lw == rw);
                                if (ok) {
                                    if (stack_len + 1 > stack_cap) {
                                        size_t new_cap = stack_cap * 2;
                                        vm_state_t* ns = new vm_state_t[new_cap];
                                        for (size_t k = 0; k < stack_len; ++k) ns[k] = stack[k];
                                        delete[] stack;
                                        stack = ns;
                                        stack_cap = new_cap;
                                    }
                                    stack[stack_len++] = vm_state_t{ st.pc + 1, st.sp };
                                }
                            }
                        }

                        for (size_t d = 0; d < dirty_len; ++d) {
                            visited[dirty_words[d]] = 0ULL;
                        }
                        dirty_len = 0;

                        if (matched) {
                            found = true;
                            break;
                        }
                    }

                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                } catch (...) {
                    delete[] visited;
                    delete[] dirty_words;
                    delete[] stack;
                    throw;
                }

                return found;
            }

            regexp& operator=(const regexp& other) {
                if (this == &other) {
                    return *this;
                }
                inst_t* new_prog = nullptr;
                cclass_t* new_classes = nullptr;
                try {
                    if (other.m_prog_len > 0 && other.m_prog != nullptr) {
                        new_prog = new inst_t[other.m_prog_len];
                        for (size_t i = 0; i < other.m_prog_len; ++i) {
                            new_prog[i] = other.m_prog[i];
                        }
                    }
                    if (other.m_class_len > 0 && other.m_classes != nullptr) {
                        new_classes = new cclass_t[other.m_class_len];
                        for (size_t i = 0; i < other.m_class_len; ++i) {
                            new_classes[i] = other.m_classes[i];
                        }
                    }
                } catch (...) {
                    delete[] new_prog;
                    delete[] new_classes;
                    throw;
                }

                delete[] this->m_prog;
                delete[] this->m_classes;
                this->m_source = other.m_source;
                this->m_flags = other.m_flags;
                this->m_global = other.m_global;
                this->m_ignore_case = other.m_ignore_case;
                this->m_multiline = other.m_multiline;
                this->m_dot_all = other.m_dot_all;
                this->m_unicode = other.m_unicode;
                this->m_unicode_sets = other.m_unicode_sets;
                this->m_sticky = other.m_sticky;
                this->m_has_indices = other.m_has_indices;
                this->m_prog = new_prog;
                this->m_prog_len = (new_prog != nullptr) ? other.m_prog_len : 0;
                this->m_classes = new_classes;
                this->m_class_len = (new_classes != nullptr) ? other.m_class_len : 0;
                return *this;
            }

            regexp& operator=(regexp&& other) {
                if (this == &other) {
                    return *this;
                }
                delete[] this->m_prog;
                delete[] this->m_classes;

                this->m_source = static_cast<string&&>(other.m_source);
                this->m_flags = static_cast<string&&>(other.m_flags);
                this->m_global = other.m_global;
                this->m_ignore_case = other.m_ignore_case;
                this->m_multiline = other.m_multiline;
                this->m_dot_all = other.m_dot_all;
                this->m_unicode = other.m_unicode;
                this->m_unicode_sets = other.m_unicode_sets;
                this->m_sticky = other.m_sticky;
                this->m_has_indices = other.m_has_indices;
                this->m_prog = other.m_prog;
                this->m_prog_len = other.m_prog_len;
                this->m_classes = other.m_classes;
                this->m_class_len = other.m_class_len;

                other.m_global = false;
                other.m_ignore_case = false;
                other.m_multiline = false;
                other.m_dot_all = false;
                other.m_unicode = false;
                other.m_unicode_sets = false;
                other.m_sticky = false;
                other.m_has_indices = false;
                other.m_prog = nullptr;
                other.m_prog_len = 0;
                other.m_classes = nullptr;
                other.m_class_len = 0;
                return *this;
            }

    };
};

#endif