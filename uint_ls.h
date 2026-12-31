//
// Created by mailm on 30/12/2026.
//

#pragma once
#include "uint_str.h"

// uint_ls: an unsigned integer class that uses unsigned long long by default
// and only switches to uint_str when necessary to improve efficiency
// name "uint_ls" : 'l' stands for unsigned long long, 's' stands for uint_str

class uint_ls {
    uint_str big;
    unsigned long long small;
    bool is_big;
public:
    const inline static uint_str max_small = static_cast<unsigned long long>(-1);
    const inline static uint_str min_big = max_small + 1;
    // Specification: If number <= max_small, it must be stored with small.
    // i.e. if you want to store 100, it MUST be stored with small with is_big == false.
    // This is critical to many operations
    // The member (big or small) that isn't being used is assumed to be garbage data
    uint_ls() noexcept: small(0), is_big(false){}
    uint_ls(const int& input): small(input),is_big(false) {
        if (input < 0) throw std::domain_error("Cannot convert negative int to uint_ls");
    }
    uint_ls(const short& input): small(input),is_big(false) {
        if (input < 0) throw std::domain_error("Cannot convert negative short to uint_ls");
    }
    uint_ls(const long& input): small(input),is_big(false) {
        if (input < 0) throw std::domain_error("Cannot convert negative long to uint_ls");
    }
    uint_ls(const long long& input): small(input),is_big(false) {
        if (input < 0) throw std::domain_error("Cannot convert negative long long to uint_ls");
    }
    uint_ls(const bool& input) noexcept: small(input),is_big(false) {}
    uint_ls(const unsigned long long& input) noexcept: small(input),is_big(false) {}
    uint_ls(const unsigned long& input) noexcept: small(input),is_big(false) {}
    uint_ls(const unsigned int& input) noexcept: small(input),is_big(false) {}
    uint_ls(const unsigned short& input) noexcept: small(input),is_big(false) {}
    uint_ls(const uint_str& input) noexcept {
        if (input <= max_small) {
            small = static_cast<unsigned long long>(input);
            is_big = false;
        }
        else {
            big = input;
            is_big = true;
        }
    }
    uint_ls(uint_str&& input) noexcept {
        if (input <= max_small) {
            small = static_cast<unsigned long long>(input);
            is_big = false;
        }
        else {
            big = std::move(input);
            is_big = true;
        }
    }
    uint_ls(const std::string& input){
        big = input;
        if (big <= max_small) {
            small = static_cast<unsigned long long>(big);
            is_big = false;
        }
        else is_big = true;
    }
    uint_ls(const char* input) : uint_ls(std::string(input)){}
    uint_ls(const uint_ls& copy) noexcept : is_big(copy.is_big) {
        if (is_big) big = copy.big;
        else small = copy.small;
    }
    uint_ls(uint_ls&& copy) noexcept : is_big(copy.is_big) {
        if (is_big) big = std::move(copy.big);
        else small = copy.small;
    }

    uint_ls& operator=(const uint_ls& copy) noexcept {
        is_big = copy.is_big;
        if (is_big) big = copy.big;
        else small = copy.small;
        return *this;
    }

    uint_ls& operator=(uint_ls&& copy) noexcept {
        is_big = copy.is_big;
        if (is_big) big = std::move(copy.big);
        else small = copy.small;
        return *this;
    }
    uint_ls(const std::vector<unsigned int>& input) {
        big = input;
        if (big <= max_small) {
            small = static_cast<unsigned long long>(big);
            is_big = false;
        }
        else is_big = true;
    }
    ~uint_ls() = default;

    [[nodiscard]] const uint_str& get_big() const noexcept {return big;}
    [[nodiscard]] const unsigned long long& get_small() const noexcept {return small;}
    [[nodiscard]] const bool& get_is_big() const noexcept {return is_big;}

    void debug_print() const {
        std::cout << "{" << std::endl;
        std::cout << "big  : " << big << std::endl;
        std::cout << "small: " << small << std::endl;
        std::cout << "is_big: " << is_big << std::endl;
        std::cout << "}" << std::endl;
    }

    friend uint_ls operator+(const uint_ls& x, const uint_ls& y);
    uint_ls& operator+=(const uint_ls& y);
    uint_ls& operator++();
    uint_ls operator++(int);
    friend uint_ls operator-(const uint_ls& x, const uint_ls& y);
    uint_ls& operator-=(const uint_ls& y);
    uint_ls& operator--();
    uint_ls operator--(int);
    friend uint_ls operator*(const uint_ls& x, const uint_ls& y);
    uint_ls& operator*=(const uint_ls& y);
    friend uint_ls operator/(const uint_ls& x, const uint_ls& y);
    uint_ls& operator/=(const uint_ls& y);
    friend uint_ls operator%(const uint_ls& x, const uint_ls& y);
    uint_ls& operator%=(const uint_ls& y);
};

