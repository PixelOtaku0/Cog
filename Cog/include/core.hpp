#pragma once


// Common Standard Library Includes
#include <vector>
#include <array>
#include <memory>
#include <fstream>
#include <functional>
#include <filesystem>
#include <chrono>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdlib.h>
#include <stdio.h>
#include <charconv>
#include <stdexcept>
#include <algorithm>
#include <variant>
#include <queue>
#include <unordered_map>
#include <map>

#include <string>
#include <cstdint>
#include <cstddef>
#include <limits>
#include <cmath>

// Type Aliases
using str = std::string;
using vstr = std::string_view;

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using i8 = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using f32 = float;
using f64 = double;



template<typename _T>
using WeakRef = std::weak_ptr<_T>;				// Weak Pointers

template<typename _T>
using Ref = std::shared_ptr<_T>;				// Shared Pointers

template<typename _T, typename ... Args>
Ref<_T> MakeRef(Args... args) {
	return std::make_shared<_T>(args...);
}

template<typename _T>
using Scoped = std::unique_ptr<_T>;				// Unique Pointers

template<typename _T, typename ... Args>
Scoped<_T> MakeScoped(Args... args) {
	return std::make_unique<_T>(args...);
}


// '#' Defines

// self
#define SELF (*this)

// template as string
template<typename T> const char* getTypeName();
#define TEMPLATE_NAME(T) template<> const char* getTypeName<T>() { return #T; }

// Assertion
#define ASSERT(x, ...) {                                                        \
    if (!(x)) {                                                                 \
        std::cout << "\033[1;31m[assertion]: " << __VA_ARGS__ << "\033[0m\n";   \
        __debugbreak();                                                         \
    }                                                                           \
}