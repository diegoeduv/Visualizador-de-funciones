#ifndef VECTORFIELD_H
#define VECTORFIELD_H

#include "Model.h"
#include "models/Grid.h"

/**
 * @class VectorField
 * @brief Genera y dibuja las flechas de un campo vectorial sobre una malla.
 */
class VectorField : public Model {
private:
    glm::vec2 cosSinGradient(float x, float z) const;
    glm::vec2 expGradient(float x, float z) const;
    glm::vec2 radialSineGradient(float x, float z) const;

public:
    float scale = 3.0f;
    std::vector<float> data;
    void draw();
    void generateArrows(const Grid& grid, float scale);


};

#endif
