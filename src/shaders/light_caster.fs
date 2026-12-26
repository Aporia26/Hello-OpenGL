#version 330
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
    vec3 diffuse;
    vec3 specular;
    vec3 ambient;

    vec3 position;
    vec3 direction;
    float cutoff;
    float outercutoff;
    float constant;
    float linear;
    float quadratic;
};

uniform vec3 viewPos;
uniform Material material;
uniform Light light;

void main()
{
    //ambient
    vec3 norm = normalize(Normal);
    vec3 ambient = light.ambient * texture(material.diffuse, TexCoord).rgb;
    
    //diffuse
   // vec3 LightDir = normalize(-light.direction);        for directional light
    //float diff = max(dot(norm, LightDir), 0.0);

    vec3 LightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, LightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * texture(material.diffuse, TexCoord).rgb;

    //specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-LightDir, norm); 
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * texture(material.specular, TexCoord).rgb;

    //spotlight
    float theta = dot(LightDir, normalize(-light.direction));
    float epsilon = (light.cutoff - light.outercutoff);
    float intensity = clamp((theta - light.outercutoff)/epsilon, 0.0, 1.0);
    diffuse  *= intensity;
    specular *= intensity;

    //attenuation
    float distance = length(light.position - FragPos); 
    float attenuation = 1.0/(light.constant + light.linear*distance + light.quadratic*(distance*distance));

    //transform
    ambient  *= attenuation;  
    diffuse   *= attenuation;
    specular *= attenuation;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}