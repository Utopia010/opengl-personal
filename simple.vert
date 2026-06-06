#version 460 core
layout (location=0) in vec3 pos;
layout (location=1) in vec2 texCoord;
out vec2 m_texCoord;
uniform mat4 view;
uniform mat4 model;
uniform mat4 projection;
void main() {
    m_texCoord = texCoord;
    gl_Position = projection*view*model*vec4(pos, 1);
}