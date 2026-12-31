#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

// TODO: Make wrapper class automatically switching between this and unsigned long long
// TODO: then make class with all rationals, then all polynomials with int power
// so I can finally run gram-schmidt and the dot products will be absolutely zero
// P.S. Using strings was a big mistake

class uint_str {
    std::string num;
    void erase_front_zero() noexcept {
        size_t digits = 0;
        for (size_t i = 0; i < num.size(); i++){
            if (num[i] == '0') digits++;
            else break;
        }
        num.erase(0,digits);
        if (num.size() == 0) num = "0";
    }

    // No checking, assumes str is valid. Must be called explicitly with dummy bool.
    uint_str(std::string&& input,bool) noexcept : num(std::move(input)) {}

    public:

    uint_str() noexcept : num("0"){}
    uint_str(const int& input): num(std::to_string(input)) {
        if (input < 0) throw std::domain_error("Cannot convert negative int to uint_str");
    }
    uint_str(const short& input): num(std::to_string(input)) {
        if (input < 0) throw std::domain_error("Cannot convert negative short to uint_str");
    }
    uint_str(const long& input): num(std::to_string(input)) {
        if (input < 0) throw std::domain_error("Cannot convert negative long to uint_str");
    }
    uint_str(const long long& input): num(std::to_string(input)) {
        if (input < 0) throw std::domain_error("Cannot convert negative long long to uint_str");
    }
    uint_str(const bool& input): num(input ? "1" : "0") {}
    uint_str(const unsigned long long& input): num(std::to_string(input)) {}
    uint_str(const unsigned long& input): num(std::to_string(input)) {}
    uint_str(const unsigned int& input): num(std::to_string(input)) {}
    uint_str(const unsigned short& input): num(std::to_string(input)) {}
    uint_str(const std::string& input){
        num.reserve(input.size());
        for (int i = 0; i < input.size(); i++){
            if (input[i] <= '9' && input[i] >= '0') num += input[i];
        }
        erase_front_zero();
    }
    uint_str(const char* input) : uint_str(std::string(input)){}
    uint_str(const uint_str& copy) = default;
    uint_str(uint_str&& copy) noexcept : num(std::move(copy.num)) {copy.num = "0";}
    uint_str& operator=(const uint_str& copy) = default;
    uint_str& operator=(uint_str&& copy) noexcept {
        if (this != &copy) {
            num = std::move(copy.num);
            copy.num = "0";
        }
        return *this;
    }
    uint_str(const std::vector<unsigned int>& input) {
        num.reserve(input.size());
        bool init_zeroes = true;
        for (size_t i = 0; i < input.size(); i++) {
            if (init_zeroes) {
                if (input[i] != 0) init_zeroes = false;
                else continue;
            }
            if (input[i] <= 9) num.push_back(input[i] + '0');
        }
        if (num.empty()) num = "0";
    }
    size_t size() const noexcept {return num.size();}
    const std::string& operator*() const noexcept {return num;} // Unary star.
    // "Dereferences" it to the underlying std::string.
    friend uint_str operator+(const uint_str& x, const uint_str& y);
    friend uint_str operator-(const uint_str& x, const uint_str& y);
    friend uint_str operator*(const uint_str& x, const uint_str& y);
    friend uint_str operator/(const uint_str& x, const uint_str& y);
    friend uint_str operator%(const uint_str& x, const uint_str& y);
    uint_str& operator+=(const uint_str& y);
    uint_str& operator-=(const uint_str& y);
    uint_str& operator*=(const uint_str& y) {*this = *this * y; return *this;}
    uint_str& operator/=(const uint_str& y) {*this = *this / y; return *this;}
    uint_str& operator%=(const uint_str& y) {*this = *this % y; return *this;}
    uint_str operator++(int) {
        uint_str current = *this;
        *this += 1;
        return current;
    }
    uint_str operator--(int) {
        uint_str current = *this;
        *this -= 1;
        return current;
    }
    uint_str& operator++(){*this += 1; return *this;}
    uint_str& operator--(){*this -= 1; return *this;}
    bool operator!() const {return num.size() == 1 && num[0] == '0';}
    [[nodiscard]] const char& operator[](size_t const i) const {
        return num[i];
    }
    // operator[] is only used for reading, because writing needs to be checked
    void set_index(size_t const i,char const x) {
        if (i >= num.size()) throw std::range_error
        ("Index out of range - in uint_str::read_index(set_index(size_t i,char x))");
        if (x < '0' || x > '9') throw std::invalid_argument
        (R"(x must be a char between '0' and '9' - in uint_str::read_index(set_index(size_t i,char x)))");
        if (i == 0 && x == '0') {num[i] = x; erase_front_zero();}
        else num[i] = x;
    }

