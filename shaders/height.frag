#version 410 core

in float vY;
out vec4 FragColor;

uniform float uMinY;
uniform float uMaxY;
uniform int uColorMap;

vec3 rainbow(float val){
    float dx = 0.8;
    float f = clamp(val,0.0,1.0);
    float g = (6.0 - 2.0*dx) * f + dx;

    vec3 color = vec3(1.0);
    color.r = max(0,(3.0- abs(g-4.0) - abs(g-5.0)) / 2.0);
    color.g = max(0,(4.0- abs(g-2.0) - abs(g-4.0)) / 2.0);
    color.b = max(0,(3.0- abs(g-1.0) - abs(g-2.0)) / 2.0);
    return color;
}

vec3 viridis(float t){
    const vec3 c0 = vec3(0.267, 0.004, 0.329);
    const vec3 c1 = vec3(0.255, 0.267, 0.530);
    const vec3 c2 = vec3(0.206, 0.372, 0.553);
    const vec3 c3 = vec3(0.153, 0.471, 0.557);
    const vec3 c4 = vec3(0.122, 0.566, 0.550);
    const vec3 c5 = vec3(0.137, 0.659, 0.518);
    const vec3 c6 = vec3(0.267, 0.749, 0.441);
    const vec3 c7 = vec3(0.478, 0.821, 0.318);
    const vec3 c8 = vec3(0.741, 0.873, 0.150);
    const vec3 c9 = vec3(0.993, 0.906, 0.144);

    float x = clamp(t, 0.0, 1.0) * 9.0;
    int idx = int(floor(x));
    float frac = x - float(idx);

    if(idx == 0) return mix(c0, c1, frac);
    if(idx == 1) return mix(c1, c2, frac);
    if(idx == 2) return mix(c2, c3, frac);
    if(idx == 3) return mix(c3, c4, frac);
    if(idx == 4) return mix(c4, c5, frac);
    if(idx == 5) return mix(c5, c6, frac);
    if(idx == 6) return mix(c6, c7, frac);
    if(idx == 7) return mix(c7, c8, frac);
    return mix(c8, c9, frac);
}

vec3 coolwarm(float t){
    t = clamp(t, 0.0, 1.0);

    vec3 cold = vec3(0.23, 0.30, 0.75);  // azul
    vec3 warm = vec3(0.87, 0.31, 0.24);  // rojo

    return mix(cold, warm, t);
}


void main() {
    vec3 col;
    float t = (vY - uMinY) / (uMaxY - uMinY); // NORMALIZADO

    if (uColorMap == 1)
        col = rainbow(t);
    else if (uColorMap == 2)
        col = viridis(t);
    else if (uColorMap == 3)
        col = coolwarm(t);
    FragColor = vec4(col, 1.0);
}
