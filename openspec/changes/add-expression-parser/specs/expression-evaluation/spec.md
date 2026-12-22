# Spec Delta

## Purpose

Permitir que el usuario escriba una expresión aritmética y obtenga un intervalo que contiene con seguridad su valor exacto.

## ADDED Requirements

### Requirement: Evaluación garantizada
El sistema SHALL evaluar la expresión escrita y mostrar el resultado con `double` y un intervalo que contenga el valor exacto, interpretando cada número como el decimal que escribió el usuario.

#### Scenario: Suma de decimales
- **WHEN** el usuario evalúa `0.1 + 0.2`
- **THEN** el intervalo mostrado contiene exactamente 0.3

#### Scenario: Expresión de Rump
- **WHEN** el usuario evalúa la expresión de Rump con a = 77617 y b = 33096
- **THEN** el intervalo mostrado contiene -0.8273960599

### Requirement: Precedencia de operadores
El sistema SHALL aplicar, de mayor a menor prioridad, paréntesis, potencia, signo negativo, multiplicación y división, y suma y resta. La potencia SHALL asociar por la derecha y los demás operadores binarios, por la izquierda.

#### Scenario: Signo y potencia
- **WHEN** el usuario evalúa `-2^2`
- **THEN** el intervalo contiene -4 y no contiene 4

#### Scenario: Resta encadenada
- **WHEN** el usuario evalúa `10 - 3 - 2`
- **THEN** el intervalo contiene 5 y no contiene 9

#### Scenario: Potencia encadenada
- **WHEN** el usuario evalúa `2^3^2`
- **THEN** el intervalo contiene 512 y no contiene 64

### Requirement: Exponentes admitidos
El sistema SHALL admitir como exponente un entero literal entre 0 y 1024, o una potencia de enteros literales cuyo valor esté en ese rango, y MUST rechazar cualquier otro.

#### Scenario: Exponente cero
- **WHEN** el usuario evalúa `5^0`
- **THEN** el intervalo contiene 1

#### Scenario: Exponente decimal
- **WHEN** el usuario evalúa `2^0.5`
- **THEN** el programa indica que el exponente no está admitido

### Requirement: Errores comprensibles
Ante una expresión que no se pueda evaluar, el sistema SHALL escribir un mensaje en la salida de error, terminar con un código distinto de cero y no mostrar ningún resultado.

#### Scenario: Paréntesis sin cerrar
- **WHEN** el usuario evalúa `(1 + 2`
- **THEN** el mensaje indica la posición en la que falta el paréntesis

#### Scenario: División por cero
- **WHEN** el usuario evalúa `1 / (2 - 2)`
- **THEN** el mensaje indica que el divisor puede ser cero

#### Scenario: Anidamiento excesivo
- **WHEN** la expresión anida más de 256 niveles
- **THEN** el programa muestra un error y no se bloquea

### Requirement: Demostración sin argumentos
El sistema SHALL mostrar la demostración cuando se ejecute sin argumentos.

#### Scenario: Sin argumentos
- **WHEN** el usuario ejecuta el programa sin argumentos
- **THEN** se muestran los ejemplos de `0.1 + 0.2` y de Rump
