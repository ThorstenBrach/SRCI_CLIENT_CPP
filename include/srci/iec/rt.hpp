// SRCI Robot Library - C++ client: runtime of the generated code (operators, conversions, strings)
// SPDX-License-Identifier: MIT
#pragma once

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <type_traits>

#include "srci/iec/standard.hpp"

namespace srci {

/// Base class of all function blocks. Function blocks are registered by address in the
/// ActiveCommandRegister while a command runs, so they can neither be copied nor moved.
class FunctionBlock {
public:
    FunctionBlock() = default;
    virtual ~FunctionBlock() = default;
    virtual void operator()() = 0;

protected:  // only the telegram buffers are values
    FunctionBlock(const FunctionBlock&) = default;
    FunctionBlock& operator=(const FunctionBlock&) = default;
};

// ---------------------------------------------------------------------- references and pointers

/// Reference to a scalar. The target may be an unaligned member of a packed structure, a C++
/// reference to it is not allowed; the value is copied instead.
template <typename T>
class Ref {
public:
    Ref() = default;
    Ref(std::nullptr_t) {}
    explicit Ref(void* target) : _target(target) {}
    T get() const {
        T value;
        std::memcpy(&value, _target, sizeof(T));
        return value;
    }
    void set(const T& value) const { std::memcpy(_target, &value, sizeof(T)); }
    bool valid() const { return _target != nullptr; }
    void* address() const { return _target; }

private:
    void* _target = nullptr;
};

/// VAR_IN_OUT of type ARRAY[*]: data and bounds of the array.
template <typename T>
struct ArrayRef {
    T* data = nullptr;

    ArrayRef() = default;
    ArrayRef(T* first, long long lower_bound, long long upper_bound)
        : data(first), _lower(lower_bound), _upper(upper_bound) {}
    template <long long L, long long U>
    ArrayRef(ARRAY<L, U, T>& array) : data(array.data), _lower(L), _upper(U) {}

