#include <tiny_obj_loader.h>
#include <fstream>
#include <iostream>
#include "tools.h"
#include <unordered_map>
namespace my {
bool objReader(std::string path, std::vector<glm::vec3> &pos, std::vector<uint32_t> &indices,
               std::vector<glm::vec3> &norms) {
  std::ifstream file(path);
  if (!file.is_open()) {
    return false;
  }

  tinyobj::attrib_t attr;
  std::vector<tinyobj::shape_t> shapes;
  std::vector<tinyobj::material_t> materials;
  std::string warn, error;
  tinyobj::LoadObj(&attr, &shapes, &materials, &warn, &error, dynamic_cast<std::istream *>(&file));
  if (!warn.empty()) {
    std::cout << "[warn from objloader] : " << warn << '\n';
  }
  if (!error.empty()) {
    std::cout << "[error from objloader] : " << error << '\n';
    return false;
  }

  std::unordered_map<uint32_t, uint32_t> record;

  // load data
  for (size_t i = 0; i < shapes.size(); i++) {
    size_t index_offset = 0;
    for (size_t j = 0; j < shapes[i].mesh.num_face_vertices.size(); j++) {
      size_t z = shapes[i].mesh.num_face_vertices[j];

      for (int w = 0; w < z; w++) {
        tinyobj::index_t index = shapes[i].mesh.indices[index_offset + w];
        // pos
        tinyobj::real_t pos_x = attr.vertices[size_t(index.vertex_index) * 3 + 0];
        tinyobj::real_t pos_y = attr.vertices[size_t(index.vertex_index) * 3 + 1];
        tinyobj::real_t pos_z = attr.vertices[size_t(index.vertex_index) * 3 + 2];

        // norm
        tinyobj::real_t norm_x;
        tinyobj::real_t norm_y;
        tinyobj::real_t norm_z;
        if (index.normal_index >= 0) {
          norm_x = attr.vertices[size_t(index.normal_index) * 3 + 0];
          norm_y = attr.vertices[size_t(index.normal_index) * 3 + 1];
          norm_z = attr.vertices[size_t(index.normal_index) * 3 + 2];
        }

        if (record.find(static_cast<uint32_t>(index.vertex_index)) != record.end()) {
          indices.push_back(record[static_cast<uint32_t>(index.vertex_index)]);
        } else {
          record[static_cast<uint32_t>(index.vertex_index)] = pos.size();
          indices.push_back(pos.size());
          pos.emplace_back(pos_x, pos_y, pos_z);
          if (index.normal_index >= 0)
            norms.emplace_back(norm_x, norm_y, norm_z);
        }
      }
      index_offset += z;
    }
  }
  return true;
}
} // namespace my