#include "fraction.h"

#include <stdexcept>
#include <cstdlib>
#include <cctype>

Fraction::Fraction(long long numerator, long long denominator)
    : m_num(numerator), m_den(denominator)
{
    if (m_den == 0)
        throw std::invalid_argument("Nenner darf nicht 0 sein");
    normalize();
}

static long long parseInteger(const std::string &s)
{
    if (s.empty())
        throw std::invalid_argument("Leere Zahl");
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+') {
        if (s.size() == 1)
            throw std::invalid_argument("Ungueltige Zahl: " + s);
        i = 1;
    }
    for (; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i])))
            throw std::invalid_argument("Ungueltige Zahl: " + s);
    }
    return std::stoll(s);
}

Fraction::Fraction(const std::string &text)
{
    size_t pos = text.find('/');
    if (pos == std::string::npos) {
        m_num = parseInteger(text);
        m_den = 1;
    } else {
        m_num = parseInteger(text.substr(0, pos));
        m_den = parseInteger(text.substr(pos + 1));
    }
    if (m_den == 0)
        throw std::invalid_argument("Nenner darf nicht 0 sein");
    normalize();
}

Fraction Fraction::add(const Fraction &o) const
{
    return Fraction(m_num * o.m_den + o.m_num * m_den, m_den * o.m_den);
}

Fraction Fraction::subtract(const Fraction &o) const
{
    return Fraction(m_num * o.m_den - o.m_num * m_den, m_den * o.m_den);
}

Fraction Fraction::multiply(const Fraction &o) const
{
    return Fraction(m_num * o.m_num, m_den * o.m_den);
}

Fraction Fraction::divide(const Fraction &o) const
{
    if (o.m_num == 0)
        throw std::invalid_argument("Division durch 0");
    return Fraction(m_num * o.m_den, m_den * o.m_num);
}

long long Fraction::numerator() const   { return m_num; }
long long Fraction::denominator() const { return m_den; }

double Fraction::toDouble() const
{
    return static_cast<double>(m_num) / static_cast<double>(m_den);
}

std::string Fraction::toString() const
{
    if (m_den == 1)
        return std::to_string(m_num);
    return std::to_string(m_num) + "/" + std::to_string(m_den);
}

bool Fraction::equals(const Fraction &o) const
{
    return m_num == o.m_num && m_den == o.m_den;
}

void Fraction::normalize()
{
    if (m_den < 0) {
        m_num = -m_num;
        m_den = -m_den;
    }
    long long g = gcd(m_num < 0 ? -m_num : m_num, m_den);
    if (g > 1) {
        m_num /= g;
        m_den /= g;
    }
}

long long Fraction::gcd(long long a, long long b)
{
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a == 0 ? 1 : a;
}

Fraction operator+(const Fraction &a, const Fraction &b) { return a.add(b); }
Fraction operator-(const Fraction &a, const Fraction &b) { return a.subtract(b); }
Fraction operator*(const Fraction &a, const Fraction &b) { return a.multiply(b); }
Fraction operator/(const Fraction &a, const Fraction &b) { return a.divide(b); }
bool operator==(const Fraction &a, const Fraction &b)    { return a.equals(b); }

std::ostream &operator<<(std::ostream &os, const Fraction &f)
{
    return os << f.toString();
}
