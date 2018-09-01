#version 330 core

in vec4 Position;
in vec3 Normal;

struct Light {
    //vec3 position;
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

uniform Light light;

out vec4 fragColor;

uniform vec4 baseColor;

void main() {
// ambient
    vec3 ambient = light.ambient * baseColor.rgb;

    // diffuse
    vec3 norm = normalize(Normal);
    // vec3 lightDir = normalize(light.position - FragPos);
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * baseColor.rgb;

    vec3 result = ambient + diffuse;

    fragColor = vec4(result, 1.0);
}