    void set_index(size_t const i,int const x) {
        if (i >= num.size()) throw std::range_error
        ("Index out of range - in uint_str::read_index(set_index(size_t i,char x))");
        if (x < 0 || x > 9) throw std::invalid_argument
        (R"(x must be a char between '0' and '9' - in uint_str::read_index(set_index(size_t i,char x)))");
        if (i == 0 && x == 0) {num[i] = x + '0'; erase_front_zero();}
        else num[i] = x + '0';
    }

    // conversion to other classes (yes you have to cast):
    explicit operator unsigned long long() const {return std::stoull(num);}
    explicit operator unsigned long() const {return std::stoul(num);}
    explicit operator unsigned int() const {
        unsigned long value = std::stoul(num);
        if (value > static_cast<unsigned long>(static_cast<unsigned int>(-1)))
            throw std::range_error("uint_str value too large to be converted to unsigned int");
        return value;
    }
    explicit operator unsigned short() const {return std::stoi(num);}
    explicit operator short() const {return std::stoi(num);}
    explicit operator int() const {return std::stoi(num);}
    explicit operator long() const {return std::stol(num);}
    explicit operator long long() const {return std::stoll(num);}
    explicit operator bool() const {return !(num.size() == 1 && num[0] == '0');}
};

inline std::ostream& operator<<(std::ostream& os, const uint_str& number){
    os << *number;
    return os;
}

inline bool operator!=(const uint_str& a, const uint_str& b){
    if (a.size() != b.size()) return true;
    for (size_t i = 0; i < a.size(); i++){
        if (a[i] != b[i]) return true;
    }
    return false;
}

inline bool operator==(const uint_str& a, const uint_str& b){
    return !(a!=b);
}

inline bool operator<(const uint_str& a, const uint_str& b){
    if (a.size() < b.size()) return true;
    if (a.size() > b.size()) return false; // check num of digits first
    for (size_t i = 0; i < a.size(); i++){
        if (a[i] < b[i]) return true; // When checking from left to right, any digit higher or lower..
        if (a[i] > b[i]) return false; // decides whether a<b and succeeding digits do not matter
    }
    return false; // only falls to here if a==b
}

inline bool operator<=(const uint_str& a, const uint_str& b){
    if (a.size() < b.size()) return true;
    if (a.size() > b.size()) return false;
    for (size_t i = 0; i < a.size(); i++){
        if (a[i] < b[i]) return true;
        if (a[i] > b[i]) return false;
    }
    return true;    // everything before is same as operator<()
                    // except final return is switched to true, since it only falls here if equal
}

inline bool operator>(const uint_str& a, const uint_str& b){
    return b < a;
}

inline bool operator>=(const uint_str& a, const uint_str& b){
    return b <= a;
}

inline uint_str operator+(const uint_str& x, const uint_str& y){
    bool this_larger = x.num.size() > y.num.size();
    std::string sum = (this_larger ? x.num : y.num);
    const std::string& added = this_larger ? y.num : x.num;
    
    bool carry = false;
    size_t addex = added.size();
    size_t sumex = sum.size();

    do {
        sumex--;
        addex--;
        sum[sumex] += (added[addex] + carry - '0');
        if (sum[sumex] > '9'){
            sum[sumex] -= 10;
            carry = true;
        }
        else carry = false;
    } while (addex);

    if (!carry) return uint_str(std::move(sum),true);

    sumex--;
    while (sumex < sum.size()) {    // parse this as sumex >= 0, but: size_t is unsigned so x >= 0 always true!
        sum[sumex] += carry;        // so when sumex < 0 it wraps around, making it larger than sum.size()
        if (sum[sumex] > '9'){
            sum[sumex] -= 10;
        }
        else return sum;
        sumex--;
    }
    sum = "1" + sum;
    return uint_str(std::move(sum),true);
}

