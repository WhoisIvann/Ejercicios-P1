// Ejercicio 3 - Procesador de cadenas
// Recibe una frase y muestra: número de palabras, número de vocales y la frase invertida.
//
// Detalle importante: el texto llega en UTF-8, donde una letra con acento ("á")
// ocupa 2 bytes. Si se invierte byte por byte, los acentos se rompen. Por eso la
// frase se convierte a std::u32string (un elemento = una letra) antes de procesarla.

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
#define NOMINMAX  // evita que windows.h defina las macros min y max
#include <windows.h>
#endif

// ---------- Conversión UTF-8 <-> UTF-32 ----------
std::u32string aUtf32(const std::string& texto) {
    std::u32string resultado;
    for (std::size_t i = 0; i < texto.size();) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        char32_t letra;
        int largo;
        if (c < 0x80)              { letra = c;        largo = 1; }
        else if ((c >> 5) == 0x6)  { letra = c & 0x1F; largo = 2; }
        else if ((c >> 4) == 0xE)  { letra = c & 0x0F; largo = 3; }
        else                       { letra = c & 0x07; largo = 4; }
        for (int k = 1; k < largo && i + k < texto.size(); ++k) {
            letra = (letra << 6) | (static_cast<unsigned char>(texto[i + k]) & 0x3F);
        }
        resultado += letra;
        i += largo;
    }
    return resultado;
}

std::string aUtf8(const std::u32string& texto) {
    std::string resultado;
    for (char32_t c : texto) {
        if (c < 0x80) {
            resultado += static_cast<char>(c);
        } else if (c < 0x800) {
            resultado += static_cast<char>(0xC0 | (c >> 6));
            resultado += static_cast<char>(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            resultado += static_cast<char>(0xE0 | (c >> 12));
            resultado += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            resultado += static_cast<char>(0x80 | (c & 0x3F));
        } else {
            resultado += static_cast<char>(0xF0 | (c >> 18));
            resultado += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
            resultado += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            resultado += static_cast<char>(0x80 | (c & 0x3F));
        }
    }
    return resultado;
}

// ---------- Funciones del ejercicio ----------
int contarPalabras(const std::string& frase) {
    std::istringstream flujo(frase);  // >> separa por espacios, tabs, etc.
    std::string palabra;
    int total = 0;
    while (flujo >> palabra) {
        ++total;
    }
    return total;
}

int contarVocales(const std::string& frase) {
    const std::u32string vocales = U"aeiouAEIOUáéíóúÁÉÍÓÚüÜ";
    int total = 0;
    for (char32_t letra : aUtf32(frase)) {
        if (vocales.find(letra) != std::u32string::npos) {
            ++total;
        }
    }
    return total;
}

std::string invertir(const std::string& frase) {
    std::u32string letras = aUtf32(frase);
    std::reverse(letras.begin(), letras.end());
    return aUtf8(letras);
}

// ---------- Entrada ----------
// En la consola de Windows, std::getline no lee bien los acentos; ReadConsoleW sí.
bool leerLinea(std::string& linea) {
#ifdef _WIN32
    HANDLE entrada = GetStdHandle(STD_INPUT_HANDLE);
    if (GetFileType(entrada) == FILE_TYPE_CHAR) {
        wchar_t buffer[1024];
        DWORD leidos = 0;
        if (!ReadConsoleW(entrada, buffer, 1023, &leidos, nullptr) || leidos == 0) return false;
        while (leidos > 0 && (buffer[leidos - 1] == L'\n' || buffer[leidos - 1] == L'\r')) {
            --leidos;
        }
        int bytes = WideCharToMultiByte(CP_UTF8, 0, buffer, leidos, nullptr, 0, nullptr, nullptr);
        linea.assign(bytes, '\0');
        WideCharToMultiByte(CP_UTF8, 0, buffer, leidos, &linea[0], bytes, nullptr, nullptr);
        return true;
    }
#endif
    if (!std::getline(std::cin, linea)) return false;
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "=== Procesador de cadenas ===\n"
              << "Deja la línea vacía para terminar.\n";

    std::string frase;
    while (true) {
        std::cout << "\nFrase: ";
        if (!leerLinea(frase) || frase.empty()) break;

        std::cout << "  Palabras:  " << contarPalabras(frase) << "\n"
                  << "  Vocales:   " << contarVocales(frase) << "\n"
                  << "  Invertida: " << invertir(frase) << "\n";
    }

    std::cout << "Fin del programa.\n";
    return 0;
}
