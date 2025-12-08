#include "Scene.h"

// ======================================================
// CONSTRUCTOR / DESTRUCTOR
// ======================================================

// Inicializa ventana, shaders, ejes y carga modelos/grids.
Scene::Scene(int initialFunction)
    : window(SCR_WIDTH, SCR_HEIGHT, "Visualizador OpenGL"),
      shader("../shaders/escalar.vert", "../shaders/escalar.frag"),
      shaderVector("../shaders/vector.vert", "../shaders/vector.frag"),
      shaderAxes("../shaders/axis.vert", "../shaders/axis.frag"),
      shaderMovingAxes("../shaders/moving_axis.vert", "../shaders/moving_axis.frag")
{
    axes.uploadColored(Geometry::makeAxes(axesLength), GL_LINES);
    movingAxes.uploadColoredAlpha(Geometry::makeAxesAlpha(axesLength, alpha), GL_LINES);

    loadGrids();
    m_currentGrid = initialFunction - 1;
    updateCameraToCurrentModel();

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

// Libera modelos, grids y ejes.
Scene::~Scene() {
    axes.destroy();
    movingAxes.destroy();
    for (auto& g : m_grids) g.destroy();
}

// ======================================================
// HELPERS
// ======================================================

// Devuelve min/max en eje Y.
std::pair<float,float> Scene::computeMinMaxY(const std::vector<float>& verts) {
    float minY = verts[1], maxY = verts[1];
    for (size_t i = 1; i < verts.size(); i += 3) {
        minY = std::min(minY, verts[i]);
        maxY = std::max(maxY, verts[i]);
    }
    return {minY, maxY};
}

// Detecta una pulsación única.
bool Scene::keyPressedOnce(int key, bool& state) {
    if (glfwGetKey(window.handle, key) == GLFW_PRESS) {
        if (!state) {
            state = true;
            return true;
        }
    } else {
        state = false;
    }
    return false;
}

// Envia matrices al shader.
void Scene::applyShader(Shader& s) {
    s.setMat4("uModel", glm::scale(m_model, glm::vec3(modelScale)));
    s.setMat4("uView", m_view);
    s.setMat4("uProjection", m_projection);
}

// ======================================================
// LOADERS
// ======================================================

// Crea y carga grids configurados.
void Scene::loadGrids() {
    std::vector<std::vector<float>> cfg = {
        {100, 100, 1},
        {100, 100, 2},
        {100, 100, 3}
    };

    for (auto& c : cfg) {
        Grid g(c[0], c[1], c[2]);
        g.initGeometry();
        m_grids.push_back(g);
        m_gridNames.push_back(g.m_name);
    }
    updateVectorField();
}

void Scene::increaseSize() {
    auto& g = m_grids[m_currentGrid];
    int width = g.getWidth();
    int depth = g.getDepth();

    g.m_width = width + 10;
    g.m_depth = depth + 10;
    g.m_resX = g.m_width;
    g.m_resZ = g.m_depth;
    g.destroy();
    g.initGeometry();
    updateCameraToCurrentModel();
    printVertexQuantity();
}

void Scene::decreaseSize() {
    auto& g = m_grids[m_currentGrid];
    int width = g.getWidth();
    int depth = g.getDepth();
    if (width > 10 && depth > 10) {
        g.m_width = width - 10;
        g.m_depth = depth - 10;
        g.density = 1.0f;
        g.m_resX = static_cast<int>(g.m_width * g.density);
        g.m_resZ = static_cast<int>(g.m_depth * g.density);
        g.destroy();
        g.initGeometry();
        updateCameraToCurrentModel();
        printVertexQuantity();
    }
}

void Scene::increaseResolution() {
    auto& g = m_grids[m_currentGrid];
    float factor = g.getDepth() * 0.05f;
    int normalFactor = static_cast<int>(factor);
    g.m_resX += normalFactor;
    g.m_resZ += normalFactor;

    g.destroy();
    g.initGeometry();
    printVertexQuantity();
}

void Scene::decreaseResolution() {
    auto& g = m_grids[m_currentGrid];
    float factor = g.getDepth() * 0.05f;
    int normalFactor = static_cast<int>(factor);
    if (g.m_resX > normalFactor && g.m_resZ > normalFactor) {
        g.m_resX -= normalFactor;
        g.m_resZ -= normalFactor;
        g.destroy();
        g.initGeometry();
        printVertexQuantity();
    }

}

void Scene::increaseDensity() {
    auto& g = m_grids[m_currentGrid];
    g.density += 0.1f;
    g.m_resX = static_cast<int>(g.getWidth() * g.density);
    g.m_resZ = static_cast<int>(g.getDepth() * g.density);

    g.destroy();
    g.initGeometry();
    printVertexQuantity();
}

void Scene::decreaseDensity() {
    auto& g = m_grids[m_currentGrid];
    if (g.density > 0.1f) {
        g.density -= 0.1f;
        g.m_resX = static_cast<int>(g.getWidth() * g.density);
        g.m_resZ = static_cast<int>(g.getDepth() * g.density);

        g.destroy();
        g.initGeometry();
        printVertexQuantity();
    }
}
// ======================================================
// STATS / CAMERA
// ======================================================

// Calcula límites XYZ del mesh.
Bounds Scene::computeBounds(const std::vector<float>& verts) {
    Bounds b;
    if (verts.empty()) return b;

    b.minP = glm::vec3(verts[0], verts[1], verts[2]);
    b.maxP = b.minP;

    for (size_t i = 0; i < verts.size(); i += 3) {
        b.minP.x = std::min(b.minP.x, verts[i]);
        b.minP.y = std::min(b.minP.y, verts[i + 1]);
        b.minP.z = std::min(b.minP.z, verts[i + 2]);

        b.maxP.x = std::max(b.maxP.x, verts[i]);
        b.maxP.y = std::max(b.maxP.y, verts[i + 1]);
        b.maxP.z = std::max(b.maxP.z, verts[i + 2]);
    }
    return b;
}

void Scene::printVertexQuantity() {
    auto& g = m_grids[m_currentGrid];
    std::cout << "Vértices actuales: " << g.getNumVertices() << "\n";
}

// Imprime stats del modelo/grid actual.
void Scene::printCurrentModelStats() {
    Bounds b;

    auto& g = m_grids[m_currentGrid];
    b = computeBounds(g.getVertices());
    std::cout << "Grid: " << m_gridNames[m_currentGrid] << "\n";
    std::cout << "Vértices: " << g.getNumVertices() << "\n";


    std::cout << "X: [" << b.minP.x << ", " << b.maxP.x << "]\n";
    std::cout << "Y: [" << b.minP.y << ", " << b.maxP.y << "]\n";
    std::cout << "Z: [" << b.minP.z << ", " << b.maxP.z << "]\n\n";
}

// Ajusta cámara al modelo/grid actual.
void Scene::updateCameraToCurrentModel() {
    const auto& verts = m_grids[m_currentGrid].getVertices();
    Bounds b = computeBounds(verts);
    glm::vec3 center = (b.minP + b.maxP) * 0.5f;
    glm::vec3 size   = b.maxP - b.minP;
    float maxDim = std::max(size.x, std::max(size.y, size.z));
    float dist   = maxDim * 1.5f;

    glm::vec3 camPos = center + glm::vec3(dist, dist, dist);
    m_view = glm::lookAt(camPos, center, glm::vec3(0, 1, 0));

    float aspect = window.getAspectRatio();
    m_projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, maxDim * 10.0f);

    axesLength = dist * 1.6f;
    movingAxesLength = maxDim;

    axes.destroy();
    axes.uploadColored(Geometry::makeAxes(axesLength), GL_LINES);

    movingAxes.destroy();
    movingAxes.uploadColoredAlpha(Geometry::makeAxesAlpha(movingAxesLength, alpha), GL_LINES);

    vectorField.destroy();
    updateVectorField();

}

