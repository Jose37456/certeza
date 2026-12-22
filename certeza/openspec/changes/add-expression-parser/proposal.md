# Proposal

## Why

El programa solo ejecuta una demostración fija. Para que sea una calculadora, el usuario tiene que poder escribir su propia expresión y ver el resultado garantizado junto al de `double`.

## What Changes

- El programa acepta una expresión como argumento: `certeza "0.1 + 0.2"`.
- Admite números decimales, `+`, `-`, `*`, `/`, `^` con exponente entero no negativo, signo negativo y paréntesis.
- Muestra el resultado con `double` y el intervalo garantizado.
- Señala la posición de los errores de sintaxis.
- Sin argumentos, mantiene la demostración actual.

Quedan fuera las variables, las funciones como `sqrt` o `sin` y la precisión arbitraria.

## Capabilities

### New Capabilities
- `expression-evaluation`: leer una expresión aritmética y evaluarla con resultado garantizado.

### Modified Capabilities

Ninguna.

## Impact

Módulos nuevos para leer y evaluar expresiones, cambios en `src/main.cpp` y pruebas nuevas. Sin dependencias externas.
