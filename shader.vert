#version 330 core
layout(location = 0) in vec3 posicion;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv;

out vec3 FragPos;
out vec3 NormalMundo;
out vec2 TexCoord;

uniform mat4 matrizModelo;
uniform mat4 matrizVista;
uniform mat4 matrizProyeccion;

void main() {
    FragPos = vec3(matrizModelo * vec4(posicion, 1.0));
    NormalMundo = mat3(transpose(inverse(matrizModelo))) * normal;
    TexCoord = uv;
    gl_Position = matrizProyeccion * matrizVista * vec4(FragPos, 1.0);
}
