#version 330 core
in vec3 FragPos;
in vec3 NormalMundo;
in vec2 TexCoord;

out vec4 ColorFinal;

uniform sampler2D texturaModelo;
uniform vec3 posCamara;
uniform bool luzAzulActiva;
uniform int materialActivo;

// Variable para activar o desactivar el shader.
uniform bool usarShaderCompleto;

// Funciones para calcular la iluminación.

vec3 calcularLuz(vec3 posLuz, vec3 colorLuz, vec3 normal, vec3 vistaDir, vec3 colorTex, vec3 coefDifuso, vec3 coefEspecular, float brillo, vec3 fragPos) {
    vec3 luzDir = normalize(posLuz - fragPos);
    float diff = max(dot(normal, luzDir), 0.0);
    vec3 halfDir = normalize(luzDir + vistaDir);
    float espec = pow(max(dot(normal, halfDir), 0.0), brillo);
    return (coefDifuso * colorTex * colorLuz * diff) + (coefEspecular * colorLuz * espec);
}

void main() {

    // Comprobamos si el shader está activado, sino se muestra el modelo sin textura ni iluminación.

    if (usarShaderCompleto){

        vec3 coefAmbiental, coefDifuso, coefEspecular;
        float brillo;
        if (materialActivo == 0) {
            coefAmbiental = vec3(0.0); coefDifuso = vec3(0.5); coefEspecular = vec3(0.7); brillo = 32.0;
        } else {
            coefAmbiental = vec3(0.23125); coefDifuso = vec3(0.2775); coefEspecular = vec3(0.773911); brillo = 89.6;
        }

        vec3 colorTex = texture(texturaModelo, TexCoord).rgb;
        vec3 normal = normalize(NormalMundo);
        vec3 vistaDir = normalize(posCamara - FragPos);

        // Componente Ambiental
        vec3 resultado = coefAmbiental * colorTex;

        // Luz Blanca.
        resultado += calcularLuz(vec3(50.0, 50.0, 50.0), vec3(0.8, 0.8, 0.8), normal, vistaDir, colorTex, coefDifuso, coefEspecular, brillo, FragPos);

        // Luz Azul.
        if (luzAzulActiva) {
            resultado += calcularLuz(vec3(-50.0, 20.0, 50.0), vec3(0.1, 0.1, 0.9), normal, vistaDir, colorTex, coefDifuso, coefEspecular, brillo, FragPos);
        }

        ColorFinal = vec4(resultado, 1.0);

    }
    else{

        ColorFinal = vec4(0.3, 0.2, 0.4, 1.0);
    }


}
