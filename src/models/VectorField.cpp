#include "models/VectorField.h"

glm::vec2 VectorField::cosSinGradient(float x, float z) const {
    float A = 8.0f;
    float k = 0.2f;

    float dfdx = -A * k * sin(k * x);
    float dfdz =  A * k * cos(k * z);

    return glm::vec2(dfdx, dfdz);
}

glm::vec2 VectorField::expGradient(float x, float z) const {
    float k = 0.01f;
    float A = 50.0f;

    float expTerm = A * std::exp(-k * (x*x + z*z));

    float dfdx = -2.0f * k * x * expTerm;
    float dfdz = -2.0f * k * z * expTerm;

    return glm::vec2(dfdx, dfdz);
}

glm::vec2 VectorField::radialSineGradient(float x, float z) const {
    float amp  = 8.0f;   // misma amplitud que la función
    float freq = 0.2f;   // misma frecuencia

    float r = std::sqrt(x*x + z*z);
    if (r < 0.0001f)
        return glm::vec2(0.0f, 0.0f);

    float common = amp * freq * std::cos(freq * r) / r;

    float dfdx = common * x;
    float dfdz = common * z;

    return glm::vec2(dfdx, dfdz);
}



void VectorField::generateArrows(const Grid& g, float scale)
{
    data.clear();
    data.reserve(g.getNumVertices() * 8); // 2 puntos por vector = 6 floats

    float minX = -g.getWidth() / 2.0f;
    float maxX =  g.getWidth() / 2.0f;
    float minZ = -g.getDepth() / 2.0f;
    float maxZ =  g.getDepth() / 2.0f;

    int resX = g.getResX();
    int resZ = g.getResZ();

    for(int j = 0; j < resZ; j++) {
        float z = minZ + (maxZ - minZ) * (float(j) / (resZ - 1));

        for(int i = 0; i < resX; i++) {
            float x = minX + (maxX - minX) * (float(i) / (resX - 1));

            float y = g.evalFunc(x, z);
            // gradiente
            glm::vec2 grad;

            if (g.m_funcType == 1)
                grad = cosSinGradient(x, z);
            else if (g.m_funcType == 2)
                grad = expGradient(x, z);
            else if (g.m_funcType == 3)
                grad = radialSineGradient(x, z);

            float mag = glm::length(grad);
            glm::vec3 dir(grad.x, 0.0f, grad.y);

            dir = dir * scale; 

            // punto inicial
            data.push_back(x);
            data.push_back(y);
            data.push_back(z);
            data.push_back(mag); // Alpha value for the starting point

            // punto final
            data.push_back(x + dir.x);
            data.push_back(y);
            data.push_back(z + dir.z);
            data.push_back(mag); 
        }
    }
    uploadVector(data, GL_LINES);
}

void VectorField::draw() {
    Model::draw();
}