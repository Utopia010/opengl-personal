#include <tiny_obj_loader.h>
#include <glad/glad.h>
#include "tools.h"
#include <iostream>

namespace my {
bool ShaderProgram(unsigned int& program, std::string vertexPath, std::string fragPath) {
  std::string vertexSource, fragSource;
  if (!readFile(vertexPath, vertexSource) || !readFile(fragPath, fragSource)) {
    std::cout << "[WARNING] : [SHADER] : [SOURCE] : [FILE] : [OPEN]\n"
              << "[path]" << vertexPath << " && " << fragPath << std::endl;
    return false;
  }
  GLuint vertexShader, fragShader;
  vertexShader = glCreateShader(GL_VERTEX_SHADER);
  fragShader = glCreateShader(GL_FRAGMENT_SHADER);
  const char *vertexSourceTemp = vertexSource.c_str();
  const char *fragSourceTemp = fragSource.c_str();
  glShaderSource(vertexShader, 1, &vertexSourceTemp, nullptr);
  glShaderSource(fragShader, 1, &fragSourceTemp, nullptr);

  int success;
  char buf[512] = {0};
  glCompileShader(vertexShader);
  glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(vertexShader, 512, nullptr, buf);
    std::cout << "[WARNING] : [SHADER] : [VERTEX] : [COMPILE] : [FAILURE]\n" << buf << '\n';
    return false;
  }
  glCompileShader(fragShader);
  glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(fragShader, 512, nullptr, buf);
    std::cout << "[WARNING] : [SHADER] : [FRAGMENT] : [COMPILE] : [FAILURE]\n" << buf << '\n';
    return false;
  }

  program = glCreateProgram();
  glAttachShader(program, vertexShader);
  glAttachShader(program, fragShader);
  glLinkProgram(program);
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(program, 512, nullptr, buf);
    std::cout << "[WARNING] : [SHADER] : [PROGRAM] : [COMPILE] : [FAILURE]\n" << buf << '\n';
    return false;
  }

  glDeleteShader(vertexShader);
  glDeleteShader(fragShader);
  return true;
}
} // namespace my