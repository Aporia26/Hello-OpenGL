 #version 330 core
 /* out vec4 FragColor;
 
 in vec3 FragPos;
 in vec3 Normal;
 in vec2 TexCoords;
 
 uniform sampler2D texture_diffuse1;
 uniform sampler2D texture_specular1;
 
 struct PointLight {
     vec3 position;
     vec3 ambient;
     vec3 diffuse;
     vec3 specular;
 
     vec3 color;
 
     float constant;
     float linear;
     float quadratic;
 };
 
 uniform vec3 viewPos;
 uniform PointLight light;
 
 void main()
 {
     vec3 albedo = texture(texture_diffuse1, TexCoords).rgb;
     // Fallback to 0.35 specular sheen if the .glb uses PBR roughness instead of a legacy specular map
     float specTex = texture(texture_specular1, TexCoords).r;
     vec3 specMap = (specTex > 0.0) ? vec3(specTex) : vec3(0.35);
 
     // 1. Ambient
     vec3 ambient = light.ambient * albedo;
 
     // 2. Diffuse
     vec3 norm = normalize(Normal);
     vec3 lightDir = normalize(light.position - FragPos);
     float diff = max(dot(norm, lightDir), 0.0);
     vec3 diffuse = light.diffuse * diff * albedo;
 
     // 3. Specular
     vec3 viewDir = normalize(viewPos - FragPos);
     vec3 reflectDir = reflect(-lightDir, norm);
     float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
     vec3 specular = light.specular * spec * specMap;
 
     // 4. Attenuation
     float distance = length(light.position - FragPos);
     float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
 
        //light color
    // ambient  = light.ambient  * light.color * albedo;
    // diffuse  = light.diffuse  * light.color * diff * albedo;
     specular = light.specular * light.color * spec * specMap;
 
     vec3 result = (ambient + diffuse + specular) * attenuation;
     FragColor = vec4(result, 1.0);
 }
 */

out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D texture_diffuse1;

void main()
{
    FragColor = texture(texture_diffuse1, TexCoords);
}
