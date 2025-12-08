#version 410 core
layout (location = 0) in vec3 aPos;

out float vY;        // valor escalar

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    vY = aPos.y;  
    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
}
