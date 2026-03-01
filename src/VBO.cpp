#include"VBO.h"

// tạo VBO và tải dữ liệu vertex vào VBO
VBO::VBO(std::vector<Vertex>& vertices) {
    glGenBuffers(1, &ID);  
    glBindBuffer(GL_ARRAY_BUFFER, ID);  
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW); 
}

// gán VBO hiện tại vào GL_ARRAY_BUFFER để sử dụng trong quá trình vẽ
void VBO::Bind() {
    glBindBuffer(GL_ARRAY_BUFFER, ID); 
}

// gỡ Buffer hiện tại khỏi GL_ARRAY_BUFFER, vẫn còn VBO trong VRAM
void VBO::Unbind() {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// xóa VBO khỏi VRAM, giải phóng tài nguyên
void VBO::Delete() {
    glDeleteBuffers(1, &ID);
}

// Hàm để tải dữ liệu vertex từ file .xyz, project này không dùng
// std::vector<Vertex> loadXYZ(const std::string& path)
// {
//     std::vector<Vertex> vertices;
//     std::ifstream file(path);

//     float x, y, z;

//     while (file >> x >> y >> z)
//     {
//         Vertex v;
//         v.position = glm::vec3(x, y, z);
//         vertices.push_back(v);
//     }

//     return vertices;
// }