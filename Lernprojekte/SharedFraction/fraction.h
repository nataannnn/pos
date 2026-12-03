/*
 * Fraction - eine kleine Bibliothek fuer Bruchrechnung
 * Uebungs-PA 5BHIF
 *
 * Ein Bruch wird immer gekuerzt gespeichert, der Nenner ist immer positiv.
 *   Fraction f("6/8");      // -> 3/4
 *   Fraction g(1, 2);       // -> 1/2
 *   Fraction r = f.add(g);  // -> 5/4
 *   r.toString();           // -> "5/4"
 */

#ifndef FRACTION_H
#define FRACTION_H

#include <string>
#include <ostream>
#include "SharedFraction_global.h"

class SHAREDFRACTION_EXPORT Fraction {
public:
    /**
     * Erzeugt den Bruch numerator/denominator (wird automatisch gekuerzt).
     * @throws std::invalid_argument wenn denominator == 0
     */
    Fraction(long long numerator = 0, long long denominator = 1);

    /**
     * Erzeugt einen Bruch aus einem Text, z.B. "3/4", "-5/6" oder "7".
     * @throws std::invalid_argument bei ungueltigem Text oder Nenner 0
     */
    Fraction(const std::string &text);

    /** Grundrechnungsarten - das Ergebnis ist ein neuer, gekuerzter Bruch */
    Fraction add(const Fraction &other) const;
    Fraction subtract(const Fraction &other) const;
    Fraction multiply(const Fraction &other) const;
    /** @throws std::invalid_argument bei Division durch 0 */
    Fraction divide(const Fraction &other) const;

    long long numerator() const;
    long long denominator() const;

    /** Wert als Kommazahl, z.B. 3/4 -> 0.75 */
    double toDouble() const;

    /** Text, z.B. "3/4" oder "2" (wenn der Nenner 1 ist) */
    std::string toString() const;

    /** true, wenn beide Brueche denselben Wert haben */
    bool equals(const Fraction &other) const;

    // Operatoren
    friend Fraction operator+(const Fraction &a, const Fraction &b);
    friend Fraction operator-(const Fraction &a, const Fraction &b);
    friend Fraction operator*(const Fraction &a, const Fraction &b);
    friend Fraction operator/(const Fraction &a, const Fraction &b);
    friend bool operator==(const Fraction &a, const Fraction &b);
    friend std::ostream &operator<<(std::ostream &os, const Fraction &f);

private:
    long long m_num;
    long long m_den;

    void normalize();
    static long long gcd(long long a, long long b);
};

#endif // FRACTION_H