// ======================================================
// RENDER
// ======================================================

// Renderiza modelo/grid con shader y color por altura.
void Scene::render() {
    std::vector<float> verts = m_grids[m_currentGrid].getVertices();

    auto [minY, maxY] = computeMinMaxY(verts);

    // ==========================
    // DIBUJAR GRID (CAMPO ESCALAR)
    // ==========================
    shader.use();
    applyShader(shader);

    glUniform1f(glGetUniformLocation(shader.id(), "uMinY"), minY);
    glUniform1f(glGetUniformLocation(shader.id(), "uMaxY"), maxY);
    glUniform1i(glGetUniformLocation(shader.id(), "uColorMap"), colorMapMode);

    m_grids[m_currentGrid].draw();


    // ==========================
    // DIBUJAR VECTOR FIELD
    // ==========================
    glDisable(GL_DEPTH_TEST);
    shaderVector.use();
    applyShader(shaderVector);

    glUniform1f(glGetUniformLocation(shaderVector.id(), "uMinY"), minY);
    glUniform1f(glGetUniformLocation(shaderVector.id(), "uMaxY"), maxY);

    vectorField.draw();
    glEnable(GL_DEPTH_TEST);
}

// Limpia la pantalla con el color indicado (Fondo) y borra color + profundidad.
void Scene::clear(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Scene::updateVectorField() {
    vectorField.destroy();
    if (vectorMode == 1)
        vectorField.generateArrows(m_grids[m_currentGrid], vectorField.scale);
    else if (vectorMode == 2)
        vectorField.generateGlyphs(m_grids[m_currentGrid], vectorField.scale);
    else if (vectorMode == 3)
        vectorField.destroy(); // No renderizar nada (modo oculto)
}



// ======================================================
// INPUT HANDLER
// ======================================================


// Rotaciones básicas y ESC.
void Scene::pollRotation() {
    const float rot = glm::radians(1.0f);
    if (glfwGetKey(window.handle, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window.handle, 1);
    if (glfwGetKey(window.handle, GLFW_KEY_X) == GLFW_PRESS)
        m_model = glm::rotate(m_model, rot, glm::vec3(1, 0, 0));
    if (glfwGetKey(window.handle, GLFW_KEY_Y) == GLFW_PRESS)
        m_model = glm::rotate(m_model, rot, glm::vec3(0, 1, 0));
    if (glfwGetKey(window.handle, GLFW_KEY_Z) == GLFW_PRESS)
        m_model = glm::rotate(m_model, rot, glm::vec3(0, 0, 1));
}

// Cambiar modelos/grids y navegación.
void Scene::pollModelSwitching() {
    static bool nState=false, pState=false;

    if (keyPressedOnce(GLFW_KEY_N, nState)) {
        m_currentGrid = (m_currentGrid + 1) % m_grids.size();
        updateCameraToCurrentModel();
        m_model = glm::mat4(1.0f);
        printCurrentModelStats();
    }

    if (keyPressedOnce(GLFW_KEY_P, pState)) {
        m_currentGrid = (m_currentGrid - 1 + m_grids.size()) % m_grids.size();
        updateCameraToCurrentModel();
        m_model = glm::mat4(1.0f);
        printCurrentModelStats();
    }
}

// Cambia modo de render (1,2,3).
void Scene::pollRenderModeKeys() {
    if (glfwGetKey(window.handle, GLFW_KEY_1) == GLFW_PRESS) {
        m_grids[m_currentGrid].setMode(GL_POINTS);
    }

    if (glfwGetKey(window.handle, GLFW_KEY_2) == GLFW_PRESS) {
        m_grids[m_currentGrid].setMode(GL_LINES);
    }

    if (glfwGetKey(window.handle, GLFW_KEY_3) == GLFW_PRESS) {
        m_grids[m_currentGrid].setMode(GL_TRIANGLES);
    }
}

void Scene::pollColorMapChange() {
    if (glfwGetKey(window.handle, GLFW_KEY_4) == GLFW_PRESS) {
        colorMapMode = 1;
    }
    if (glfwGetKey(window.handle, GLFW_KEY_5) == GLFW_PRESS) {
        colorMapMode = 2;
    }
    if (glfwGetKey(window.handle, GLFW_KEY_6) == GLFW_PRESS) {
        colorMapMode = 3;
    }
}

void Scene::pollRenderVectorModeKeys() {
    if (glfwGetKey(window.handle, GLFW_KEY_7) == GLFW_PRESS) {
        vectorMode = 1;
        updateVectorField();
    }
    if (glfwGetKey(window.handle, GLFW_KEY_8) == GLFW_PRESS) {
        vectorMode = 2;
        updateVectorField();
    }
    if (glfwGetKey(window.handle, GLFW_KEY_9) == GLFW_PRESS) {
        vectorMode = 3;
        updateVectorField();
    }
}

// Zoom básico.
void Scene::pollZoom() {
    if (glfwGetKey(window.handle, GLFW_KEY_F1) == GLFW_PRESS)
        modelScale += zoomStep;

    if (glfwGetKey(window.handle, GLFW_KEY_F2) == GLFW_PRESS) {
        modelScale -= zoomStep;
        if (modelScale < 0.05f) modelScale = 0.05f;
    }
}

void Scene::pollSizeChange() {
    static bool upState=false, downState=false;
    //NO es necesario regenerar campo vectorial al cambiar tamaño de grid ya que lo calcula en updateCameraToCurrentModel
    if (keyPressedOnce(GLFW_KEY_F3, upState))
        decreaseSize();

    if (keyPressedOnce(GLFW_KEY_F4, downState))
        increaseSize();
}

void Scene::pollResolutionChange() {
    static bool upState=false, downState=false;

    if (keyPressedOnce(GLFW_KEY_RIGHT, upState)){
        increaseResolution();
        updateVectorField();
    }

    if (keyPressedOnce(GLFW_KEY_LEFT, downState)){
        decreaseResolution();
        updateVectorField();
    }
}

void Scene::pollDensityChange() {
    static bool upState=false, downState=false;

    if (keyPressedOnce(GLFW_KEY_UP, upState)){
        increaseDensity();
        updateVectorField();
    }
    if (keyPressedOnce(GLFW_KEY_DOWN, downState)){
        decreaseDensity();
        updateVectorField();
    }
}

// Alternar ejes.
void Scene::pollAxesToggles() {
    static bool hState=false, jState=false;

    if (keyPressedOnce(GLFW_KEY_H, hState))
        axesVisible = !axesVisible;

    if (keyPressedOnce(GLFW_KEY_J, jState))
        movingAxesVisible = !movingAxesVisible;
}

// ======================================================
// RUN LOOP
// ======================================================

// Loop principal: input, ejes, render y swap.
void Scene::run() {
    while (!window.shouldClose()) {

        pollRotation();
        pollModelSwitching();
        pollRenderModeKeys();
        pollRenderVectorModeKeys();
        pollColorMapChange();
        pollZoom();
        pollSizeChange();
        pollResolutionChange();
        pollDensityChange();
        pollAxesToggles();

        clear(0.25f, 0.25f, 0.25f, 1.0f);

        if (axesVisible) {
            shaderAxes.use();
            shaderAxes.setMat4("uView", m_view);
            shaderAxes.setMat4("uProjection", m_projection);
            axes.draw();
        }

        if (movingAxesVisible) {
            shaderMovingAxes.use();
            applyShader(shaderMovingAxes);
            movingAxes.draw();
        }

        render();

        window.swap();
        window.poll();
    }
}
