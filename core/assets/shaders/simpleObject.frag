precision mediump float;

in vec2 fragUV;
in vec3 fragNormal;
in vec4 fragPos;
in vec3 fragColor;

uniform sampler2D uTexture;

out vec4 outColor;

void main() {
    outColor = texture(uTexture, vec2(fragUV.x, 1.0 - fragUV.y));
}