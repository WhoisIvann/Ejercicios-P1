// Estudiante.cpp - Implementación de la clase Estudiante
#include "Estudiante.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

Estudiante::Estudiante() : nombre_("Sin nombre"), matricula_("Sin matrícula"), promedio_(0.0) {}

Estudiante::Estudiante(const std::string& nombre, const std::string& matricula, double promedio)
    : nombre_(nombre), matricula_(matricula), promedio_(0.0) {
    setPromedio(promedio);  // reutiliza la validación del setter
}

const std::string& Estudiante::getNombre() const { return nombre_; }
const std::string& Estudiante::getMatricula() const { return matricula_; }
double Estudiante::getPromedio() const { return promedio_; }

void Estudiante::validarPromedio(double promedio) {
    if (promedio < 0.0 || promedio > 100.0) {
        throw std::invalid_argument("El promedio debe estar entre 0 y 100.");
    }
}

void Estudiante::setPromedio(double promedio) {
    validarPromedio(promedio);
    promedio_ = promedio;
}

bool Estudiante::estaEnRiesgo() const {
    return promedio_ < PROMEDIO_MINIMO;
}

void Estudiante::mostrarInformacion() const {
    std::cout << "  Nombre:    " << nombre_ << "\n"
              << "  Matrícula: " << matricula_ << "\n"
              << "  Promedio:  " << std::fixed << std::setprecision(2) << promedio_ << "\n"
              << "  Estado:    " << (estaEnRiesgo() ? "EN RIESGO ACADÉMICO" : "Regular") << "\n";
}
