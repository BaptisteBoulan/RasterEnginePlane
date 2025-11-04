#version 410 core

in vec3 fragmentPos;
in vec3 fragmentNormal;
in vec3 fragmentColor;
in vec2 fragmentTexCoo;

in vec4 FragPosLightSpace[4];

out vec4 screenColor;

uniform vec3 cameraPos;
uniform sampler2D shadowMaps[4];

vec3 ambientLight =0.1* vec3(1.0, 0.9, 0.8);
vec3 clearColor = vec3(0.2f, 0.4f, 0.7f);

struct Sun {
    vec3 pos;
    vec3 color;
    float intensity;
};

struct Spot {
    vec3 pos;
    vec3 forwards;
    vec3 color;
    float intensity;
    float cosAngle;
};


struct Mat {
    float diff;
    float spec;
    float exponent;
};

uniform Mat material;

uniform int numLights;
uniform Spot lights[16];

uniform int numSuns;
uniform Sun suns[16];

int convoSize = 3;

float calculateShadow(int i) {
    vec3 projCoords = FragPosLightSpace[i].xyz / FragPosLightSpace[i].w;
    projCoords = projCoords * 0.5 + 0.5;
    if (projCoords.z > 1.0)
        return 0.0;

    float bias = 0.005;
    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMaps[i], 0);

    // Convolution to blur the shadow a little
    for(int x = -convoSize; x <= convoSize; x++) {
        for(int y = -convoSize; y <= convoSize; y++) {
            float closestDepth = texture(shadowMaps[i], projCoords.xy + vec2(x, y) * texelSize).x;
            float currentDepth = projCoords.z;
            shadow += (currentDepth - bias > closestDepth) ? 1.0 : 0.0;
        }
    }

    shadow /= pow(2 * float(convoSize) + 1, 2.0);
    return shadow;
}


void main() {
    vec3 N = normalize(fragmentNormal);
    vec3 ambient = ambientLight * fragmentColor;

    vec3 finalColor = ambient;
    vec3 viewVect = cameraPos - fragmentPos;
    vec3 viewDir = normalize(viewVect);
    float distanceToCamera = length(viewVect);

    // Spot Lights
    for (int i = 0; i < numLights; i++) {
        Spot light = lights[i];
        vec3 lightRay = light.pos - fragmentPos;
        vec3 lightDir = normalize(lightRay);
        float lightCosAngle = (dot(-lightDir, normalize(light.forwards)) - light.cosAngle) / (1 - light.cosAngle);
        if (lightCosAngle >= 0) {

            float shadow = calculateShadow(i + numSuns);
            float distance = length(lightRay);
            float attenuation = 1.0 / (distance * distance);

            // Diffuse
            float diff = max(dot(N, lightDir), 0.0);
            vec3 diffuseComponent = material.diff * diff * light.color * light.intensity * attenuation;

            // Specular
            vec3 viewDir = normalize(viewVect);
            vec3 reflectDir = reflect(-lightDir, N);
            float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.exponent);
            vec3 specularComponent = material.spec * spec * light.color * light.intensity * attenuation;

            finalColor += pow(lightCosAngle, 0.99) * (1.0 - shadow) * (diffuseComponent + specularComponent);
        }
    }


    // Point Suns
    for (int i = 0; i < numSuns; i++) {
        float shadow = calculateShadow(i);
        Sun sun = suns[i];
        vec3 sunDir = normalize(sun.pos);

        // Diffuse
        float diff = max(dot(N, sunDir), 0.0);
        vec3 diffuseComponent = fragmentColor * material.diff * diff * sun.color * sun.intensity;

        // Specular
        vec3 viewDir = normalize(viewVect);
        vec3 reflectDir = reflect(-sunDir, N);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.exponent);
        vec3 specularComponent = material.spec * spec * sun.color * sun.intensity ;

        finalColor += (1.0 - shadow) * (diffuseComponent + specularComponent);
    }

    float fog = min(pow(distanceToCamera / 300.0, 2.0), 1.0);

    finalColor = (1.0 - fog) * finalColor + fog * clearColor;

    screenColor = vec4(finalColor, 1.0);
}
