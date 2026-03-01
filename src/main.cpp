#include"mesh.h"

// Kích thước cửa sổ
const unsigned int width = 800;
const unsigned int height = 800;

// Tạo một hình chóp với 5 vertex 
Vertex vertices[] = { 
    //                  x      y      z               r      g      b
    Vertex{glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(1.0f, 0.0f,  0.0f)},
    Vertex{glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0.0f, 0.1f,  0.0f)},
    Vertex{glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3(1.0f, 0.0f,  0.1f)},
    Vertex{glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3(1.0f, 1.0f,  0.0f)},
    Vertex{glm::vec3( 0.0f,  0.8f,  0.0f), glm::vec3(1.0f, 0.1f,  1.0f)},
};

// Tạo một mảng index để xác định các tam giác tạo thành hình chóp
GLuint indices[] = { 
    0, 1, 2, // tam giác 1
    0, 2, 3, // tam giác 2
    0, 1, 4, // tam giác 3
    1, 2, 4, // tam giác 4
    2, 3, 4, // tam giác 5
    3, 0, 4, // tam giác 6
};


int main() {
    
    // Khởi tạo GLFW để tạo cửa sổ 
    glfwInit();  
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);  
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);  
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  

    // Tạo cửa sổ với kích thước đã định và tiêu đề "OpenGL"
    GLFWwindow* window = glfwCreateWindow(width, height, "OpenGL", NULL, NULL);  
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);  

    //Khởi tạo GLAD 
    gladLoadGL();  
    glViewport(0, 0, width, height); 
   
    // Tạo shader từ file vertex và fragment shader
    Shader shaderProgram("default.vert", "default.frag"); 

    // Tải dữ liệu vertex từ file output.xyz và in số lượng điểm để debug, project này không dùng file .xyz nên có thể xóa đoạn này
    // std::vector<Vertex> verts = loadXYZ("F:/Visual_Studio_Code/OpenGL_3D/Resources/output.xyz");
    // std::cout << "So diem: " << verts.size() << std::endl;
    
    // Tạo mesh từ vertex và index đã định nghĩa ở trên
    std::vector<Vertex> verts(vertices, vertices + sizeof(vertices) / sizeof(Vertex));
    std::vector<GLuint> inds(indices, indices + sizeof(indices) / sizeof(GLuint));
    Mesh mesh(verts, inds);
	
    //Bật Depth Testing để ẩn các mặt sau của hình 3D
    glEnable(GL_DEPTH_TEST);  

    // Tạo camera với vị trí ban đầu ở (0, 0, 2) và kích thước cửa sổ đã định
    Camera camera(width, height, glm::vec3(0.0f, 0.0f, 2.0f));  
    
    // Vòng lặp chính của chương trình, chạy cho đến khi người dùng đóng cửa sổ
    while(!glfwWindowShouldClose(window)) { // khi chưa ấn nút X thì chạy while 
       
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);  // Chọn màu để xóa màn hình
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // Xóa color buffer và depth buffer
        
        camera.Inputs(window);
        camera.updateMatrix(45.0f, 0.1f, 100.0f);

        mesh.Draw(shaderProgram, camera);

        glfwSwapBuffers(window); // đổi Front Buffer thành Back Buffer  
        glfwPollEvents(); // Nhận sự kiện từ người dùng (chuột, bàn phím,...)
    }


    
    shaderProgram.Delete();
    glfwDestroyWindow(window); // Xóa cửa sổ khỏi bộ nhớ.
    glfwTerminate(); // Tắt toàn bộ GLFW.
    return 0;
}
 
