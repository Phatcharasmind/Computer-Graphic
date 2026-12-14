#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader_s.h"

#include <iostream>

// ประกาศฟังก์ชัน Callback ต่างๆ
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// camera (เพิ่มตัวแปรควบคุมมุมกล้องที่ต้องใช้ใน mouse_callback)
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

bool firstMouse = true;
float yaw = -90.0f;	// หมุนซ้าย-ขวา
float pitch = 0.0f;	// ก้ม-เงย
float lastX = 800.0f / 2.0f;
float lastY = 600.0f / 2.0f;
float fov = 45.0f;

// timing
float deltaTime = 0.0f;	// เวลาเฉลี่ยระหว่างเฟรมปัจจุบันกับเฟรมก่อนหน้า
float lastFrame = 0.0f;

int main()
{
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // บอกให้ GLFW ซ่อนและล็อกตำแหน่งเมาส์ไว้กลางจอ
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: โหลด function pointers ของ OpenGL ทั้งหมด
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // เปิดใช้งาน Depth Test สำหรับการแสดงผล 3 มิติเชิงลึก
    glEnable(GL_DEPTH_TEST);

    // สร้างและคอมไพล์ Shader Program ของเรา
    Shader ourShader("vertex.glsl", "fragment.glsl");

    // กำหนดข้อมูลจุด Vertex (พิกัด 3D XYZ และพิกัด Texture UV) สำหรับพีระมิด
    float vertices[] = {
          0.0f,  0.5f,  0.0f,   0.5f, 1.0f,
         -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
          0.5f, -0.5f,  0.5f,   1.0f, 0.0f,

          0.0f,  0.5f,  0.0f,   0.5f, 1.0f,
          0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
          0.0f, -0.5f, -0.5f,   1.0f, 0.0f,

          0.0f,  0.5f,  0.0f,   0.5f, 1.0f,
          0.0f, -0.5f, -0.5f,   0.0f, 0.0f,
         -0.5f, -0.5f,  0.5f,   1.0f, 0.0f,

         -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
          0.0f, -0.5f, -0.5f,   1.0f, 0.0f,
          0.5f, -0.5f,  0.5f,   0.5f, 1.0f
    };

    // พิกัดในโลก 3 มิติของพีระมิดทั้ง 20 อัน
     // พิกัดในโลก 3 มิติของพีระมิดทั้งหมด 30 อัน
    glm::vec3 pyramidPositions[30] = {
        // แถวที่ 1 (ระยะใกล้ / Z ตื้น)
        glm::vec3(0.0f,  0.0f,   0.0f),
        glm::vec3(3.5f,  1.0f,  -2.0f),
        glm::vec3(-3.5f, -1.0f,  -2.0f),
        glm::vec3(1.5f, -3.0f,  -3.0f),
        glm::vec3(-2.0f,  3.0f,  -3.0f),
        glm::vec3(3.0f, -1.0f,  -4.0f),
        glm::vec3(-3.0f,  1.5f,  -5.0f),

        // แถวที่ 2 (ระยะกลาง)
        glm::vec3(4.5f, -2.0f,  -7.0f),
        glm::vec3(-4.5f,  2.0f,  -7.0f),
        glm::vec3(0.0f,  4.0f,  -8.0f),
        glm::vec3(2.0f,  1.5f,  -9.0f),
        glm::vec3(-2.5f, -3.5f,  -9.0f),
        glm::vec3(5.5f,  0.0f, -10.0f),
        glm::vec3(-5.5f, -1.0f, -11.0f),

        // แถวที่ 3 (ระยะไกล)
        glm::vec3(-5.0f, -1.0f, -12.0f),
        glm::vec3(5.0f,  3.0f, -12.0f),
        glm::vec3(1.0f, -4.0f, -13.0f),
        glm::vec3(-1.5f,  4.5f, -14.0f),
        glm::vec3(3.5f, -1.5f, -15.0f),
        glm::vec3(-3.5f, -4.0f, -16.0f),
        glm::vec3(0.0f,  2.0f, -16.5f),

        // แถวที่ 4 (ระยะไกลมาก / ด้านหลังสุด)
        glm::vec3(-3.0f,  1.0f, -17.0f),
        glm::vec3(0.0f, -2.5f, -18.0f),
        glm::vec3(4.0f,  2.0f, -19.0f),
        glm::vec3(-4.5f, -3.0f, -20.0f),
        glm::vec3(2.0f,  4.0f, -21.0f),
        glm::vec3(-6.0f,  3.0f, -22.0f),
        glm::vec3(6.0f, -2.5f, -23.0f),
        glm::vec3(-1.0f, -5.0f, -24.0f),
        glm::vec3(1.0f,  5.0f, -25.0f)
    };


    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // กำหนด Attribute ของตำแหน่ง (Position) -> ช่องที่ 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // กำหนด Attribute ของพื้นผิว (Texture Coordinate) -> ช่องที่ 1
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // โหลดและสร้าง Texture 
    unsigned int texture1;
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);

    // ตั้งค่าพารามิเตอร์การห่อหุ้มและการกรองพื้นผิว (Wrapping & Filtering)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // พลิกแกน Y ของภาพให้ตรงกับระบบของ OpenGL
    unsigned char* data = stbi_load("Wood.jpg", &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture: Wood.jpg" << std::endl;
    }
    stbi_image_free(data);

    ourShader.use();
    ourShader.setInt("texture1", 0);

    // 🔄 ลูปการเรนเดอร์ (Render Loop) - เติมส่วนที่ขาดหายไปจนจบโปรแกรม
    while (!glfwWindowShouldClose(window))
    {
        // คำนวณความเร็วในการเคลื่อนที่ตามเวลาจริง (Delta Time)
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // รับค่าปุ่มกดอินพุต
        processInput(window);

        // สั่งเคลียร์หน้าจอและล้างบัฟเฟอร์ความลึก
        glClearColor(1.0f, 0.71f, 0.75f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // เรียกใช้ Texture ลายไม้
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);

        // เปิดใช้งานคอมไพล์ชาร์เดอร์
        ourShader.use();

        // คำนวณ Projection Matrix (ปรับเปลี่ยนตามมุมมอง FOV เผื่อลูกกลิ้งเมาส์ขยายเข้าออก)
        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        ourShader.setMat4("projection", projection);

      
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        ourShader.setMat4("view", view);

       
        glBindVertexArray(VAO);
        for (unsigned int i = 0; i < 30; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, pyramidPositions[i]);
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            ourShader.setMat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 12); // วาด 4 ด้าน ด้านละ 3 จุด = 12 จุด
        }

        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;
}


void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float cameraSpeed = static_cast<float>(2.5 * deltaTime);
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}


void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f; 
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}


void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset;
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f;
}
