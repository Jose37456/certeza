# Design

## Context

Ya existe `Interval` con las cuatro operaciones. Para la motivación, ver proposal.md. Más adelante, la misma expresión se evaluará varias veces con precisión creciente.

## Goals / Non-Goals

**Goals:**
- Separar la lectura de la evaluación para poder repetir el cálculo con otro tipo numérico.
- Conservar cada número tal como se escribió.

**Non-Goals:**
- Simplificar expresiones o reducir la anchura de los intervalos.

## Decisions

- **Parser descendente recursivo escrito a mano.** La gramática es pequeña y así se controlan los mensajes de error. Un generador de parsers añadiría una dependencia.
- **Árbol de expresión en vez de evaluar al leer.** Evaluar directamente es más corto, pero obligaría a releer el texto en cada recálculo y no serviría para los certificados.
- **Los números se guardan como texto.** Convertirlos a `double` en el parser perdería el decimal original, necesario para la precisión arbitraria.
- **Conversión con `std::from_chars` y `Interval::around`.** `from_chars` redondea al más cercano y no depende del idioma del sistema; ensanchar un paso a cada lado incluye el decimal exacto. Los enteros de hasta 2^53 se representan sin ensanchar. Un número fuera del rango de `double` da error.
- **Potencia por multiplicaciones sucesivas de `Interval`.** Cada producto conserva la inclusión, así que el resultado también. Si la base contiene el cero y el exponente es par, el extremo inferior se recorta a 0: es correcto porque una potencia par nunca es negativa. `x^0` vale 1, también para x = 0.
- **Límite de 256 niveles**, comprobado en el parser, para que una entrada hostil no agote la pila.

## Risks / Trade-offs

- [Intervalos muy anchos, como en Rump] → Es correcto y esperado; lo resolverá la precisión arbitraria.
- [`x - x` no da exactamente 0] → Limitación conocida de los intervalos; el resultado sigue siendo válido.
