# Tasks

## 1. Lectura de expresiones

- [ ] 1.1 Crear el árbol de expresión y el parser con la precedencia de la especificación; verificar con pruebas de `-2^2`, `10 - 3 - 2` y `2^3^2`
- [ ] 1.2 Añadir errores con posición y el límite de 256 niveles; verificar con pruebas de paréntesis sin cerrar, texto sobrante, expresión vacía y anidamiento excesivo

## 2. Evaluación

- [ ] 2.1 Convertir números a intervalos; verificar que los decimales quedan incluidos, que los enteros pequeños son exactos y que un número fuera de rango da error
- [ ] 2.2 Añadir la potencia entera a `Interval`; verificar contra valores exactos con bases negativas, bases que contienen el cero y exponente 0
- [ ] 2.3 Evaluar el árbol con `double` y con `Interval`; verificar con `0.1 + 0.2`, Rump y la división por cero

## 3. Programa

- [ ] 3.1 Aceptar la expresión como argumento, con errores por la salida de error y código distinto de cero; verificar con pruebas de CTest que ejecuten el programa, también sin argumentos
- [ ] 3.2 Documentar el uso en `README.md`; verificar que los ejemplos funcionan tal como están escritos

## 4. Integración

- [ ] 4.1 Verificar que `ctest` pasa en Linux y Windows en la CI y que `openspec validate --all --strict` no da errores
