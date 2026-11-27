// Grupo.h - Declaración de la clase Grupo
// Un Grupo contiene un arreglo de objetos Estudiante (composición).
#pragma once

#include <string>

#include "Estudiante.h"

class Grupo {
public:
    static const int CAPACIDAD = 30;  // tamaño máximo del arreglo

    explicit Grupo(const std::string& nombre);

    bool agregarEstudiante(const Estudiante& estudiante);  // false si el grupo está lleno
    int getCantidad() const;
    const std::string& getNombre() const;

    double calcularPromedioGeneral() const;
    int contarEnRiesgo() const;
    const Estudiante& mejorEstudiante() const;
    void mostrarLista() const;

private:
    std::string nombre_;
    Estudiante estudiantes_[CAPACIDAD];  // arreglo de objetos
    int cantidad_;                       // cuántas posiciones están ocupadas
};
