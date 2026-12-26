#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

struct Material
{
    sampler2D diffuse;
    sampler2D specular;
    float shininess;
};

struct Light
{
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;

    mat4 lightSpaceMatrix;
};

uniform vec3 viewPos;
uniform Material material;
uniform Light light;
uniform sampler2D lightCookie;

void main()
{
    // 1. Ambient
    vec3 norm = normalize(Normal);
    vec3 ambient = light.ambient * texture(material.diffuse, TexCoord).rgb;

    // 2. Diffuse
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * texture(material.diffuse, TexCoord).rgb;

    // 3. Specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * texture(material.specular, TexCoord).rgb;

    // 4. Spotlight soft cone
    float theta     = dot(lightDir, normalize(-light.direction));
    float epsilon   = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    // 5. Bat-Signal Projector Texture Mapping
    vec4 fragPosLightSpace = light.lightSpaceMatrix * vec4(FragPos, 1.0);
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    vec2 projUV = projCoords.xy * 0.5 + 0.5;

    vec3 projectedColor = vec3(0.0);
    if (fragPosLightSpace.w > 0.0 &&
        projUV.x >= 0.0 && projUV.x <= 1.0 &&
        projUV.y >= 0.0 && projUV.y <= 1.0)
    {
        projectedColor = texture(lightCookie, projUV).rgb;
    }

    // 6. Attenuation
    float distance = length(light.position - FragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

    // Combine
    ambient  *= attenuation;
    diffuse  *= attenuation * intensity * projectedColor;
    specular *= attenuation * intensity * projectedColor;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
