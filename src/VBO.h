#ifndef VBO_CLASS_H
#define VBO_CLASS_H

#include<glm/glm.hpp>
#include<glad/glad.h>
#include<vector>

// Tạo một struct để lưu trữ thông tin về một vertex
struct Vertex{
    glm::vec3 position;
    glm::vec3 color;
};

// Hàm để tải dữ liệu vertex từ file .xyz và thư viện hỗ trợ, project này không dùng
// #include <fstream>
// #include <sstream>
// std::vector<Vertex> loadXYZ(const std::string& path);

class VBO
{
    public:
        GLuint ID;
        VBO(std::vector<Vertex>& vertices);
        void Bind();
        void Unbind();
        void Delete();
};

#endif