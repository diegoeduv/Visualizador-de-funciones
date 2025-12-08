#version 410 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in float aMag;

out float vMag;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    vMag = aMag;
    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
}
