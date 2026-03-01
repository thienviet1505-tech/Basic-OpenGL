#include"camera.h"

// Khởi tạo camera với vị trí ban đầu và kích thước cửa sổ
Camera::Camera(int width, int height, glm::vec3 position) {
    Position = position;
    Camera::width = width;
    Camera::height = height;
}

// Cập nhật ma trận camera bằng view và projection matrix, chưa có model matrix vì project này không cần 
void Camera::updateMatrix(float FOVdeg, float nearPlane, float farPlane) {
    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 projection = glm::mat4(1.0f);

    view = glm::lookAt(Position, Position + Orientation, Up); // Tạo ma trận view dựa trên vị trí, hướng và vector up của camera
    projection = glm::perspective(glm::radians(FOVdeg), (float)width / height, nearPlane, farPlane);
    cameraMatrix = projection * view;
}

// Gửi ma trận camera đến shader dưới dạng uniform
void Camera::Matrix(Shader& shader, const char* uniform) {
    shader.Activate();
    updateMatrix(45.0f, 0.1f, 100.0f);
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, uniform), 1, GL_FALSE, glm::value_ptr(cameraMatrix));
}

// Xử lý input từ bàn phím và chuột để di chuyển và quay camera
void Camera::Inputs(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) { // Ấn Space để di chuyển về phía trước  
        Position += speed * Orientation;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) { // Di chuyển sang trái
        Position += speed * -glm::normalize(glm::cross(Orientation, Up));
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) { // Ấn Ctrl bên trái để di chuyển về phía sau 
        Position += speed * -Orientation;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) { // Di chuyển sang phải
        Position += speed * glm::normalize(glm::cross(Orientation, Up));
    }
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) { // Di chuyển lên trên
        Position += speed * Up;
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) { // Di chuyển xuống dưới
        Position += speed * -Up;
    }
    if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){ // Ấn giữ Shift bên trái để tăng tốc độ di chuyển
        speed = 0.004f;
    }
    else if(glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE){
        speed = 0.001f;
    }


    if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) { // khi giữ chuột trái bắt đầu quay camera
      
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN); // Ẩn con trỏ chuột
        
        if(firstClick) { // Nếu đây là lần click đầu tiên, đặt con trỏ chuột vào giữa cửa sổ
            glfwSetCursorPos(window, width / 2, height / 2);
            firstClick = false;
        }

        double mouseX;
        double mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY); // Lấy vị trí hiện tại của con trỏ chuột

        float rotX = sensitivity * (float)(mouseY - (height / 2)) / height; // Tính góc xoay dựa trên khoảng cách của con trỏ chuột so với giữa cửa sổ
        float rotY = sensitivity * (float)(mouseX - (width / 2)) / width;

        glm::vec3 newOrientation = glm::rotate(Orientation, glm::radians(-rotX), glm::normalize(glm::cross(Orientation, Up))); // Tính hướng mới sau khi xoay quanh trục ngang 
        
        if (abs(glm::angle(newOrientation, Up) - glm::radians(90.0f)) <= glm::radians(85.0f)) { // Giới hạn góc quay để tránh bị lật ngược
            Orientation = newOrientation;
        }
        
        Orientation = glm::rotate(Orientation, glm::radians(-rotY), Up);
        
        glfwSetCursorPos(window, width / 2, height / 2); // Đặt lại con trỏ chuột về giữa cửa sổ
    }
    else if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        firstClick = true;
    }
}   