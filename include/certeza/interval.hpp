#pragma once

#include <string>

namespace certeza {

// Intervalo cerrado [lo, hi] que contiene con seguridad el valor real.
// Toda operacion redondea hacia fuera: el resultado puede ser mas ancho de lo
// necesario, pero nunca deja fuera el valor exacto.
class Interval {
public:
    // Valor que el double representa exactamente (por ejemplo, 2 o 0.5).
    explicit Interval(double exact);
    Interval(double lo, double hi);

    // Para un decimal ya redondeado al double mas cercano, como 0.1.
    static Interval around(double nearest);

    double lo() const { return lo_; }
    double hi() const { return hi_; }
    bool contains(double x) const { return lo_ <= x && x <= hi_; }

    // Los extremos impresos tambien se redondean hacia fuera.
    std::string to_string() const;

private:
    double lo_;
    double hi_;
};

Interval operator+(const Interval& a, const Interval& b);
Interval operator-(const Interval& a, const Interval& b);
Interval operator*(const Interval& a, const Interval& b);
// Lanza std::domain_error si b contiene el cero.
Interval operator/(const Interval& a, const Interval& b);

}  // namespace certeza
