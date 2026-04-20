#pragma once

#include "core.hpp"

namespace cg {

    // Check if a value of type 'T' is in a container of other values of the same type.
    template<typename _T, typename _Container>
    bool contains(const _T& value, const _Container& c) {
        return std::find(std::begin(c), std::end(c), value) != std::end(c);
    }

    // Check if a value is in a c-style array of other values of the same type.
    template<typename _T, u64 _Size>
    bool contains(const _T& value, const _T (&c)[_Size]) {
        for (u64 i = 0; i < _Size; i++) {
            if (c[i] == value) return true;
        }
        return false;
    }

    // Check if a character is an alphabet
    bool IsAlpha(char _char);

    // Check if a character is a number
    bool IsNum(char _char);

    // Return a string / char with several copies of the character.
    str CharMul(char _char, u32 count);
    str StringMul(str _str, u32 count);

    // read from a file then return a string from the file comntents.
    str readF(const str& path);

    // write given string data to a file.
    void writeF(const str& path, const str& data);

    // Split a string whenever certain characters are found and return a list of those.
    std::vector<str> split(str input, std::initializer_list<char> split_chars = { ' ', '\n', '\t' });

} // cg