// Grupo.cpp - Implementación de la clase Grupo
#include "Grupo.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

Grupo::Grupo(const std::string& nombre) : nombre_(nombre), cantidad_(0) {}

bool Grupo::agregarEstudiante(const Estudiante& estudiante) {
    if (cantidad_ >= CAPACIDAD) {
        return false;
    }
    estudiantes_[cantidad_] = estudiante;  // se copia el objeto en el arreglo
    ++cantidad_;
    return true;
}

int Grupo::getCantidad() const { return cantidad_; }
const std::string& Grupo::getNombre() const { return nombre_; }

double Grupo::calcularPromedioGeneral() const {
    if (cantidad_ == 0) {
        return 0.0;  // evita dividir entre cero con un grupo vacío
    }
    double suma = 0.0;
    for (int i = 0; i < cantidad_; ++i) {
        suma += estudiantes_[i].getPromedio();  // un objeto le pide datos a otro
    }
    return suma / cantidad_;
}

int Grupo::contarEnRiesgo() const {
    int total = 0;
    for (int i = 0; i < cantidad_; ++i) {
        if (estudiantes_[i].estaEnRiesgo()) ++total;
    }
    return total;
}

const Estudiante& Grupo::mejorEstudiante() const {
    if (cantidad_ == 0) {
        throw std::logic_error("El grupo no tiene estudiantes.");
    }
    int mejor = 0;
    for (int i = 1; i < cantidad_; ++i) {
        if (estudiantes_[i].getPromedio() > estudiantes_[mejor].getPromedio()) mejor = i;
    }
    return estudiantes_[mejor];
}

void Grupo::mostrarLista() const {
    std::cout << "Grupo " << nombre_ << " (" << cantidad_ << " estudiantes)\n";
    for (int i = 0; i < cantidad_; ++i) {
        std::cout << "\n[" << i + 1 << "]\n";
        estudiantes_[i].mostrarInformacion();
    }
}
