/**
 * @file Main.cpp
 * @brief Programa principal para ejecutar la aplicación de visualizadorOBJ.
 *
 * Inicializa la clase Scene y captura excepciones.
 */
#include "Scene.h"
#include <iostream>

// Pedirle al usuario función inicial a visualizar.
int askFunction() {
    int f;
    std::cout << "Elige función:\n1) f(x,z)=cos(x)+sin(z)\n2) exp(-0.02*(x²+z²)) \n3) sin(sqrt(x²+z²))\n>";
    std::cin >> f;
    if (f < 1 || f > 3) { 
        f = 1;
        std::cout << "Opción no válida. Usando función 1.\n";
    }
    return f;
}

/**
 * @brief Función principal del programa.
 *
 * Crea una instancia de App y ejecuta el ciclo principal. Captura errores y los muestra en consola.
 * @return 0 si la ejecución fue exitosa, -1 si ocurre una excepción.
 */
int main() {
    try {
        int initialFunction = askFunction();
        Scene scene(initialFunction);
        scene.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    return 0;
}