#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>
#include <cmath>

class Fraction {
private:
    int num_;  // числитель
    int den_;  // знаменатель

    // НОД
    static int gcd(int a, int b)
    {
        while (b != 0) {
            int t = b;
            b = a % b;
            a = t;
        }
        return a;
    }

    void normalize()
    {
        if (den_ < 0) {
            num_ = -num_;
            den_ = -den_;
        }
        int g = gcd(std::abs(num_), den_);
        num_ /= g;
        den_ /= g;
    }

public:
    Fraction(int num = 0, int den = 1) : num_(num), den_(den)
    {
        if (den_ == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        normalize();
    }

    std::string dump() const {
        return std::to_string(num_) + "/" + std::to_string(den_);
    }

    // Операторы сравнения
    friend bool operator==(const Fraction& lhs, const Fraction& rhs)
    {
        return lhs.num_ * rhs.den_ == rhs.num_ * lhs.den_;
    }
    friend bool operator!=(const Fraction& lhs, const Fraction& rhs)
    {
        return !(lhs == rhs);
    }
    friend bool operator<(const Fraction& lhs, const Fraction& rhs)
    {
        return lhs.num_ * rhs.den_ < rhs.num_ * lhs.den_;
    }
    friend bool operator>(const Fraction& lhs, const Fraction& rhs)
    {
        return rhs < lhs;
    }
    friend bool operator<=(const Fraction& lhs, const Fraction& rhs)
    {
        return !(rhs < lhs);
    }
    friend bool operator>=(const Fraction& lhs, const Fraction& rhs)
    {
        return !(lhs < rhs);
    }

    // Арифметические операторы
    friend Fraction operator+(const Fraction& lhs, const Fraction& rhs)
    {
        return Fraction(lhs.num_ * rhs.den_ + rhs.num_ * lhs.den_, lhs.den_ * rhs.den_);
    }
    friend Fraction operator-(const Fraction& lhs, const Fraction& rhs)
    {
        return Fraction(lhs.num_ * rhs.den_ - rhs.num_ * lhs.den_, lhs.den_ * rhs.den_);
    }
    friend Fraction operator*(const Fraction& lhs, const Fraction& rhs)
    {
        return Fraction(lhs.num_ * rhs.num_, lhs.den_ * rhs.den_);
    }
    friend Fraction operator/(const Fraction& lhs, const Fraction& rhs)
    {
        if (rhs.num_ == 0) {
            throw std::domain_error("Division by zero");
        }
        return Fraction(lhs.num_ * rhs.den_, lhs.den_ * rhs.num_);
    }

    // Унарный минус
    Fraction operator-() const
    {
        return Fraction(-num_, den_);
    }

    // Инкремент/декремент
    Fraction& operator++()
    {
        num_ += den_;
        normalize();
        return *this;
    }
    Fraction operator++(int)
    {
        Fraction old = *this;
        ++(*this);
        return old;
    }
    Fraction& operator--()
    {
        num_ -= den_;
        normalize();
        return *this;
    }
    Fraction operator--(int)
    {
        Fraction old = *this;
        --(*this);
        return old;
    }
};
//------------------------------------------------------------------------------
// Юнит-тесты
int main() {
    // Тест 1: Конструктор и dump
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert(f1.dump() == "3/4");
        assert(f2.dump() == "4/5");
    }

    // Тест 2: Неравенство
    {
        Fraction f1(4, 3);
        Fraction f2(6, 11);
        assert(!(f1 == f2));
        assert(f1 != f2);
        assert(!(f1 < f2));
        assert(f1 > f2);
        assert(!(f1 <= f2));
        assert(f1 >= f2);
    }

    // Тест 3: Равенство (сокращённые дроби)
    {
        Fraction f1(4, 3);
        Fraction f2(8, 6);
        assert(f1 == f2);
        assert(!(f1 != f2));
        assert(!(f1 < f2));
        assert(!(f1 > f2));
        assert(f1 <= f2);
        assert(f1 >= f2);
    }

    // Тест 4: Сценарий с арифметикой
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert((f1 + f2).dump() == "31/20");
        assert((f1 - f2).dump() == "-1/20");
        assert((f1 * f2).dump() == "3/5");
        assert((f1 / f2).dump() == "15/16");
        assert((++f1 * f2).dump() == "7/5");
        assert(f1.dump() == "7/4");
        assert((f1-- * f2).dump() == "7/5");
        assert(f1.dump() == "3/4");
    }

    // Тест 5: Унарный минус
    {
        Fraction f1(2, 3);
        Fraction f2(-2, 3);
        assert((-f1).dump() == "-2/3");
        assert((-f2).dump() == "2/3");
        assert((-f1) == f2);
    }

    // Тест 6: Сокращение
    {
        Fraction f1(4, 8);
        Fraction f2(2, 4);
        Fraction f3(1, 2);
        assert(f1.dump() == "1/2");
        assert(f2.dump() == "1/2");
        assert(f3.dump() == "1/2");
        assert(f1 == f2);
        assert(f2 == f3);
    }

    // Тест 7: Отрицательные дроби
    {
        Fraction f1(-3, 4);
        Fraction f2(3, -4);
        Fraction f3(-3, -4);
        assert(f1.dump() == "-3/4");
        assert(f2.dump() == "-3/4");
        assert(f3.dump() == "3/4");
        assert(f1 == f2);
        assert(f1 != f3);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
//------------------------------------------------------------------------------