inline std::ostream& operator<<(std::ostream& os, const uint_ls& number){
    if (number.get_is_big()) {os << number.get_big();}
    else {os << number.get_small();}
    return os;
}

inline bool operator<(const uint_ls& x, const uint_ls& y) {
    if (!x.get_is_big() && y.get_is_big()) return true;
    if (x.get_is_big() && !y.get_is_big()) return false;
    if (x.get_is_big() && y.get_is_big()) return x.get_big() < y.get_big();
    else return x.get_small() < y.get_small();
}

inline bool operator<=(const uint_ls& x, const uint_ls& y) {
    if (!x.get_is_big() && y.get_is_big()) return true;
    if (x.get_is_big() && !y.get_is_big()) return false;
    if (x.get_is_big() && y.get_is_big()) return x.get_big() <= y.get_big();
    else return x.get_small() <= y.get_small();
}

inline bool operator>(const uint_ls& x, const uint_ls& y) {return y < x;}

inline bool operator>=(const uint_ls& x, const uint_ls& y) {return y <= x;}

inline bool operator==(const uint_ls& x, const uint_ls& y) {
    if (x.get_is_big() != y.get_is_big()) return false;
    if (x.get_is_big()) return x.get_big() == y.get_big();
    else return x.get_small() == y.get_small();
}

inline bool operator!=(const uint_ls& x, const uint_ls& y) {
    return !(x==y);
}

inline uint_ls operator+(const uint_ls& x, const uint_ls& y) {
    if (x.is_big && y.is_big) {
        return x.big + y.big;
    }
    if (!x.is_big && y.is_big) {
        return x.small + y.big;
    }
    if (x.is_big && !y.is_big) { // overflow
        return x.big + y.small;
    }
    unsigned long long sum = x.small + y.small;
    if (sum < x.small) return static_cast<uint_str>(sum) + uint_ls::min_big;
    return sum;
}

inline uint_ls& uint_ls::operator+=(const uint_ls& y) {
    uint_ls& x = *this;
    if (x.is_big && y.is_big) {
        x.big += y.big;
        return x;
    }
    if (!x.is_big && y.is_big) {
        x.big = x.small + y.big;
        x.is_big = true;
        return x;
    }
    if (x.is_big && !y.is_big) {
        x.big += y.small;
        return x;
    }
    unsigned long long sum = x.small + y.small;
    if (sum < x.small) { // overflow
        x.big = sum + min_big;
        x.is_big = true;
        return x;
    }
    x.small = sum;
    return x;
}

inline uint_ls& uint_ls::operator++() {
    if (!is_big) {
        ++small;
        if (!small) {
            big = min_big;
            is_big = true;
        }
    }
    else ++big;
    return *this;
}

inline uint_ls uint_ls::operator++(int) {
    uint_ls copy = *this;
    if (!is_big) {
        ++small;
        if (!small) {
            big = min_big;
            is_big = true;
        }
    }
    else ++big;
    return copy;
}

inline uint_ls operator-(const uint_ls& x, const uint_ls& y) {
    if (!x.is_big && !y.is_big) {
        if (x.small < y.small) throw std::underflow_error
        ("Subtraction resulted in negative number, not supported for uint_ls");
        return x.small - y.small;
    }
    if (x.is_big && !y.is_big) {
        return x.big - y.small;
    }
    if (x.is_big && y.is_big) {
        return x.big - y.big;
    }
    throw std::underflow_error("Subtraction resulted in negative number, not supported for uint_ls");
    return 0;
}

inline uint_ls& uint_ls::operator-=(const uint_ls& y) {
    if (!is_big && !y.is_big) {
        if (small < y.small) throw std::underflow_error
        ("Subtraction resulted in negative number, not supported for uint_ls");
        small -= y.small;
        return *this;
    }
    if (is_big && !y.is_big) {
        big -= y.small;
        if (big <= max_small) {
            is_big = false;
            small = static_cast<unsigned long long>(big);
        }
        return *this;
    }
    if (is_big && y.is_big) {
        big -= y.big;
        if (big <= max_small) {
            is_big = false;
            small = static_cast<unsigned long long>(big);
        }
        return *this;
    }
    throw std::underflow_error("Subtraction resulted in negative number, not supported for uint_ls");
    return *this;
}

inline uint_ls& uint_ls::operator--() {
    if (!is_big) {
        if (!small) throw std::underflow_error
        ("Subtraction resulted in negative number, not supported for uint_ls");
        --small;
    }
    else {
        if (big == min_big) {
            small = -1;
            is_big = false;
        }
        else --big;
    }
    return *this;
}

inline uint_ls uint_ls::operator--(int) {
    uint_ls copy = *this;
    if (!is_big) {
        if (!small) throw std::underflow_error
        ("Subtraction resulted in negative number, not supported for uint_ls");
        --small;
    }
    else {
        if (big == min_big) {
            small = -1;
            is_big = false;
        }
        else --big;
    }
    return copy;
}