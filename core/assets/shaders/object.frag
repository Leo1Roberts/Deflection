precision mediump float;

in vec2 fragUV;
in vec3 fragNormal;
in vec3 fragColor;

uniform sampler2D uTexture;
uniform vec3 uSunColor;
uniform vec3 uSunDirection;
uniform vec3 uAmbientColor;
uniform vec3 uObjectColor;
uniform float uShininess;
uniform float uAlpha;

out vec4 outColor;

void main() {
    vec3 normal = normalize(fragNormal);

    float ldotn = max(dot(normal, uSunDirection), 0.0);
    vec3 sunComponent = uSunColor * ldotn;

    vec3 viewDir = vec3(0.0, 0.0, 1.0);
    vec3 halfwayDir = normalize(uSunDirection + viewDir);

    float ldoth = max(dot(normal, halfwayDir), 0.0);
    vec3 specular = uSunColor * pow(ldoth, uShininess) * (uShininess + 1.0) / 200.0;

    vec3 diffuseColor = texture(uTexture, vec2(fragUV.x, 1.0 - fragUV.y)).rgb * uObjectColor;

    outColor = vec4(diffuseColor * (uAmbientColor + sunComponent) + specular, uAlpha);
#ifdef GL_ES
    outColor.rgb = pow(outColor.rgb, vec3(1.0/2.2));
#endif
}