inline uint_str& uint_str::operator+=(const uint_str& y) {
    if (this->size() < y.size()) {
        *this = *this + y;
        return *this;
    }

    // yes, i copy-pasted the one above but now this is a reference so it saves the copying overhead
    std::string& sum = this->num;
    const std::string& added = y.num;

    bool carry = false;
    size_t addex = added.size();
    size_t sumex = sum.size();

    do {
        sumex--;
        addex--;
        sum[sumex] += (added[addex] + carry - '0');
        if (sum[sumex] > '9'){
            sum[sumex] -= 10;
            carry = true;
        }
        else carry = false;
    } while (addex);

    if (!carry) return *this;

    sumex--;
    while (sumex < sum.size()) {    // parse this as sumex >= 0, but: size_t is unsigned so x >= 0 always true!
        sum[sumex] += carry;        // so when sumex < 0 it wraps around, making it larger than sum.size()
        if (sum[sumex] > '9'){
            sum[sumex] -= 10;
        }
        else return *this;
        sumex--;
    }
    sum = "1" + sum;
    return *this;
}

inline uint_str operator-(const uint_str& x,const uint_str& y){
    if (x.size() < y.size()) throw std::underflow_error
    ("Subtraction resulted in negative number, not supported for uint_str");
    uint_str result = x;

    bool carry = false;
    size_t rdex = result.num.size();
    size_t ydex = y.num.size();

    do{
        rdex--;
        ydex--;
        result.num[rdex] = result.num[rdex] - y.num[ydex] + '0' - carry;
        if (result.num[rdex] < '0'){
            result.num[rdex] += 10;
            carry = true;
        }
        else carry = false;
    } while (ydex);
    rdex--;
    while (rdex < result.num.size()){
        result.num[rdex] -= carry;
        if (result.num[rdex] < '0'){
            result.num[rdex] += 10;
        }
        else {
            result.erase_front_zero();
            return result;
        }
        rdex--;
    }
    if (carry) throw std::underflow_error
    ("Subtraction resulted in negative number, not supported for uint_str");
    result.erase_front_zero();
    return result;
}

inline uint_str& uint_str::operator-=(const uint_str& y) {
    if (this->size() < y.size()) throw std::underflow_error
    ("Subtraction resulted in negative number, not supported for uint_str");
    uint_str& result = *this;
    // same as operator-() but with result as reference
    bool carry = false;
    size_t rdex = result.num.size();
    size_t ydex = y.num.size();

    do{
        rdex--;
        ydex--;
        result.num[rdex] = result.num[rdex] - y.num[ydex] + '0' - carry;
        if (result.num[rdex] < '0'){
            result.num[rdex] += 10;
            carry = true;
        }
        else carry = false;
    } while (ydex);
    rdex--;
    while (rdex < result.num.size()){
        result.num[rdex] -= carry;
        if (result.num[rdex] < '0'){
            result.num[rdex] += 10;
        }
        else {
            result.erase_front_zero();
            return result;
        }
        rdex--;
    }
    if (carry) throw std::underflow_error
    ("Subtraction resulted in negative number, not supported for uint_str");
    result.erase_front_zero();
    return result;
}

inline uint_str operator*(const uint_str& x, const uint_str& y){
    unsigned int xnew[x.num.size()];
    for (size_t i = 0; i < x.num.size(); i++) {
        xnew[i] = x.num[i] - '0';
    }
    std::vector<unsigned int> result(x.num.size() + y.num.size());
    unsigned int carry;
    for (size_t i = 0; i < y.num.size(); i++) {
        carry = 0;
        for (size_t j = 0; j < x.num.size();j++) {
            result[x.num.size() + y.num.size()-1-i-j] += (y.num[y.num.size()-1-i] - '0')*xnew[x.num.size()-1-j] + carry;
            if (result[x.num.size() + y.num.size()-1-i-j] > 9) {
                carry = result[x.num.size() + y.num.size()-1-i-j]/10;
                result[x.num.size() + y.num.size()-1-i-j] %= 10;
            }
            else carry = 0;
        }
        result[y.num.size()-1-i] += carry;
    }
    return result;
}

