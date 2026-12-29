#include <vector>
#include <iostream>
#include <typeinfo>
#include <cstdlib>
#include <cmath>

#pragma GCC diagnostic ignored "-Wdiv-by-zero"
#define ERROR(text) do {std::cout << "Error: " << text << std::endl; int crash = 1/0;} while (0);
#define CHECK_DIM(x,y) if (x.get_dim() != y.get_dim()) {std::cout << "Error: Dimensions not equal!" << x << y << std::endl; int crash = 1/0;}

template<typename T>using Array = std::vector<T>;

// Vector implementations for all number types
// Calculations only work if number type in vectors are the same

template<typename T> class Vector{
    Array<T> member;
public:
    Vector(const Array<T> init) : member{init} {
        if (get_dim() == 0) ERROR("Cannot have 0 dimensions!")
    }
    Vector(const T init,const unsigned int dim) {
        if (dim == 0) ERROR("Cannot have 0 dimensions!")
        for (int i = 0; i < dim; i++) {
            member.push_back(init);
        }
    }
    Vector(const int dim){
        if (dim <= 0) ERROR("Cannot have 0 or negative dimensions!")
        for (int i = 0; i < dim; i++) {
            member.push_back(static_cast<T>(0));
        }
    }
    Vector(const unsigned int dim):Vector(static_cast<int>(dim)){}
    Vector(const Vector&copy): member{copy.member}{}
    template<typename U>Vector(const Vector<U>& copy){
        for (int i = 0; i < copy.get_dim(); i++){
            member.push_back(static_cast<T>(copy[i]));
        }
    }
    Vector(std::initializer_list<T> lst){
        for (const T* i = lst.begin(); i != lst.end(); i++) {
            member.push_back(*i);
        }
    }
    ~Vector(){}
    int get_dim() const {return member.size();}
    const T& operator[](const unsigned int n) const {
        return member[n];
    }
    T& operator[](const unsigned int n){
        return member[n];
    }
    const Vector& operator=(const Vector &copy){
        member = copy.member;
        return *this;
    }
    const Vector& operator+=(Vector b){
        *this = *this + b;
        return *this;
    }
    const Vector& operator-=(Vector b){
        *this = *this - b;
        return *this;
    }
    const Vector& operator*=(Vector b){
        *this = *this * b;
        return *this;
    }
    const Vector& operator*=(T b){
        *this = b*(*this);
        return *this;
    }
    const Vector& operator/=(T b){
        *this = *this/b;
        return *this;
    }
    Vector& operator++(){
        Vector temp(static_cast<T>(1),get_dim());
        *this += temp;
        return *this;
    }
    Vector operator++(int){
        Vector copy = *this;
        Vector temp(static_cast<T>(1),get_dim());
        *this += temp;
        return copy;
    }
    Vector& operator--(){
        Vector temp(static_cast<T>(1),get_dim());
        *this -= temp;
        return *this;
    }
    Vector operator--(int){
        Vector copy = *this;
        Vector temp(static_cast<T>(1),get_dim());
        *this -= temp;
        return copy;
    }
    const Vector operator-() const {
        Vector<T> result(get_dim());
        result -= *this;
        return result;
    }
    T& i() {return member[0];}
    const T& i() const {return member[0];}
    T& j() {return member[1];}
    const T& j() const {return member[1];}
    T& k() {return member[2];}
    const T& k() const {return member[2];}
    T get_length_squared() const {
        T length = 0;
        for (int i = 0; i < get_dim(); i++){
            length += member[i]*member[i];
        }
        return length;
    }
    bool operator!() const {
        for (int i = 0; i < get_dim(); i++){
            if (member[i] != 0) return false;
        }
        return true;
    }
    // Length
    T operator~() const {
        using std::sqrt;
        return sqrt(get_length_squared());
    }
};

