# certeza

Laboratorio de matemáticas en C++20 con resultados garantizados. En vez de un
número que puede estar mal, calcula un intervalo que contiene con seguridad el
valor real. Funciona sin internet y sin librerías externas.

## Por qué

Los ordenadores redondean los decimales y no avisan cuando el error crece. En la
expresión de Rump, `double` da un resultado disparatado; `certeza` muestra que
ese resultado no es fiable.

## Compilar y probar

Necesitas CMake 3.20 o posterior y un compilador de C++20.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

El programa queda en `build/certeza` (Linux y macOS) o en
`build\Release\certeza.exe` (Visual Studio). Por ahora ejecuta una demostración.

## Hoja de ruta

- [ ] **1. Calculadora garantizada**
  - [x] Intervalos con `double`: suma, resta, multiplicación y división
  - [ ] Leer y evaluar expresiones (`add-expression-parser`, ya especificado)
  - [ ] Precisión arbitraria y recálculo automático con más cifras
  - [ ] Raíces, senos y logaritmos
- [ ] **2. Ecuaciones:** todas las soluciones de un intervalo
- [ ] **3. Gráficas fiables**
- [ ] **4. Integrales y optimización**
- [ ] **5. Ecuaciones diferenciales**
- [ ] **6. Certificados** comprobables por un verificador independiente

## Desarrollo con OpenSpec

`openspec/specs/` describe lo que el programa ya hace y `openspec/changes/`, los
cambios pendientes. Con Node.js 22.20 o posterior:

```sh
npm install -g @fission-ai/openspec
openspec list
openspec show add-expression-parser
```

En Claude Code, el ciclo de cada cambio es:

1. `/openspec-propose "idea"`: crea la propuesta, la especificación y las tareas.
2. `/openspec-apply-change`: implementa las tareas.
3. `/openspec-archive-change`: incorpora la especificación y archiva el cambio.

## Licencia

Copyright (C) 2026 Jose37456

Licencia dual: gratuita bajo [AGPL-3.0](LICENSE.txt), solo en su versión 3, o de
pago para usarlo en software privado sin las obligaciones de la AGPL. Consulta
[COMMERCIAL.md](COMMERCIAL.md).
