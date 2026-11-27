# Ejercicios P1 — Programación Orientada a Objetos (C++)

Cinco ejercicios cortos en C++17: desde tipos primitivos y sentencias de control hasta clases
y objetos que interactúan entre sí.

| Carpeta | Ejercicio |
|---|---|
| `ej1_calculadora` | Calculadora de consola con validación de división entre cero |
| `ej2_clasificador` | Clasificador de calificaciones (NA, S, B, MB, E) con if/else |
| `ej3_cadenas` | Procesador de cadenas: palabras, vocales y frase invertida |
| `ej4_estudiante` | Clase `Estudiante` con atributos privados y métodos |
| `ej5_grupo` | Clase `Grupo` con un arreglo de objetos `Estudiante` y promedio general |

## Escala de calificaciones (ejercicio 2)

| Nivel | Rango |
|---|---|
| NA — No Acreditado | 0 – 69 |
| S — Suficiente | 70 – 79 |
| B — Bien | 80 – 89 |
| MB — Muy Bien | 90 – 94 |
| E — Excelente | 95 – 100 |

## Compilar y ejecutar

Requiere Visual Studio 2022 o posterior con la carga de trabajo **Desarrollo para el escritorio con C++**.

```
compilar.bat
cd ej1_calculadora
ej1_calculadora.exe
```

También se puede compilar cada ejercicio a mano desde una *Developer Command Prompt for VS*, por ejemplo:

```
cl /std:c++17 /EHsc /utf-8 main.cpp Estudiante.cpp Grupo.cpp
```
