/**
 * @file Scene.h
 * @brief Clase principal que administra la ventana, cámara, shaders, grids, 
 *        campo vectorial, interacción de usuario y ciclo de renderizado.
 */

#ifndef SCENE_H
#define SCENE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Window.h"
#include "Shader.h"
#include "Model.h"
#include "Geometry.h"
#include "models/Grid.h"
#include "models/VectorField.h"

#include <iostream>
#include <vector>
#include <string>

/**
 * @struct Bounds
 * @brief Representa los límites mínimos y máximos del modelo actual.
 */
struct Bounds {
    glm::vec3 minP; ///< Punto mínimo (x,y,z)
    glm::vec3 maxP; ///< Punto máximo (x,y,z)
};

/**
 * @class Scene
 * @brief Controla la ventana, shaders, grids matemáticos, campo vectorial, 
 *        cámara, ejes y el bucle principal de visualización.
 *
 * Esta clase encapsula TODA la lógica del visualizador:
 * - Creación de grids para campos escalares.
 * - Generación del campo vectorial (flechas o glifos).
 * - Render final con cámara ajustable automáticamente.
 * - Controles de usuario para tamaño, resolución, densidad, color maps, etc.
 */
class Scene {

    // Tamaño de ventana
    static const unsigned SCR_WIDTH  = 800;   ///< Ancho de ventana
    static const unsigned SCR_HEIGHT = 600;   ///< Alto de ventana

    // Componentes principales de render
    Window window;
    Shader shader;         ///< Shader para campo escalar (grid)
    Shader shaderVector;   ///< Shader del campo vectorial (flechas/glifos)
    Shader shaderAxes;     ///< Shader para ejes estáticos
    Shader shaderMovingAxes; ///< Shader para ejes dinámicos
    Model axes, movingAxes;

    // Parámetros visuales
    int colorMapMode = 1;   ///< 1=rainbow, 2=viridis, 3=coolwarm
    int vectorMode   = 1;   ///< 1=flechas, 2=glifos

    // Transformaciones
    glm::mat4 m_view;
    glm::mat4 m_projection;
    glm::mat4 m_model = glm::mat4(1.0f);

    // Grids matemáticos
    std::vector<Grid> m_grids;
    std::vector<std::string> m_gridNames;
    int m_currentGrid = 0; ///< Índice del grid activo

    // Campo vectorial asociado al grid actual
    VectorField vectorField;

    // Escalado global
    float modelScale = 1.0f;
    float zoomStep   = 0.05f;

    // Ejes
    float axesLength = 1.0f;
    float movingAxesLength = 1.0f;
    float alpha = 0.55f;

    bool axesVisible = true;
    bool movingAxesVisible = true;

public:

    /**
     * @brief Constructor principal.
     * 
     * Configura ventana, carga shaders, crea ejes y grids matemáticos,
     * posiciona la cámara y habilita OpenGL.
     *
     * @param initialFunction Indica qué grid iniciar (1–3).
     */
    Scene(int initialFunction);

    /**
     * @brief Destructor. Libera todos los VAO/VBO cargados.
     */
    ~Scene();

    /**
     * @brief Ejecuta el loop principal del programa.
     */
    void run();

private:
    // ============================================================
    //      MANEJO DE GRIDS Y CAMPO VECTORIAL
    // ============================================================

    /**
     * @brief Crea los grids matemáticos configurados.
     */
    void loadGrids();

    /// Modifica resolución del grid
    void increaseResolution();
    void decreaseResolution();

    /// Modifica el tamaño físico del grid
    void increaseSize();
    void decreaseSize();

    /// Ajusta densidad (vértices por unidad)
    void increaseDensity();
    void decreaseDensity();

    /// Imprime en consola la cantidad actual de vértices del grid activo
    void printVertexQuantity();

    /**
     * @brief Genera el campo vectorial (flechas o glifos) usando el grid actual.
     */
    void updateVectorField();

    /**
     * @brief Imprime límites y datos del grid activo.
     */
    void printCurrentModelStats();

    /**
     * @brief Recaclula cámara, view/projection y ejes al cambiar de grid.
     */
    void updateCameraToCurrentModel();

    /**
     * @brief Renderiza el campo escalar y el vectorial.
     */
    void render();

    /**
     * @brief Carga matrices al shader dado.
     */
    void applyShader(Shader& s);

    /**
     * @brief Limpia la pantalla.
     */
    void clear(float r, float g, float b, float a);

    /**
     * @brief Calcula límites mínimos y máximos del modelo.
     */
    Bounds computeBounds(const std::vector<float>& verts);

    /**
     * @brief Obtiene min/max Y del grid.
     */
    std::pair<float,float> computeMinMaxY(const std::vector<float>& verts);

    // ============================================================
    //      MANEJO DE INPUT
    // ============================================================

    bool keyPressedOnce(int key, bool& state);

    void pollRotation();
    void pollModelSwitching();
    void pollRenderModeKeys();
    void pollRenderVectorModeKeys();
    void pollColorMapChange();
    void pollZoom();
    void pollSizeChange();
    void pollResolutionChange();
    void pollDensityChange();
    void pollAxesToggles();
};

#endif
