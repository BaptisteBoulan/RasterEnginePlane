#version 410 core

layout (location=0) in vec3 vertexPos;
layout (location=1) in vec3 vertexNormal;
layout (location=2) in vec3 vertexColor;

out vec3 fragmentPos;
out vec3 fragmentNormal;
out vec3 globalNormal;
out vec3 fragmentColor;
out vec2 fragmentTexCoo;

out vec4 FragPosLightSpace[4];

uniform sampler2D texture_diffuse;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform int numSuns;
uniform int numLights;
uniform mat4 lightSpaceMatrices[4];



void main() {
    // Position
    vec4 fragmentPos4 = model *  vec4(vertexPos, 1.0);
    fragmentPos = fragmentPos4.xyz;
    gl_Position = projection * view * fragmentPos4;


    // Normal
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    fragmentNormal = normalize(normalMatrix * vertexNormal);

    // Color and texture
    fragmentColor = vertexColor;
    fragmentTexCoo = -vertexPos.xy / 2. +0.5;

    // Calculate position in light's clip space
    for (int i = 0; i < numSuns + numLights; i++)
        FragPosLightSpace[i] = lightSpaceMatrices[i] * model * vec4(vertexPos, 1.0);

}