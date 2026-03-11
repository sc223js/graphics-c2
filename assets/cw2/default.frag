#version 430

in vec3 v2fNormal;
in vec2 v2fTexCoord; 
in vec3 v2fPosition;
in vec3 v2fKs;
in vec3 v2fKa;
in float v2fShininess;

layout (binding = 0) uniform sampler2D uTexture;

layout( location = 3) uniform vec3 uLightDir; 
layout(location = 4) uniform vec3 uLightDiffuse; 
layout(location = 5) uniform vec3 uSceneAmbient; 
layout (location = 6) uniform vec3 uCameraPos;
layout (location = 7) uniform float uDirLightOn;

layout(location = 8) uniform vec3 uPointLight1Pos;
layout(location = 9) uniform vec3 uPointLight1Color;
layout(location = 10) uniform float uPointLight1On;

layout(location = 11) uniform vec3 uPointLight2Pos;
layout(location = 12) uniform vec3 uPointLight2Color;
layout(location = 13) uniform float uPointLight2On;

layout(location = 14) uniform vec3 uPointLight3Pos;
layout(location = 15) uniform vec3 uPointLight3Color;
layout(location = 16) uniform float uPointLight3On;

layout(location=0) out vec4 oColor;

const float pi = 3.14159265359;

vec3 calculatePointLight(
    vec3 pointLightPosition, 
    vec3 color,
    vec3 v2Position, 
    vec3 normal, 
    vec3 viewDir,             
    vec3 kd, 
    vec3 ks, 
    float alpha
)
{
    vec3 lightDir = pointLightPosition - v2Position;
    float dist = length(lightDir);
    lightDir /= dist;

    float attenuation = 1.0 / (dist * dist);

    vec3 halfwayDir = normalize(lightDir + viewDir);

    float NdotL = max(dot(normal, lightDir), 0.0);
    float HdotN = max(dot(halfwayDir, normal), 0.0);

    float specNorm = (alpha + 2.0) * 0.125;

    vec3 diffuse  = kd * (color / pi) * NdotL;
    vec3 specular = specNorm * ks * color * pow(HdotN, alpha);

    return attenuation * (diffuse + specular);
}

void main()
{
    vec3 normal = normalize(v2fNormal);
    vec3 viewDir = normalize(uCameraPos - v2fPosition);

    // Use texture color as Kd
    vec3 kd = texture(uTexture, v2fTexCoord).rgb;
    vec3 ks = v2fKs;
    // Using texutre for ka 
    vec3 ka =  texture(uTexture, v2fTexCoord).rgb;
    float alpha = v2fShininess;

    // Ambient component
    vec3 result = ka * uSceneAmbient;

    // Directional light
    vec3 lightDir = normalize(uLightDir);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float diffuse = max(dot(normal, lightDir), 0.0);
    float specular = pow(max(dot(normal, halfwayDir), 0.0), alpha);
    result += uDirLightOn * (diffuse * kd + specular * ks) * uLightDiffuse;

    // Point lights
    result += uPointLight1On * calculatePointLight(uPointLight1Pos, uPointLight1Color, v2fPosition, normal, viewDir, kd, ks, alpha);
    result += uPointLight2On * calculatePointLight(uPointLight2Pos, uPointLight2Color, v2fPosition, normal, viewDir, kd, ks, alpha);
    result += uPointLight3On * calculatePointLight(uPointLight3Pos, uPointLight3Color, v2fPosition, normal, viewDir, kd, ks, alpha);

    oColor = vec4(result, 1);
}
