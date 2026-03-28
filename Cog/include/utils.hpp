#pragma once

#include "core.hpp"

namespace cg {

    // Check if a value is in a vector of other values of the same type. O(n) time complexity.
    template<typename _T>
    bool in_array(_T test, std::vector<_T> _arr) {
        for (auto _a : _arr) {
            if (_a == test) return true;
        }
        return false;
    }

    // Check if a value is in an initializer_list of other values of the same type. O(n) time complexity.
    template<typename _T>
    bool in_array(_T test, std::initializer_list<_T> _arr) {
        for (auto _a : _arr) {
            if (_a == test) return true;
        }
        return false;
    }

    // Check if a value is in an array of other values of the same type. O(n) time complexity.
    template<typename _T, u64 _Size>
    bool in_array(_T test, std::array<_T, _Size> _arr) {
        for (u64 i = 0; i < _Size; i++) {
            if (_arr[i] == test) return true;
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

    // read from a file then create a string from the file comntents.
    str readF(const str& path);

    // write given string data to a file.
    void writeF(const str& path, const str& data);

    // Split a string whenever certain characters are found and return a list of those.
    std::vector<str> split(str input, std::initializer_list<char> split_chars = { ' ', '\n', '\t' });

} // cg