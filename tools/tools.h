#include <string>
#include <vector>
#include <glm/glm.hpp>
namespace my {
bool objReader(std::string path, std::vector<glm::vec3> &pos, std::vector<uint32_t> &indices,
               std::vector<glm::vec3> &norms);
bool readFile(std::string path, std::string &res);
bool ShaderProgram(unsigned int &program, std::string vertexPath, std::string fragPath);
}; // namespace my