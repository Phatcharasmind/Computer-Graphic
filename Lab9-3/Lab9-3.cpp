
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader_s.h"

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);

    // build and compile our shader zprogram
    // ------------------------------------
    Shader ourShader("vertex.glsl", "fragment.glsl");

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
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
    // world space positions of our cubes
    glm::vec3 pyramidPositions[20] = {
        // โซนที่ 1: ระยะใกล้ (Z: -2.5f ถึง -5.5f) - กระจาย 5 ทิศทางหลัก
        glm::vec3(0.0f,   2.2f,  -2.5f),   // 1. ทิศ 12 นาฬิกา (บน)
        glm::vec3(2.5f,   0.8f,  -3.2f),   // 2. ทิศ 2 นาฬิกา (ขวาบน)
        glm::vec3(2.0f,  -1.8f,  -4.0f),   // 3. ทิศ 4 นาฬิกา (ขวาล่าง)
        glm::vec3(-2.0f,  -1.8f,  -4.8f),   // 4. ทิศ 8 นาฬิกา (ซ้ายล่าง)
        glm::vec3(-2.5f,   0.8f,  -5.5f),   // 5. ทิศ 10 นาฬิกา (ซ้ายบน)

        // โซนที่ 2: ระยะกลางตื้น (Z: -6.5f ถึง -10.0f) - สลับมุมไม่ให้ตรงกับแถวหน้า
        glm::vec3(0.0f,  -3.0f,  -6.5f),   // 6. ทิศ 6 นาฬิกา (ล่าง)
        glm::vec3(3.8f,  -1.2f,  -7.3f),   // 7. ทิศ 3 นาฬิกา (ขวา)
        glm::vec3(3.2f,   2.5f,  -8.2f),   // 8. ทิศ 1 นาฬิกา (ขวาบนสูง)
        glm::vec3(-3.2f,   2.5f,  -9.0f),   // 9. ทิศ 11 นาฬิกา (ซ้ายบนสูง)
        glm::vec3(-4.0f,  -1.2f, -10.0f),   // 10. ทิศ 9 นาฬิกา (ซ้าย)

        // โซนที่ 3: ระยะกลางไกล (Z: -11.0f ถึง -15.0f) - ขยาย X, Y ตาม Perspective
        glm::vec3(1.5f,   4.0f, -11.0f),   // 11. บนขวา
        glm::vec3(5.0f,   1.5f, -12.0f),   // 12. ขวาไกล
        glm::vec3(3.5f,  -3.8f, -13.0f),   // 13. ล่างขวาไกล
        glm::vec3(-3.5f,  -3.8f, -14.0f),   // 14. ล่างซ้ายไกล
        glm::vec3(-5.0f,   1.5f, -15.0f),   // 15. ซ้ายไกล

        // โซนที่ 4: ระยะไกลสุด (Z: -16.2f ถึง -21.0f) - กระจายขอบนอกสุดของหน้าจอ
        glm::vec3(-1.5f,   4.8f, -16.2f),   // 16. บนซ้ายสูง
        glm::vec3(6.2f,  -2.2f, -17.5f),   // 17. มุมขวาล่างสุด
        glm::vec3(5.2f,   4.2f, -18.8f),   // 18. มุมขวาบนสุด
        glm::vec3(-5.2f,   4.2f, -20.0f),   // 19. มุมซ้ายบนสุด
        glm::vec3(-6.2f,  -2.2f, -21.0f)    // 20. มุมซ้ายล่างสุด
    };
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


    // load and create a texture 
    // -------------------------
    unsigned int texture1;
    // texture 1
    // ---------
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load image, create texture and generate mipmaps
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // tell stb_image.h to flip loaded texture's on the y-axis.
    unsigned char* data = stbi_load("Soil.jpg", &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
    //// texture 2
    //// ---------
    //glGenTextures(1, &texture2);
    //glBindTexture(GL_TEXTURE_2D, texture2);
    //// set the texture wrapping parameters
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    //// set texture filtering parameters
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //// load image, create texture and generate mipmaps
    //data = stbi_load(FileSystem::getPath("resources/textures/awesomeface.png").c_str(), &width, &height, &nrChannels, 0);
    //if (data)
    //{
    //    // note that the awesomeface.png has transparency and thus an alpha channel, so make sure to tell OpenGL the data type is of GL_RGBA
    //    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    //    glGenerateMipmap(GL_TEXTURE_2D);
    //}
    //else
    //{
    //    std::cout << "Failed to load texture" << std::endl;
    //}
    //stbi_image_free(data);

    // tell opengl for each sampler to which texture unit it belongs to (only has to be done once)
    // -------------------------------------------------------------------------------------------
    ourShader.use();
    ourShader.setInt("texture1", 0);
    //ourShader.setInt("texture2", 1);


    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(1.0f, 0.41f, 0.71f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // also clear the depth buffer now!

        // bind textures on corresponding texture units
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);
        //glActiveTexture(GL_TEXTURE1);
        //glBindTexture(GL_TEXTURE_2D, texture2);

        // activate shader
        ourShader.use();

        // create transformations
        glm::mat4 view = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(60.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 1.0f, 100.0f);
        view = glm::translate(view, glm::vec3(1.0f, 0.0f, -3.0f));
        // pass transformation matrices to the shader
        ourShader.setMat4("projection", projection); // note: currently we set the projection matrix each frame, but since the projection matrix rarely changes it's often best practice to set it outside the main loop only once.
        ourShader.setMat4("view", view);

        // render boxes
        glBindVertexArray(VAO);
        for (unsigned int i = 0; i < 20; i++)
        {
            // calculate the model matrix for each object and pass it to shader before drawing
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, pyramidPositions[i]);
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(0.0f, 0.3f, 0.5f));
            ourShader.setMat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 12);
        }

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}