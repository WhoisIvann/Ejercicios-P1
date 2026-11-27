// Ejercicio 2 - Clasificador con sentencias de control
// Recibe una calificación de 0 a 100 y muestra su nivel con if / else if:
//   NA  (No Acreditado)  0 - 69
//   S   (Suficiente)    70 - 79
//   B   (Bien)          80 - 89
//   MB  (Muy Bien)      90 - 94
//   E   (Excelente)     95 - 100
// Si tu institución usa otros rangos, solo hay que cambiar las constantes.

#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
#define NOMINMAX  // evita que windows.h defina las macros min y max
#include <windows.h>
#endif

const int MINIMO_S = 70;
const int MINIMO_B = 80;
const int MINIMO_MB = 90;
const int MINIMO_E = 95;

std::string clasificar(int calificacion) {
    if (calificacion >= MINIMO_E) {
        return "E (Excelente)";
    } else if (calificacion >= MINIMO_MB) {
        return "MB (Muy Bien)";
    } else if (calificacion >= MINIMO_B) {
        return "B (Bien)";
    } else if (calificacion >= MINIMO_S) {
        return "S (Suficiente)";
    } else {
        return "NA (No Acreditado)";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "=== Clasificador de calificaciones ===\n"
              << "Escribe -1 para terminar.\n\n";

    int calificacion;
    while (true) {
        std::cout << "Calificación (0-100): ";
        if (!(std::cin >> calificacion)) {
            if (std::cin.eof()) break;
            std::cout << "  Debe ser un número entero.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (calificacion == -1) break;

        if (calificacion < 0 || calificacion > 100) {
            std::cout << "  Fuera de rango: debe estar entre 0 y 100.\n";
        } else {
            std::cout << "  Resultado: " << clasificar(calificacion) << "\n";
        }
    }

    std::cout << "Fin del programa.\n";
    return 0;
}
