// Ejercicio 1 - Calculadora de consola
// Lee dos números y un operador (+, -, *, /) y muestra el resultado.
// Usa tipos primitivos (double, char, bool) y valida la división entre cero.

#include <cstdlib>
#include <iostream>
#include <limits>

#ifdef _WIN32
#define NOMINMAX  // evita que windows.h defina las macros min y max
#include <windows.h>
#endif

// Lee un número; si el usuario escribe algo que no es número, lo vuelve a pedir.
double leerNumero(const char* mensaje) {
    double valor;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            return valor;
        }
        if (std::cin.eof()) {
            std::cout << "\nNo hay más datos de entrada.\n";
            std::exit(1);
        }
        std::cout << "  Eso no es un número. Intenta otra vez.\n";
        std::cin.clear();  // quita el estado de error de cin
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // descarta la línea
    }
}

char leerOperador() {
    char op;
    while (true) {
        std::cout << "Operador (+, -, *, /): ";
        std::cin >> op;
        if (op == '+' || op == '-' || op == '*' || op == '/') {
            return op;
        }
        std::cout << "  Operador no válido: '" << op << "'.\n";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "=== Calculadora ===\n";
    char otra = 's';

    while (otra == 's' || otra == 'S') {
        double a = leerNumero("Primer número: ");
        char op = leerOperador();
        double b = leerNumero("Segundo número: ");

        double resultado = 0.0;
        bool valido = true;

        switch (op) {
            case '+': resultado = a + b; break;
            case '-': resultado = a - b; break;
            case '*': resultado = a * b; break;
            case '/':
                if (b == 0.0) {
                    valido = false;  // no se puede dividir entre cero
                } else {
                    resultado = a / b;
                }
                break;
        }

        if (valido) {
            std::cout << "Resultado: " << a << ' ' << op << ' ' << b << " = " << resultado
                      << "\n";
        } else {
            std::cout << "Error: no se puede dividir entre cero.\n";
        }

        std::cout << "\n¿Otra operación? (s/n): ";
        if (!(std::cin >> otra)) break;
        std::cout << "\n";
    }

    std::cout << "Fin de la calculadora.\n";
    return 0;
}
