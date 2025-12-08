#include "models/Grid.h"

// Inicializa un vértice con posición (x,y,z)
void Grid::Vertex::InitVertex(int x, int y, int z) {
    Pos = glm::vec3(x, y, z);
}

// Función f(x,z) = cos(x) + sin(z)
void Grid::cosSinFunc(float x, float z, float& y) const {
    float freq = 0.2f;
    float amp  = 8.0f;
    y = amp * (std::cos(freq * x) + std::sin(freq * z));
}


// ==========================
// FUNCION 2 - Exponencial
// ==========================
void Grid::expFunc(float x, float z, float& y) const {
    float k   = 0.001f;     // decay suave
    float amp = 50.0f;     // altura del volcán
    y = amp * std::exp(-k * (x*x + z*z));
}

// ============================
// FUNCION 3 - Onda radial
// ============================
void Grid::radialSineFunc(float x, float z, float& y) const {
    float r = std::sqrt(x*x + z*z);
    float amp = 8.0f;
    float freq = 0.5f;
    y = amp * std::sin(r * freq);
}


// Evalúa la función de altura según m_funcType
float Grid::evalFunc(float x, float z) const {
    float y = 0.0f;

    switch (m_funcType) {
        case 1: cosSinFunc(x, z, y); break;
        case 2: expFunc(x, z, y); break;
        case 3: radialSineFunc(x, z, y); break;
        default: cosSinFunc(x, z, y); break;
    }

    return y;
}


// Genera los vértices del grid
void Grid::InitVertices(std::vector<Vertex>& Vertices) {
    int index = 0;
    float minX = -m_width / 2.0f;
    float maxX =  m_width / 2.0f;
    float minZ = -m_depth / 2.0f;
    float maxZ =  m_depth / 2.0f;

    if (m_funcType == 1) m_name = "cos(x) + sin(z)";
    else if (m_funcType == 2) m_name = "exp(-k(x^2+z^2))";
    else if (m_funcType == 3) m_name = "sin(sqrt(x^2+z^2))";


    for (int j = 0; j < m_resZ; ++j) {
        float z = minZ + (maxZ - minZ) * (float(j) / (m_resZ - 1));

        for (int i = 0; i < m_resX; ++i) {
            float x = minX + (maxX - minX) * (float(i) / (m_resX - 1));

            float y = evalFunc(x, z);

            Vertices[index].InitVertex(x, y, z);
            index++;
        }
    }
}


// Genera índices (2 triángulos por celda)
void Grid::InitIndices(std::vector<unsigned int>& Indices) {
    int index = 0;

    for (int z = 0; z < m_resZ - 1; z++) {
        for (int x = 0; x < m_resX - 1; x++) {

            unsigned bl = z * m_resX + x;
            unsigned tl = (z + 1) * m_resX + x;
            unsigned tr = (z + 1) * m_resX + (x + 1);
            unsigned br = z * m_resX + (x + 1);

            // dos triángulos en los 6 slots ya reservados
            Indices[index++] = bl;
            Indices[index++] = tl;
            Indices[index++] = tr;

            Indices[index++] = bl;
            Indices[index++] = tr;
            Indices[index++] = br;
        }
    }
}


// Genera vértices/índices y los sube al GPU
void Grid::initGeometry() {
    std::vector<Vertex> vertices(m_resX * m_resZ);
    InitVertices(vertices);

    int numQuads = (m_resX - 1) * (m_resZ - 1);
    std::vector<unsigned int> indices(numQuads * 6);
    InitIndices(indices);

    // Aplana a floats
    std::vector<float> data;
    data.reserve(vertices.size() * 3);
    for (auto& v : vertices) {
        data.push_back(v.Pos.x);
        data.push_back(v.Pos.y);
        data.push_back(v.Pos.z);
    }

    uploadEBO(data, indices, GL_TRIANGLES);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    m_model_mat = glm::scale(glm::mat4(1.0f), glm::vec3(0.25f, 5.0f, 0.25f));
}

// Regenera vértices como lista plana
std::vector<float> Grid::getVertices() const {
    std::vector<float> verts;
    verts.reserve(m_resX * m_resZ * 3);

    float minX = -m_width / 2.0f;
    float maxX =  m_width / 2.0f;
    float minZ = -m_depth / 2.0f;
    float maxZ =  m_depth / 2.0f;

    for (int j = 0; j < m_resZ; ++j) {
        float z = minZ + (maxZ - minZ) * (float(j) / (m_resZ - 1));

        for (int i = 0; i < m_resX; ++i) {
            float x = minX + (maxX - minX) * (float(i) / (m_resX - 1));

            float y = evalFunc(x, z);

            verts.push_back(x);
            verts.push_back(y);
            verts.push_back(z);
        }
    }

    return verts;
}


// Retorna el número de vértices
int Grid::getNumVertices() const {
    return m_resX * m_resZ;
}

// Dibuja la malla
void Grid::draw() const {
    int triCount = (m_resX - 1) * (m_resZ - 1) * 6;
    Model::drawElements(triCount);
}