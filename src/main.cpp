#include "certeza/interval.hpp"

#include <cstdio>

using certeza::Interval;

namespace {

// Expresion de Rump: valida para double y para Interval.
template <class T>
T rump(T a, T b) {
    const T a2 = a * a;
    const T b2 = b * b;
    const T b4 = b2 * b2;
    const T b6 = b4 * b2;
    const T b8 = b4 * b4;
    return T(333.75) * b6 + a2 * (T(11) * a2 * b2 - b6 - T(121) * b4 - T(2)) +
           T(5.5) * b8 + a / (T(2) * b);
}

}  // namespace

int main() {
    std::puts("certeza 0.1.0 - demostracion\n");

    std::puts("0.1 + 0.2");
    std::printf("  double:    %.17g\n", 0.1 + 0.2);
    const Interval sum = Interval::around(0.1) + Interval::around(0.2);
    std::printf("  intervalo: %s\n\n", sum.to_string().c_str());

    std::puts("Expresion de Rump (valor real: -0.8273960599...)");
    std::printf("  double:    %.17g\n", rump(77617.0, 33096.0));
    const Interval r = rump(Interval(77617.0), Interval(33096.0));
    std::printf("  intervalo: %s\n", r.to_string().c_str());
    std::puts("  El intervalo es enorme: avisa de que double no basta aqui.");
}
