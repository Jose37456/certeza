#include "certeza/interval.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>

using certeza::Interval;

namespace {

int failures = 0;

void check(bool ok, const char* what, int line) {
    if (!ok) {
        ++failures;
        std::printf("FALLO linea %d: %s\n", line, what);
    }
}
#define CHECK(cond) check((cond), #cond, __LINE__)

template <class Error, class F>
bool throws(F f) {
    try {
        f();
    } catch (const Error&) {
        return true;
    }
    return false;
}

const double inf = std::numeric_limits<double>::infinity();

// Los extremos son contiguos a p, asi que lo-p y hi-p son exactos y se pueden
// comparar con el error e, tambien exacto: el valor real es p+e.
bool encloses(const Interval& i, double p, double e) {
    return i.lo() - p <= e && e <= i.hi() - p;
}

void random_operations_enclose_exact_value() {
    std::mt19937_64 rng(12345);
    std::uniform_real_distribution<double> mantissa(-1.0, 1.0);
    std::uniform_int_distribution<int> exponent(-60, 60);
    const auto next = [&] { return std::ldexp(mantissa(rng), exponent(rng)); };

    int bad = 0;
    for (int n = 0; n < 200000; ++n) {
        const double x = next();
        const double y = next();
        if (x == 0 || y == 0) continue;
        const Interval ix(x), iy(y);

        // TwoSum de Knuth: s + e == x + y exactamente.
        const double s = x + y;
        const double t = s - x;
        const double e = (x - (s - t)) + (y - t);
        bad += !encloses(ix + iy, s, e);

        const double p = x * y;
        bad += !encloses(ix * iy, p, std::fma(x, y, -p));

        // q es cota inferior de x/y si q*|y| <= x*signo(y).
        const Interval q = ix / iy;
        const double d = std::fabs(y);
        const double m = std::copysign(1.0, y) * x;
        bad += !(std::fma(q.lo(), d, -m) <= 0 && std::fma(q.hi(), d, -m) >= 0);
    }
    CHECK(bad == 0);
}

void signs() {
    const Interval p = Interval(-2, 3) * Interval(-5, 4);
    CHECK(p.contains(-15) && p.contains(12));
    CHECK(p.lo() > -15.1 && p.hi() < 12.1);
    const Interval d = Interval(1, 2) - Interval(3, 5);
    CHECK(d.contains(-4) && d.contains(-1));
    const Interval q = Interval(-1, 2) / Interval(-4, -2);
    CHECK(q.contains(-1) && q.contains(0.5));
}

void invalid_input() {
    CHECK(throws<std::domain_error>([] { (void)(Interval(1) / Interval(-1, 1)); }));
    CHECK(throws<std::domain_error>([] { (void)(Interval(1) / Interval(0)); }));
    CHECK(throws<std::invalid_argument>([] { Interval(2, 1); }));
    CHECK(throws<std::invalid_argument>([] { Interval(std::nan("")); }));
}

void overflow_stays_enclosed() {
    const double max = std::numeric_limits<double>::max();
    const Interval big = Interval(max) * Interval(2);
    CHECK(big.lo() <= max && big.hi() == inf);
    const Interval zero = Interval(0) * big;
    CHECK(zero.contains(0));
}

void printed_bounds_enclose() {
    std::mt19937_64 rng(777);
    std::uniform_real_distribution<double> value(-10.0, 10.0);
    int bad = 0;
    for (int n = 0; n < 20000; ++n) {
        const double x = value(rng);
        const std::string text = Interval(x).to_string();
        const double lo = std::strtod(text.c_str() + 1, nullptr);
        const double hi = std::strtod(text.c_str() + text.find(',') + 1, nullptr);
        bad += !(lo < x && x < hi);
    }
    CHECK(bad == 0);
}

}  // namespace

int main() {
    random_operations_enclose_exact_value();
    signs();
    invalid_input();
    overflow_stays_enclosed();
    printed_bounds_enclose();
    if (failures == 0) std::puts("Todas las pruebas correctas");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
