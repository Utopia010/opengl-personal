#version 460 core

out vec4 fragColor;
uniform sampler2D texture1;
in vec2 m_texCoord;
void main() {
    fragColor = texture(texture1, m_texCoord);
    if(fragColor.w < 0.1) discard;
}