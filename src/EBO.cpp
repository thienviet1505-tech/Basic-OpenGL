#include"EBO.h"

// Tạo EBO và tải dữ liệu index vào EBO
EBO::EBO(std::vector<GLuint>& indices) {
    glGenBuffers(1, &ID);  
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);  
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);  
}

// gán EBO hiện tại vào GL_ELEMENT_ARRAY_BUFFER để sử dụng trong quá trình vẽ
void EBO::Bind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
}

// gỡ Buffer hiện tại khỏi GL_ELEMENT_ARRAY_BUFFER, vẫn còn EBO trong VRAM
void EBO::Unbind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

// xóa EBO khỏi VRAM, giải phóng tài nguyên
void EBO::Delete() {
    glDeleteBuffers(1, &ID);
}