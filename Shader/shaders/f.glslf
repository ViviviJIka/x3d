#version 330 core
in vec3 vNormal;
in vec3 vFragPos;

out vec4 FragColor;

uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform vec3 uViewPos;
uniform vec3 uObjectColor;

void main() {
    vec3 N = normalize(vNormal);
    vec3 L = normalize(-uLightDir);

    float ambientStrength = 0.15f;
    vec3 ambient = ambientStrength * uLightColor;

    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = diff * uLightColor;

    vec3 result = (ambient + diffuse) * uObjectColor;
    FragColor = vec4(result, 1.0);
}