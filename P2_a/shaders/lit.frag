#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoord;

struct Material {
    vec3 baseColor;
    float ambientScale;
    float diffuseScale;
    float specularStrength;
    float shininess;
};

struct DirLight {
    int enabled;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    int enabled;
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    int enabled;
    vec3 position;
    vec3 direction;
    float cutOffCos;
    float outerCutOffCos;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

struct FogSettings {
    int enabled;
    vec3 color;
    float start;
    float end;
};

#define MAX_POINT_LIGHTS 4

uniform vec3 uViewPos;
uniform Material uMaterial;
uniform DirLight uDirLight;
uniform PointLight uPointLights[MAX_POINT_LIGHTS];
uniform SpotLight uSpotLight;
uniform FogSettings uFog;
uniform int uDebugMode; // 0 = lit, 1 = normals, 2 = grayscale

out vec4 FragColor;

vec3 calcDirLight(DirLight light, vec3 N, vec3 V) {
    if (light.enabled == 0) {
        return vec3(0.0);
    }

    vec3 L = normalize(-light.direction);
    float diff = max(dot(N, L), 0.0);

    vec3 R = reflect(-L, N);
    float spec = pow(max(dot(V, R), 0.0), max(uMaterial.shininess, 1.0));

    vec3 ambient  = light.ambient * uMaterial.baseColor * uMaterial.ambientScale;
    vec3 diffuse  = light.diffuse * (diff * uMaterial.diffuseScale) * uMaterial.baseColor;
    vec3 specular = light.specular * (spec * uMaterial.specularStrength);
    return ambient + diffuse + specular;
}

vec3 calcPointLight(PointLight light, vec3 N, vec3 fragPos, vec3 V) {
    if (light.enabled == 0) {
        return vec3(0.0);
    }

    vec3 toLight = light.position - fragPos;
    float dist = length(toLight);
    vec3 L = (dist > 1e-5) ? (toLight / dist) : vec3(0.0, 1.0, 0.0);

    float diff = max(dot(N, L), 0.0);
    vec3 R = reflect(-L, N);
    float spec = pow(max(dot(V, R), 0.0), max(uMaterial.shininess, 1.0));

    float denom = max(
        light.constant + light.linear * dist + light.quadratic * dist * dist,
        1e-5
    );
    float attenuation = 1.0 / denom;

    vec3 ambient  = light.ambient * uMaterial.baseColor * uMaterial.ambientScale;
    vec3 diffuse  = light.diffuse * (diff * uMaterial.diffuseScale) * uMaterial.baseColor;
    vec3 specular = light.specular * (spec * uMaterial.specularStrength);
    return (ambient + diffuse + specular) * attenuation;
}

vec3 calcSpotLight(SpotLight light, vec3 N, vec3 fragPos, vec3 V) {
    if (light.enabled == 0) {
        return vec3(0.0);
    }

    vec3 toLight = light.position - fragPos;
    float dist = length(toLight);
    vec3 L = (dist > 1e-5) ? (toLight / dist) : vec3(0.0, 0.0, -1.0);

    float theta = dot(normalize(-L), normalize(-light.direction));
    float epsilon = max(light.cutOffCos - light.outerCutOffCos, 1e-4);
    float intensity = clamp((theta - light.outerCutOffCos) / epsilon, 0.0, 1.0);

    float diff = max(dot(N, L), 0.0);
    vec3 R = reflect(-L, N);
    float spec = pow(max(dot(V, R), 0.0), max(uMaterial.shininess, 1.0));

    float denom = max(
        light.constant + light.linear * dist + light.quadratic * dist * dist,
        1e-5
    );
    float attenuation = 1.0 / denom;

    vec3 ambient  = light.ambient * uMaterial.baseColor * uMaterial.ambientScale;
    vec3 diffuse  = light.diffuse * (diff * uMaterial.diffuseScale) * uMaterial.baseColor;
    vec3 specular = light.specular * (spec * uMaterial.specularStrength);
    return (ambient + diffuse + specular) * attenuation * intensity;
}

void main() {
    vec3 N = normalize(vNormal);

    if (uDebugMode == 1) {
        FragColor = vec4(N * 0.5 + 0.5, 1.0);
        return;
    }

    vec3 V = normalize(uViewPos - vWorldPos);

    vec3 color = calcDirLight(uDirLight, N, V);
    for (int i = 0; i < MAX_POINT_LIGHTS; ++i) {
        color += calcPointLight(uPointLights[i], N, vWorldPos, V);
    }
    color += calcSpotLight(uSpotLight, N, vWorldPos, V);

    if (uFog.enabled != 0) {
        float viewDist = length(uViewPos - vWorldPos);
        float span = max(uFog.end - uFog.start, 1e-4);
        float fogFactor = clamp((viewDist - uFog.start) / span, 0.0, 1.0);
        color = mix(color, uFog.color, fogFactor);
    }

    if (uDebugMode == 2) {
        float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));
        color = vec3(luma);
    }

    FragColor = vec4(color, 1.0);
}
