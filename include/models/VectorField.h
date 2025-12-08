#ifndef VECTORFIELD_H
#define VECTORFIELD_H

#include "Model.h"
#include "models/Grid.h"

/**
 * @class VectorField
 * @brief Genera y dibuja un campo vectorial (flechas o glifos) sobre la superficie del Grid.
 *
 * Este campo vectorial representa típicamente el **gradiente** del campo escalar f(x,z)
 * definido por el Grid. Puede renderizarse de dos maneras:
 *
 *  - **Arrows:** flechas simples desde el punto base → dirección del vector.
 *  - **Glyphs:** flechas con cabeza triangular (glifos), mostrando dirección + magnitud.
 *
 * Internamente genera un conjunto de líneas/segmentos y los sube al GPU usando la
 * infraestructura de Model.
 */
class VectorField : public Model {

private:

    /**
     * @brief Gradiente de la función f(x,z) = cos(x)*A + sin(z)*A, misma usada en Grid.
     * @return vec2( ∂f/∂x , ∂f/∂z )
     */
    glm::vec2 cosSinGradient(float x, float z) const;

    /**
     * @brief Gradiente de la función exponencial radial f(x,z) = exp(-k(x²+z²)).
     * @return vec2( ∂f/∂x , ∂f/∂z )
     */
    glm::vec2 expGradient(float x, float z) const;

    /**
     * @brief Gradiente de la función radial seno f(x,z) = A * sin(freq * sqrt(x²+z²)).
     * @return vec2( ∂f/∂x , ∂f/∂z )
     */
    glm::vec2 radialSineGradient(float x, float z) const;

    /**
     * @brief Rota un vector 2D por un ángulo dado.
     * @param v Vector original.
     * @param angleRad Ángulo en radianes.
     * @return Vector rotado.
     *
     * Se usa para generar las “alas” de los glifos (flechas triangulares).
     */
    glm::vec2 rot2D(glm::vec2 v, float angleRad);

public:

    float scale = 3.0f;        ///< Escala visual aplicada a la magnitud de los vectores.
    std::vector<float> data;   ///< Buffer plano (x,y,z[, extra]) usado para subir al GPU.

    /**
     * @brief Dibuja el campo vectorial usando Model::draw().
     *
     * Importante: la escena deshabilita GL_DEPTH_TEST antes de llamar draw()
     * para evitar que las flechas desaparezcan al quedar detrás del mesh.
     */
    void draw();

    /**
     * @brief Genera flechas simples (segmentos) para cada punto del grid.
     *
     * Cada vector se representa como:
     *   - Punto base (x,y,z)
     *   - Punto final (x+dx, y, z+dz)
     *
     * @param g Grid fuente.
     * @param scale Factor multiplicativo que ajusta la longitud visual.
     */
    void generateArrows(const Grid& g, float scale);

    /**
     * @brief Genera glifos (flechas con punta triangular) para cada vector del grid.
     *
     * A diferencia de generateArrows(), cada vector se compone de:
     *   - Un tronco (línea)
     *   - Dos segmentos extra formando la cabeza de flecha
     *
     * @param grid Grid fuente.
     * @param scale Escala aplicada a la magnitud del gradiente.
     */
    void generateGlyphs(const Grid& grid, float scale);
};

#endif
