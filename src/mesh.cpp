#include"mesh.h"

// Setup VAO, VBO, EBO 
Mesh::Mesh(std::vector<Vertex>& vertices, std::vector<GLuint>& indices){
    Mesh::vertices = vertices;
    Mesh::indices = indices;

    VAO.Bind();
    VBO VBO(vertices);
    EBO EBO(indices);
    VAO.LinkAttrib(VBO, 0, 3, GL_FLOAT, sizeof(Vertex), (void*)0);
    VAO.LinkAttrib(VBO, 1, 3, GL_FLOAT, sizeof(Vertex), (void*)(3 * sizeof(float)));
    VAO.Unbind();
    VBO.Unbind();
    EBO.Unbind();
}

// Kích hoạt shader, gán VAO và vẽ sử dụng glDrawElements
void Mesh::Draw(Shader& shader, Camera& camera){
    shader.Activate();
    VAO.Bind();
    
    camera.Matrix(shader, "camMatrix");
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}