inline uint_str operator/(const uint_str& x, const uint_str& y) {
    if (y > x) return 0;
    if (y == 0) throw std::invalid_argument("Division by zero");
    unsigned int divisor[y.num.size()];
    for (size_t i = 0; i < y.num.size();i++) {
        divisor[i] = y.num[i] - '0';
    }
    unsigned int dividend[x.num.size()];
    for (size_t i = 0; i < x.num.size();i++) {
        dividend[i] = x.num[i] - '0';
    }
    std::vector<unsigned int> sum(x.num.size());
    std::vector<unsigned int> result;
    result.reserve(x.size());
    unsigned int current_result_digit;
    for (size_t i = 0; i <= x.num.size() - y.num.size();i++) {
        current_result_digit = 0;
        while (true) {
            for (size_t j = 0; j < y.num.size(); j++) {
                sum[i+j] += divisor[j];
                if (sum[i+j] > 9) {
                    for (size_t k = i+j; k > 0 && sum[k] > 9; k--){
                        sum[k] -= 10;
                        sum[k-1] += 1;
                    }
                }
            }
            for (size_t j = 0; j < i + y.num.size(); j++) {
                if (sum[j] < dividend[j]) {
                    break;
                }
                if (sum[j] > dividend[j]) {
                    goto loop_end;
                }
            }
            current_result_digit++;
        }
        loop_end:
        for (size_t j = 0; j < y.num.size(); j++) {
            sum[i+j] -= divisor[j];
            if (sum[i+j] > 9) {
                for (size_t k = i+j; k > 0 && sum[k] > 9; k--){
                    sum[k] += 10;
                    sum[k-1] -= 1;
                }
            }
        }
        result.emplace_back(current_result_digit);
    }
    return result;
}

inline uint_str operator%(const uint_str& x, const uint_str& y) {
    if (y == 0) throw std::invalid_argument("Modulus by zero");
    if (y == 1) return 0;
    if (y == 2) {
        return (x.num[x.num.size()-1] - '0') % 2;
    }
    if (y == 5) {
        return (x.num[x.num.size()-1] - '0') % 5;
    }
    if (y == 3) {
        if (x.num.size() == 1) return x.num[0] % 3;
        uint_str sum;
        for (size_t i = 0; i < x.num.size(); i++) {
            sum += x.num[i];
        }
        sum -= static_cast<uint_str>('0')*static_cast<uint_str>(x.num.size());
        return sum % static_cast<uint_str>(3);
    }
    // below is literally just the division code copied with some modifications
    unsigned int divisor[y.num.size()];
    for (size_t i = 0; i < y.num.size();i++) {
        divisor[i] = y.num[i] - '0';
    }
    unsigned int dividend[x.num.size()];
    for (size_t i = 0; i < x.num.size();i++) {
        dividend[i] = x.num[i] - '0';
    }
    std::vector<unsigned int> sum(x.num.size());
    // std::vector<unsigned int> result;
    // unsigned int current_result_digit;
    // we don't need the result, only the sum
    for (size_t i = 0; i <= x.num.size() - y.num.size();i++) {
        // current_result_digit = 0;
        while (true) {
            for (size_t j = 0; j < y.num.size(); j++) {
                sum[i+j] += divisor[j];
                if (sum[i+j] > 9) {
                    for (size_t k = i+j; k > 0 && sum[k] > 9; k--){
                        sum[k] -= 10;
                        sum[k-1] += 1;
                    }
                }
            }
            for (size_t j = 0; j < i + y.num.size(); j++) {
                if (sum[j] < dividend[j]) {
                    break;
                }
                if (sum[j] > dividend[j]) {
                    goto loop_end;
                }
            }
            // current_result_digit++;
        }
        loop_end:
        for (size_t j = 0; j < y.num.size(); j++) {
            sum[i+j] -= divisor[j];
            if (sum[i+j] > 9) {
                for (size_t k = i+j; k > 0 && sum[k] > 9; k--){
                    sum[k] += 10;
                    sum[k-1] -= 1;
                }
            }
        }
        // result.emplace_back(current_result_digit);
    }
    return x - sum;
}