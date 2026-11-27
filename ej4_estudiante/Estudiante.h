// Estudiante.h - Declaración de la clase Estudiante
#pragma once

#include <string>

class Estudiante {
public:
    // Por debajo de este promedio el estudiante está en riesgo académico.
    static constexpr double PROMEDIO_MINIMO = 70.0;

    Estudiante();  // constructor por defecto (necesario para usarla en arreglos)
    Estudiante(const std::string& nombre, const std::string& matricula, double promedio);

    // Getters: el exterior puede leer los atributos, pero no modificarlos directamente
    const std::string& getNombre() const;
    const std::string& getMatricula() const;
    double getPromedio() const;

    // Setter con validación: lanza std::invalid_argument si el promedio no es válido
    void setPromedio(double promedio);

    // Métodos del ejercicio
    void mostrarInformacion() const;
    bool estaEnRiesgo() const;

private:
    std::string nombre_;
    std::string matricula_;
    double promedio_;

    static void validarPromedio(double promedio);
};