    template <typename I>
    T& operator[](I index) const {
        return data[static_cast<long long>(index) - _lower];
    }
    long long lower() const { return _lower; }
    long long upper() const { return _upper; }
    bool valid() const { return data != nullptr; }
    UDINT size_bytes() const { return static_cast<UDINT>(static_cast<std::size_t>(_upper - _lower + 1) * sizeof(T)); }

private:
    long long _lower = 0;
    long long _upper = -1;
};

/// ADR: address as byte pointer (ST adds offsets in bytes).
inline BYTE* adr(const volatile void* p) { return static_cast<BYTE*>(const_cast<void*>(p)); }

template <typename T>
T* ptr_cast(void* p) {
    return static_cast<T*>(p);
}

inline DINT SysDepMemCpy(void* dest, const void* src, long long len) {
    if (len > 0) std::memmove(dest, src, static_cast<std::size_t>(len));
    return 0;
}
inline DINT SysDepMemSet(void* dest, int value, long long len) {
    if (len > 0) std::memset(dest, value, static_cast<std::size_t>(len));
    return 0;
}
inline DINT SysDepMemCmp(const void* a, const void* b, long long len) {
    return len > 0 ? std::memcmp(a, b, static_cast<std::size_t>(len)) : 0;
}
inline BOOL SysDepIsValidReal(LREAL value) { return std::isfinite(value); }

// ---------------------------------------------------------------------- operators

/// AND / OR of ST evaluate both operands, from left to right.
struct Both {
    bool a;
    bool b;
    bool all() const { return a && b; }
    bool any() const { return a || b; }
};

/// Value of an enumeration (or an integer) as integer.
template <typename T>
constexpr auto to_int(T value) {
    if constexpr (std::is_enum_v<T>) {
        return static_cast<std::underlying_type_t<T>>(value);
    } else {
        return value;
    }
}

inline LINT idiv(LINT a, LINT b) { return b == 0 ? 0 : a / b; }
inline LINT imod(LINT a, LINT b) { return b == 0 ? 0 : a % b; }

template <typename T>
BOOL bit(T value, int index) {
    return ((static_cast<ULINT>(to_int(value)) >> index) & 1U) != 0;
}
template <typename T>
T set_bit(T value, int index, BOOL state) {
    const ULINT mask = ULINT(1) << index;
    const ULINT v = static_cast<ULINT>(value);
    return static_cast<T>(state ? (v | mask) : (v & ~mask));
}

template <typename T>
T SHL(T value, LINT n) {
    return n >= 64 ? T(0) : static_cast<T>(static_cast<ULINT>(value) << n);
}
template <typename T>
T SHR(T value, LINT n) {
    return n >= 64 ? T(0) : static_cast<T>(static_cast<std::make_unsigned_t<T>>(value) >> n);
}
template <typename T>
T ROL(T value, LINT n) {
    using U = std::make_unsigned_t<T>;
    const int bits = static_cast<int>(sizeof(T) * 8);
    const int k = static_cast<int>(n % bits);
    const ULINT v = static_cast<U>(value);
    return k == 0 ? value : static_cast<T>(static_cast<U>((v << k) | (v >> (bits - k))));
}
template <typename T>
T ROR(T value, LINT n) {
    const int bits = static_cast<int>(sizeof(T) * 8);
    return ROL(value, bits - static_cast<int>(n % bits));
}

template <typename T>
T LIMIT(T low, T value, T high) {
    return value < low ? low : value > high ? high : value;
}
template <typename T>
T MIN(T a, T b) {
    return b < a ? b : a;
}
template <typename T>
T MAX(T a, T b) {
    return a < b ? b : a;
}

template <typename T>
T ABS(T value) {
    return value < T(0) ? -value : value;
}

// ---------------------------------------------------------------------- strings

/// Text argument: STRING(n) of any length or a literal.
struct Text {
    const char* data;
    std::size_t size;
    Text(const char* text) : data(text), size(std::strlen(text)) {}
    template <std::size_t N>
    Text(const STRING<N>& text) : data(text.data), size(text.size()) {}
};

/// Collects a result of at most 255 characters.
class TextBuilder {
public:
    TextBuilder& add(const char* text, std::size_t n) {
        for (std::size_t i = 0; i < n && _size < 255; ++i) _text.data[_size++] = text[i];
        return *this;
    }
    TextBuilder& add(const Text& text) { return add(text.data, text.size); }
    const STRING<255>& text() const { return _text; }

private:
    STRING<255> _text;
    std::size_t _size = 0;
};

inline bool operator==(const Text& a, const Text& b) {
    return a.size == b.size && std::memcmp(a.data, b.data, a.size) == 0;
}
inline bool operator!=(const Text& a, const Text& b) { return !(a == b); }

inline INT LEN(const Text& s) { return static_cast<INT>(s.size); }
template <typename... T>
STRING<255> CONCAT(const T&... parts) {
    TextBuilder b;
    (b.add(Text(parts)), ...);
    return b.text();
}
inline STRING<255> MID(const Text& s, LINT len, LINT pos) {
    TextBuilder b;
    const LINT size = static_cast<LINT>(s.size);
    if (pos >= 1 && len > 0 && pos <= size) {
        const LINT rest = size - (pos - 1);
        b.add(s.data + pos - 1, static_cast<std::size_t>(len < rest ? len : rest));
    }
    return b.text();
}
inline STRING<255> LEFT(const Text& s, LINT size) { return MID(s, size, 1); }
inline STRING<255> RIGHT(const Text& s, LINT size) {
    const LINT n = static_cast<LINT>(s.size);
    return size >= n ? MID(s, n, 1) : MID(s, size, n - size + 1);
}
inline INT FIND(const Text& s, const Text& what) {
    for (std::size_t i = 0; i + what.size <= s.size; ++i) {
        if (std::memcmp(s.data + i, what.data, what.size) == 0) return static_cast<INT>(i + 1);
    }
    return 0;
}
/// Replaces `len` characters from position `pos` (1 based) by `by`.
inline STRING<255> REPLACE(const Text& s, const Text& by, LINT len, LINT pos) {
    const std::size_t start = static_cast<std::size_t>(LIMIT<LINT>(0, pos - 1, static_cast<LINT>(s.size)));
    const std::size_t from = pos < 1 ? 0 : static_cast<std::size_t>(pos - 1);
    const std::size_t end = from + static_cast<std::size_t>(len < 0 ? 0 : len);
    TextBuilder b;
    b.add(s.data, start).add(by);
    if (end < s.size) b.add(s.data + end, s.size - end);
    return b.text();
}
inline STRING<255> DELETE(const Text& s, LINT len, LINT pos) { return REPLACE(s, "", len, pos); }
/// Inserts `what` after position `pos`.
inline STRING<255> INSERT(const Text& s, const Text& what, LINT pos) { return REPLACE(s, what, 0, pos + 1); }

// ---------------------------------------------------------------------- conversions

/// <number>_TO_<number>: reals are rounded (halves away from zero), integers are cut.
template <typename To, typename From>
To convert(From value) {
    if constexpr (std::is_same_v<To, bool>) {
        return value != From(0);
    } else if constexpr (std::is_floating_point_v<From> && std::is_integral_v<To>) {
        if (!std::isfinite(value)) return To(0);
        const double rounded = std::floor(std::fabs(static_cast<double>(value)) + 0.5);
        if (rounded >= 9.2e18) return To(0);
        const LINT number = static_cast<LINT>(rounded);
        return static_cast<To>(value >= From(0) ? number : -number);
    } else {
        return static_cast<To>(value);
    }
}
inline DINT TRUNC(LREAL value) { return static_cast<DINT>(static_cast<LINT>(std::trunc(value))); }

inline STRING<255> BOOL_TO_STRING(BOOL value) { return value ? "TRUE" : "FALSE"; }

/// All integer types.
template <typename T>
STRING<255> INT_TO_STRING(T value) {
    char text[24];
    if constexpr (std::is_same_v<T, ULINT>) {
        std::snprintf(text, sizeof(text), "%llu", static_cast<unsigned long long>(value));
    } else {
        std::snprintf(text, sizeof(text), "%lld", static_cast<long long>(value));
    }
    return text;
}

/// Shortest text that gives the same value again, with at least one decimal.
inline STRING<255> real_to_string(double value, bool single) {
    if (std::isnan(value)) return "NaN";
    if (std::isinf(value)) return value > 0 ? "INF" : "-INF";
    char text[64];
    int digits = 1;
    for (; digits < (single ? 9 : 17); ++digits) {
        std::snprintf(text, sizeof(text), "%.*e", digits - 1, value);
        const double back = std::strtod(text, nullptr);
        if (single ? static_cast<float>(back) == static_cast<float>(value) : back == value) break;
    }
    std::snprintf(text, sizeof(text), "%.*e", digits - 1, value);
    const double number = std::strtod(text, nullptr);
    const double magnitude = std::fabs(number);
    const char* e = std::strchr(text, 'e');
    const int exponent = std::atoi(e + 1);
    if (magnitude == 0.0 || (magnitude >= 1e-5 && magnitude < 1e7)) {
        const int decimals = digits - 1 - exponent;
        std::snprintf(text, sizeof(text), "%.*f", decimals < 1 ? 1 : decimals, number);
        return text;
    }
    TextBuilder b;
    b.add(text, static_cast<std::size_t>(e - text));
    if (digits == 1) b.add(".0");
    char tail[16];
    std::snprintf(tail, sizeof(tail), "e%+03d", exponent);
    return b.add(tail).text();
}
inline STRING<255> REAL_TO_STRING(REAL value) { return real_to_string(static_cast<double>(value), true); }
inline STRING<255> LREAL_TO_STRING(LREAL value) { return real_to_string(value, false); }

inline STRING<255> TIME_TO_STRING(ULINT ms) {
    if (ms == 0) return "T#0ms";
    static constexpr struct {
        const char* unit;
        ULINT size;
    } units[] = {{"d", 86400000}, {"h", 3600000}, {"m", 60000}, {"s", 1000}, {"ms", 1}};
    TextBuilder b;
    b.add("T#");
    for (const auto& u : units) {
        const ULINT count = ms / u.size;
        ms %= u.size;
        if (count != 0) b.add(INT_TO_STRING(count)).add(u.unit);
    }
    return b.text();
}
inline STRING<255> TOD_TO_STRING(TOD ms) {
    char text[40];
    int n = std::snprintf(text, sizeof(text), "TOD#%u:%u:%u", ms / 3600000U, ms / 60000U % 60U, ms / 1000U % 60U);
    if (ms % 1000U != 0) {
        n += std::snprintf(text + n, sizeof(text) - static_cast<std::size_t>(n), ".%03u", ms % 1000U);
        while (text[n - 1] == '0') text[--n] = '\0';
    }
    return text;
}

struct CivilDate {
    int year;
    unsigned month;
    unsigned day;
};
inline CivilDate civil_date(DATE seconds) {
    const LINT z = static_cast<LINT>(seconds / 86400U) + 719468;
    const LINT era = z / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned month = mp < 10 ? mp + 3 : mp - 9;
    return {static_cast<int>(yoe + era * 400) + (month <= 2 ? 1 : 0), month, doy - (153 * mp + 2) / 5 + 1};
}
inline STRING<255> DATE_TO_STRING(DATE seconds) {
    const CivilDate d = civil_date(seconds);
    char text[40];
    std::snprintf(text, sizeof(text), "D#%d-%u-%u", d.year, d.month, d.day);
    return text;
}
inline STRING<255> DT_TO_STRING(DT seconds) {
    const CivilDate d = civil_date(seconds);
    const unsigned s = seconds % 86400U;
    char text[60];
    std::snprintf(text, sizeof(text), "DT#%d-%u-%u-%u:%u:%u", d.year, d.month, d.day, s / 3600U, s / 60U % 60U,
                  s % 60U);
    return text;
}

/// STRING_TO_<type>: texts that are not a number give 0; "16#FF" is accepted.
template <typename To>
To string_to(const Text& text) {
    const STRING<255> copy = MID(text, 255, 1);
    const char* p = copy.data;
    while (*p == ' ') ++p;
    if constexpr (std::is_same_v<To, bool>) {
        const bool word = (p[0] == 'T' || p[0] == 't') && (p[1] == 'R' || p[1] == 'r') &&
                          (p[2] == 'U' || p[2] == 'u') && (p[3] == 'E' || p[3] == 'e') && p[4] == '\0';
        return word || (p[0] == '1' && p[1] == '\0');
    } else {
        const char* hash = std::strchr(p, '#');
        if constexpr (std::is_integral_v<To>) {
            if (hash != nullptr) {
                const int base = std::atoi(p);
                return base < 2 || base > 36 ? To(0) : static_cast<To>(std::strtoull(hash + 1, nullptr, base));
            }
        }
        char* end = nullptr;
        const double number = std::strtod(p, &end);
        while (*end == ' ') ++end;
        if (end == p || *end != '\0' || !std::isfinite(number)) return To(0);
        if constexpr (std::is_integral_v<To>) return static_cast<To>(static_cast<LINT>(number));
        else return static_cast<To>(number);
    }
}

}  // namespace srci
