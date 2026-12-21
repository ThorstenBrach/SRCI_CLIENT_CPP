// SRCI Robot Library - C++ client: elementary types of IEC 61131-3 with the memory layout of the PLC
// SPDX-License-Identifier: MIT
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace srci {

using BOOL = bool;
using BYTE = std::uint8_t;
using WORD = std::uint16_t;
using DWORD = std::uint32_t;
using LWORD = std::uint64_t;
using SINT = std::int8_t;
using USINT = std::uint8_t;
using INT = std::int16_t;
using UINT = std::uint16_t;
using DINT = std::int32_t;
using UDINT = std::uint32_t;
using LINT = std::int64_t;
using ULINT = std::uint64_t;
using REAL = float;
using LREAL = double;
using TIME = std::uint32_t;   ///< milliseconds
using LTIME = std::uint64_t;  ///< nanoseconds
using TOD = std::uint32_t;    ///< milliseconds since midnight
using DATE = std::uint32_t;   ///< seconds since 1970-01-01
using DT = std::uint32_t;     ///< seconds since 1970-01-01

static_assert(sizeof(BOOL) == 1 && sizeof(REAL) == 4 && sizeof(LREAL) == 8,
              "the elementary types must have the size they have on the PLC");

/// STRING(N): N characters and the terminating zero; longer texts are cut like in ST.
template <std::size_t N>
struct STRING {
    char data[N + 1] = {};

    STRING() = default;
    STRING(const char* text) { assign(text); }
    template <std::size_t M>
    STRING(const STRING<M>& other) {
        assign(other.data);
    }

    void assign(const char* text) {
        std::size_t i = 0;
        for (; i < N && text[i] != '\0'; ++i) data[i] = text[i];
        std::memset(data + i, 0, N + 1 - i);
    }
    template <typename I>
    BYTE& operator[](I index) {  ///< text[0] is the first character, as on the PLC
        return reinterpret_cast<BYTE&>(data[static_cast<std::size_t>(index)]);
    }
    template <typename I>
    BYTE operator[](I index) const {
        return static_cast<BYTE>(data[static_cast<std::size_t>(index)]);
    }
    const char* c_str() const { return data; }
    std::size_t size() const {
        std::size_t i = 0;
        while (i < N && data[i] != '\0') ++i;
        return i;
    }
};

template <std::size_t N, std::size_t M>
bool operator==(const STRING<N>& a, const STRING<M>& b) {
    return a.size() == b.size() && std::memcmp(a.data, b.data, a.size()) == 0;
}
template <std::size_t N, std::size_t M>
bool operator!=(const STRING<N>& a, const STRING<M>& b) {
    return !(a == b);
}

#pragma pack(push, 1)
/// ARRAY [Lower..Upper] OF T, indexed with the ST bounds. Like on the PLC the index is not checked;
/// define SRCI_CHECK_BOUNDS to clamp it to the bounds (debugging).
template <long long Lower, long long Upper, typename T>
struct ARRAY {
    static_assert(Upper >= Lower, "empty array");
    static constexpr std::size_t count = static_cast<std::size_t>(Upper - Lower + 1);
    T data[count] = {};

    template <typename I>
    T& operator[](I index) {
        return data[offset(static_cast<long long>(index))];
    }
    template <typename I>
    const T& operator[](I index) const {
        return data[offset(static_cast<long long>(index))];
    }
    static constexpr long long lower() { return Lower; }
    static constexpr long long upper() { return Upper; }

    /// Sets all elements (of nested arrays: all innermost elements).
    template <typename V>
    void fill(const V& value) {
        for (T& item : data) fill_item(item, value);
    }

private:
    static std::size_t offset(long long index) {
#ifdef SRCI_CHECK_BOUNDS
        if (index < Lower) index = Lower;
        if (index > Upper) index = Upper;
#endif
        return static_cast<std::size_t>(index - Lower);
    }
    static void fill_item(T& item, const T& value) { item = value; }
    template <typename V>
    static void fill_item(T& item, const V& value) {
        item.fill(value);
    }
};
#pragma pack(pop)

}  // namespace srci
