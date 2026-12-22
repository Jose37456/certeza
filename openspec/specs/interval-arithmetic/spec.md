# interval-arithmetic Specification

## Purpose

Calcular con intervalos que contienen siempre el valor real exacto, como base de todos los resultados garantizados del proyecto.

## Requirements

### Requirement: Inclusión del valor exacto
La suma, la resta, la multiplicación y la división de intervalos SHALL devolver un intervalo que contenga todos los resultados exactos posibles para valores tomados de los operandos.

#### Scenario: Operación con redondeo
- **WHEN** se opera con dos valores cuyo resultado exacto no es representable
- **THEN** el valor exacto queda entre el extremo inferior y el superior

#### Scenario: Operandos con signos mezclados
- **WHEN** se multiplica [-2, 3] por [-5, 4]
- **THEN** el resultado contiene [-15, 12]

#### Scenario: Desbordamiento
- **WHEN** el resultado exacto supera el mayor número representable
- **THEN** el extremo superior es infinito y el inferior sigue siendo una cota válida

### Requirement: Decimales no representables
El sistema SHALL permitir construir, a partir del número representable más cercano a un decimal, un intervalo que contenga ese decimal.

#### Scenario: Decimal 0.1
- **WHEN** se construye el intervalo alrededor de 0.1
- **THEN** el intervalo contiene el valor decimal exacto 0.1

### Requirement: División por cero
La división SHALL dar un error de dominio cuando el divisor contenga el cero.

#### Scenario: Divisor que cruza el cero
- **WHEN** se divide 1 entre [-1, 1]
- **THEN** se produce un error de dominio y no se devuelve ningún intervalo

### Requirement: Intervalos válidos
El sistema MUST rechazar los intervalos con los extremos invertidos o con valores que no sean números.

#### Scenario: Extremos invertidos
- **WHEN** se intenta crear el intervalo [2, 1]
- **THEN** se produce un error de argumento

### Requirement: Impresión segura
El texto de un intervalo SHALL representar un intervalo decimal que contenga al original.

#### Scenario: Extremo con más cifras de las impresas
- **WHEN** se imprime un extremo que no cabe exactamente en las cifras mostradas
- **THEN** el decimal impreso queda en ese extremo o fuera del intervalo, nunca dentro
