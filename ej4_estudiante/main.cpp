// Ejercicio 4 - Tu primera clase
// Crea un objeto Estudiante con datos que escribe el usuario, muestra su
// información, revisa si está en riesgo académico y actualiza su promedio.

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Estudiante.h"

#ifdef _WIN32
#define NOMINMAX  // evita que windows.h defina las macros min y max
#include <windows.h>
#endif

// Lee una línea completa. En la consola de Windows usa ReadConsoleW para que
// los nombres con acentos (José, Peña...) lleguen bien.
std::string leerLinea(const std::string& mensaje) {
    std::cout << mensaje;
    std::string linea;
#ifdef _WIN32
    HANDLE entrada = GetStdHandle(STD_INPUT_HANDLE);
    if (GetFileType(entrada) == FILE_TYPE_CHAR) {
        wchar_t buf[512];
        DWORD n = 0;
        if (!ReadConsoleW(entrada, buf, 511, &n, nullptr)) return linea;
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

double leerPromedio(const std::string& mensaje) {
    while (true) {
        std::string texto = leerLinea(mensaje);
        try {
            std::size_t usados = 0;
            double valor = std::stod(texto, &usados);
            if (usados == texto.size() && valor >= 0.0 && valor <= 100.0) return valor;
        } catch (const std::exception&) {
            // no era un número; se vuelve a pedir abajo
        }
        std::cout << "  Promedio inválido: escribe un número entre 0 y 100.\n";
    }
}

void reportarRiesgo(const Estudiante& e) {
    if (e.estaEnRiesgo()) {
        std::cout << "  -> " << e.getNombre() << " está en riesgo académico (promedio menor a "
                  << Estudiante::PROMEDIO_MINIMO << ").\n";
    } else {
        std::cout << "  -> " << e.getNombre() << " no está en riesgo académico.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "=== Registro de estudiante ===\n";
    std::string nombre = leerLinea("Nombre: ");
    std::string matricula = leerLinea("Matrícula: ");
    double promedio = leerPromedio("Promedio: ");

    Estudiante alumno(nombre, matricula, promedio);  // se crea el objeto

    std::cout << "\nInformación del estudiante:\n";
    alumno.mostrarInformacion();
    reportarRiesgo(alumno);

    std::cout << "\nActualización de promedio después de exámenes extraordinarios\n";
    alumno.setPromedio(leerPromedio("Nuevo promedio: "));
    alumno.mostrarInformacion();
    reportarRiesgo(alumno);

    // El setter protege al objeto: un promedio fuera de rango lanza excepción.
    try {
        std::cout << "\nIntentando asignar un promedio de 150...\n";
        alumno.setPromedio(150);
    } catch (const std::invalid_argument& e) {
        std::cout << "  Rechazado: " << e.what() << " El promedio sigue en "
                  << alumno.getPromedio() << ".\n";
    }
    return 0;
}
