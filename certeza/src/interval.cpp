#include "certeza/interval.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <stdexcept>

#if defined(__FAST_MATH__) || defined(_M_FP_FAST)
#error "certeza necesita IEEE 754 estricto: desactiva -ffast-math o /fp:fast"
#endif

namespace certeza {
namespace {

static_assert(std::numeric_limits<double>::is_iec559);

constexpr double inf = std::numeric_limits<double>::infinity();

// Al redondear al mas cercano, el error es como mucho medio ulp, asi que el
// double contiguo siempre queda al otro lado del valor exacto.
double down(double x) { return std::nextafter(x, -inf); }
double up(double x) { return std::nextafter(x, inf); }

// 0*inf e inf/inf dan NaN. En extremos de intervalos, el limite que importa
// es 0; los demas extremos ya cubren el resto de valores.
double nan_to_zero(double x) { return std::isnan(x) ? 0.0 : x; }

Interval hull(double p, double q, double r, double s) {
    p = nan_to_zero(p);
    q = nan_to_zero(q);
    r = nan_to_zero(r);
    s = nan_to_zero(s);
    return {down(std::min({p, q, r, s})), up(std::max({p, q, r, s}))};
}

std::string format(double x) {
    char buffer[40];
    std::snprintf(buffer, sizeof buffer, "%.17g", x);
    return buffer;
}

}  // namespace

Interval::Interval(double exact) : Interval(exact, exact) {}

Interval::Interval(double lo, double hi) : lo_(lo), hi_(hi) {
    // La comparacion negada tambien rechaza NaN.
    if (!(lo <= hi) || lo == inf || hi == -inf) {
        throw std::invalid_argument("intervalo no valido");
    }
}

Interval Interval::around(double nearest) { return {down(nearest), up(nearest)}; }

std::string Interval::to_string() const {
    // Con 17 cifras se puede redondear hacia dentro. Imprimir el double
    // contiguo garantiza que el texto tambien encierra el intervalo.
    const std::string lo = lo_ == 0 ? "0" : format(down(lo_));
    const std::string hi = hi_ == 0 ? "0" : format(up(hi_));
    return "[" + lo + ", " + hi + "]";
}

Interval operator+(const Interval& a, const Interval& b) {
    return {down(a.lo() + b.lo()), up(a.hi() + b.hi())};
}

Interval operator-(const Interval& a, const Interval& b) {
    return {down(a.lo() - b.hi()), up(a.hi() - b.lo())};
}

Interval operator*(const Interval& a, const Interval& b) {
    return hull(a.lo() * b.lo(), a.lo() * b.hi(), a.hi() * b.lo(), a.hi() * b.hi());
}

Interval operator/(const Interval& a, const Interval& b) {
    if (b.contains(0.0)) {
        throw std::domain_error("division por un intervalo que contiene el cero");
    }
    return hull(a.lo() / b.lo(), a.lo() / b.hi(), a.hi() / b.lo(), a.hi() / b.hi());
}

}  // namespace certeza
