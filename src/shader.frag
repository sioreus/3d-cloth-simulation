#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 clothColor;

void main() {

	vec3 norm = normalize(Normal);
	// Ensure both sides of cloth get lit
	if (!gl_FrontFacing) {
		norm = -norm;
	}

	// Ambient lighting
	vec3 ambient = 0.45 * clothColor;

	// Diffuse Lighting
	vec3 lightDir = normalize(lightPos - FragPos);
	float difference = max(dot(norm, lightDir), 0.0f);
	vec3 diffuse = difference * clothColor;

	// Specular
	vec3 viewDir = normalize(viewPos - FragPos);
	vec3 halfwayDir = normalize(lightDir + viewDir);
	float spec = pow(max(dot(norm, halfwayDir), 0.0f), 32.0);
	vec3 specular = vec3(0.3) * spec;

	FragColor = vec4(ambient + diffuse + specular, 1.0);
}
