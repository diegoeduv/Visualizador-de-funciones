#ifndef GRID_H
#define GRID_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <string>
#include <cmath>
#include <cassert>
#include <GL/glew.h>
#include "Model.h"

/**
 * @class Grid
 * @brief Genera, administra y dibuja una malla matemática que evalúa un campo escalar f(x,z).
 *
 * La malla soporta:
 *  - Distintas funciones matemáticas (cos(x)+sin(z), exponencial, onda radial, …)
 *  - Resolución variable (resX × resZ)
 *  - Densidad configurable (malla más fina o más gruesa)
 *  - Actualización dinámica de geometría
 *
 * Se renderiza como un mesh regular usando glDrawElements().
 */
class Grid : public Model {
private:

    /**
     * @struct Vertex
     * @brief Representa un vértice del grid (solo posición).
     */
    struct Vertex {
        glm::vec3 Pos;   ///< Posición del vértice en coordenadas del grid.
        void InitVertex(int x, int y, int z); ///< Inicializa la posición.
    };

    /**
     * @brief Genera todos los vértices según la resolución m_resX × m_resZ.
     * @param vertices Vector donde se almacenarán los vértices generados.
     *
     * Cada vértice se calcula interpolando dentro del dominio
     * [-width/2, width/2] × [-depth/2, depth/2], evaluando la función f(x,z).
     */
    void InitVertices(std::vector<Vertex>& vertices);

    /**
     * @brief Genera los índices de la malla en formato de triángulos.
     * @param indices Salida: índice de glDrawElements().
     *
     * Cada celda genera dos triángulos → 6 índices.
     */
    void InitIndices(std::vector<unsigned int>& indices);

    /**
     * @brief Función f(x,z) = A*cos(kx) + A*sin(kz).
     */
    void cosSinFunc(float x, float z, float& y) const;

    /**
     * @brief Función exponencial radial f(x,z) = exp(-k(x²+z²)).
     */
    void expFunc(float x, float z, float& y) const;

    /**
     * @brief Función onda radial f(x,z) = A * sin( freq * sqrt(x² + z²) ).
     */
    void radialSineFunc(float x, float z, float& y) const;

    glm::mat4 m_model_mat = glm::mat4(1.0f); ///< Matriz de modelo local.

public:

    int m_width  = 0; ///< Tamaño físico del grid en X.
    int m_depth  = 0; ///< Tamaño físico del grid en Z.
    int m_funcType = 0; ///< ID de la función matemática usada.
    std::string m_name; ///< Nombre descriptivo del grid.

    int m_resX = 0; ///< Resolución de muestreo en X.
    int m_resZ = 0; ///< Resolución de muestreo en Z.

    float density = 1.0f; ///< Factor multiplicativo usado para escalar resolución.

    Grid() = default;

    /**
     * @brief Construye el grid con dimensiones y selección de función.
     * @param width  Ancho físico del dominio.
     * @param depth  Profundidad física del dominio.
     * @param funcType Identificador de la función usada en evalFunc().
     */
    Grid(int width, int depth, int funcType)
        : m_width(width), m_depth(depth), m_funcType(funcType)
    {
        m_resX = width;
        m_resZ = depth;
    }

    /**
     * @brief Genera toda la geometría (vértices + índices) y la sube al GPU.
     *
     * Internamente:
     *  - Calcula los vértices usando InitVertices()
     *  - Calcula los índices usando InitIndices()
     *  - Llama uploadEBO() del Model base
     */
    void initGeometry();

    /**
     * @brief Dibuja la malla usando glDrawElements().
     */
    void draw() const;

    /**
     * @brief Devuelve una lista plana de vértices (x,y,z).
     * @return std::vector<float> con la geometría actual.
     *
     * Este método se usa para análisis (bounds, min/max, etc.),
     * no para renderizado directo.
     */
    std::vector<float> getVertices() const;

    /**
     * @brief Número total de vértices del grid.
     * @return m_resX × m_resZ
     */
    int getNumVertices() const;

    /**
     * @brief Evalúa la función matemática actual en (x,z).
     * @param x Coordenada X.
     * @param z Coordenada Z.
     * @return Valor y = f(x,z).
     */
    float evalFunc(float x, float z) const;

    // ===== Getters simples =====

    int getWidth() const { return m_width;  }
    int getDepth() const { return m_depth;  }
    int getResX()  const { return m_resX;   }
    int getResZ()  const { return m_resZ;   }
};

#endif
