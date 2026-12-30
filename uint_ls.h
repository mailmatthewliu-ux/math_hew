//
// Created by mailm on 30/12/2026.
//

#pragma once
#include "uint_str.h"

// uint_ls: an unsigned integer class that uses unsigned long long by default
// and only switches to uint_str when necessary
// 'l' stands for 'long long', 's' stands for 'string'

class uint_ls {
    uint_str big;
    unsigned long long small;
    bool is_big;
public:
    const inline static uint_str max_small = static_cast<unsigned long long>(-1);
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
    uint_ls(uint_ls&& copy) noexcept : is_big(std::move(copy.is_big)) {
        if (is_big) big = std::move(copy.big);
        else small = std::move(copy.small);
    }

    uint_ls& operator=(const uint_ls& copy) noexcept {
        is_big = copy.is_big;
        if (is_big) big = copy.big;
        else small = copy.small;
    }

    uint_ls& operator=(const uint_ls&& copy) noexcept {
        is_big = copy.is_big;
        if (is_big) big = std::move(copy.big);
        else small = std::move(copy.small);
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
    ~uint_ls(){}

    const uint_str& get_big() const noexcept {return big;}
    const unsigned long long& get_small() const noexcept {return small;}
    const bool& get_is_big() const noexcept {return is_big;}

    void debug_print() const {
        std::cout << "{" << std::endl;
        std::cout << "big: " << big << std::endl;
        std::cout << "small: " << small << std::endl;
        std::cout << "is_big: " << is_big << std::endl;
        std::cout << "}" << std::endl;
    }
};

std::ostream& operator<<(std::ostream& os, const uint_ls& number){
    if (number.get_is_big()) {os << number.get_big();}
    else {os << number.get_small();}
    return os;
}