template<typename T>Vector<T> operator+(const Vector<T>& x,const Vector<T>& y){
    CHECK_DIM(x,y)
    Vector result = x;
    for (int i = 0; i < x.get_dim(); i++){
        result[i] += y[i];
    }
    return result;
}

template<typename T>Vector<T> operator-(const Vector<T>& x,const Vector<T>& y){
    CHECK_DIM(x,y)
    Vector result = x;
    for (int i = 0; i < x.get_dim(); i++){
        result[i] -= y[i];
    }
    return result;
}

template<typename T>std::ostream& operator<<(std::ostream& os, const Vector<T>& vec){
    os << "(";
    os << vec[0];
    for (int i = 1; i < vec.get_dim(); i++){
        os << ",";
        os << vec[i];
    }
    os << ")<" << typeid(vec[0]).name() << ">";
    return os;
}

// Dot product
template<typename T>T operator,(const Vector<T>& x,const Vector<T>& y){
    CHECK_DIM(x,y)
    T product = 0;
    for (int i = 0; i < x.get_dim(); i++){
        product += x[i] * y[i];
    }
    return product;
}

// Cross product
template<typename T>Vector<T> operator*(const Vector<T>& x, const Vector<T>& y){
    if (x.get_dim() != 3 || y.get_dim() != 3) ERROR("Unique cross product only exists for dimension 3")
    Vector<T> product(3);
    product.i() = x.j()*y.k() - y.j()*x.k();
    product.j() = x.k()*y.i() - x.i()*y.k();
    product.k() = x.i()*y.j() - y.i()*x.j();
    return product;
}

// Scalar multiplication & division
template<typename T> Vector<T> operator*(const T& sca,const Vector<T>& vec){
    Vector product = vec;
    for (int i = 0; i < vec.get_dim(); i++){
        product[i] *= sca;
    }
    return product;
}

template<typename T> Vector<T> operator*(const Vector<T>& vec,const T& sca){
    return sca*vec;
}

// Scalar division
template<typename T> Vector<T> operator/(const Vector<T>& vec,const T& sca){
    Vector product = vec;
    for (int i = 0; i < vec.get_dim(); i++){
        product[i] /= sca;
    }
    return product;
}

// Inequality and equality
template<typename T>bool operator!=(const Vector<T>& x,const Vector<T>& y){
    CHECK_DIM(x,y)
    for (int i = 0; i < x.get_dim(); i++){
        if (x[i] != y[i]) return true;
    }
    return false;
}

template<typename T>bool operator==(const Vector<T>& x, const Vector<T>& y){
    CHECK_DIM(x,y)
    return !(x!=y);
}

// Scalar projection
template<typename T>T operator>(const Vector<T>& a,const Vector<T>& b){
    CHECK_DIM(a,b)
    return (a,b)/(~b);
}

// Vector projection
template<typename T>Vector<T> operator>>(const Vector<T>& a,const Vector<T>& b){
    CHECK_DIM(a,b)
    return ((a,b)*b)/b.get_length_squared();
}

// Gram-Schmidt process
// Modifies the original vectors
template<typename T>void gram_schmidt(Array<Vector<T>*> &set){
    for (int i = 0; i < set.size(); i++){
        for (int j = i-1; j >= 0; j--){
            *set[i] -= (*set[i] >> *set[j]);
        }
    }
}
template<typename T>void gram_schmidt(Array<Vector<T>> &set){
    for (int i = 0; i < set.size(); i++){
        for (int j = i-1; j >= 0; j--){
            set[i] -= (set[i] >> set[j]);
        }
    }
}

int main() {
    Vector<int> a({1,2,3});
    std::cout << a << std::endl;
    Array<Vector<double>> set = {{1,3,5},{9,3,2},{5,0,4}};
    std::cout << set[0] << set[1] << set[2] << std::endl;
    gram_schmidt(set);
    std::cout << set[0] << set[1] << set[2] << std::endl;
    std::cout << (set[0],set[1]) << (set[1],set[2]) << (set[0],set[2]) << std::endl;
    return 0;
}