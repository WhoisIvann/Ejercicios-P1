// Ejercicio 5 - Interacción entre objetos
// Un objeto Grupo guarda un arreglo de objetos Estudiante (mínimo 3) y calcula
// el promedio general pidiéndole a cada Estudiante su promedio.

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

#include "Estudiante.h"
#include "Grupo.h"

#ifdef _WIN32
#define NOMINMAX  // evita que windows.h defina las macros min y max
#include <windows.h>
#endif

const int MINIMO_ESTUDIANTES = 3;

// Lee una línea completa (en la consola de Windows con ReadConsoleW para los acentos).
std::string leerLinea(const std::string& mensaje) {
    std::cout << mensaje;
    std::string linea;
#ifdef _WIN32
    HANDLE entrada = GetStdHandle(STD_INPUT_HANDLE);
    if (GetFileType(entrada) == FILE_TYPE_CHAR) {
        wchar_t buf[512];
        DWORD n = 0;
        if (!ReadConsoleW(entrada, buf, 511, &n, nullptr)) std::exit(1);
        while (n > 0 && (buf[n - 1] == L'\n' || buf[n - 1] == L'\r')) --n;
        int bytes = WideCharToMultiByte(CP_UTF8, 0, buf, n, nullptr, 0, nullptr, nullptr);
        linea.assign(bytes, '\0');
        WideCharToMultiByte(CP_UTF8, 0, buf, n, &linea[0], bytes, nullptr, nullptr);
        return linea;
    }
#endif
    if (!std::getline(std::cin, linea)) {
        std::cout << "\nNo hay más datos de entrada.\n";
        std::exit(1);
    }
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
    return linea;
}

double leerNumero(const std::string& mensaje, double minimo, double maximo) {
    while (true) {
        std::string texto = leerLinea(mensaje);
        try {
            std::size_t usados = 0;
            double valor = std::stod(texto, &usados);
            if (usados == texto.size() && valor >= minimo && valor <= maximo) return valor;
        } catch (const std::exception&) {
        }
        std::cout << "  Valor inválido: debe ser un número entre " << minimo << " y " << maximo
                  << ".\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "=== Registro de grupo ===\n";
    Grupo grupo(leerLinea("Nombre del grupo: "));

    int cantidad = static_cast<int>(leerNumero("¿Cuántos estudiantes? (3 a 30): ",
                                               MINIMO_ESTUDIANTES, Grupo::CAPACIDAD));

    for (int i = 1; i <= cantidad; ++i) {
        std::cout << "\nEstudiante " << i << "\n";
        std::string nombre = leerLinea("  Nombre: ");
        std::string matricula = leerLinea("  Matrícula: ");
        double promedio = leerNumero("  Promedio: ", 0, 100);
        grupo.agregarEstudiante(Estudiante(nombre, matricula, promedio));
    }

    std::cout << "\n----------------------------------------\n";
    grupo.mostrarLista();
    std::cout << "\n----------------------------------------\n"
              << std::fixed << std::setprecision(2)
              << "Promedio general del grupo: " << grupo.calcularPromedioGeneral() << "\n"
              << "Estudiantes en riesgo:      " << grupo.contarEnRiesgo() << " de "
              << grupo.getCantidad() << "\n"
              << "Mejor promedio:             " << grupo.mejorEstudiante().getNombre() << " ("
              << grupo.mejorEstudiante().getPromedio() << ")\n";
    return 0;
}
