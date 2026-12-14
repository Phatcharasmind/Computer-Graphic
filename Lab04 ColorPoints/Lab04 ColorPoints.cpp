#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aColor;\n"
"out vec3 ourColor;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos, 1.0);\n"
"   ourColor = aColor;\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"in vec3 ourColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(ourColor, 1.0f);\n"
"}\n\0";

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
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Computer Graphic Lab04 ColorPionts", NULL, NULL);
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

    // build and compile our shader program
    // ------------------------------------
    // vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    // fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    // check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    // link shaders
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // check for linking errors
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    float vertices[] = {
     -0.30f, -0.80f, 0.0f,  1.0f, 0.0f, 0.0f, // แดง
     -0.30f, -0.70f, 0.0f,  1.0f, 0.3f, 0.0f,
     -0.30f, -0.60f, 0.0f,  1.0f, 0.5f, 0.0f, // ส้ม
     -0.30f, -0.50f, 0.0f,  1.0f, 0.7f, 0.0f,
     -0.30f, -0.40f, 0.0f,  1.0f, 1.0f, 0.0f, // เหลือง
     -0.30f, -0.30f, 0.0f,  0.7f, 1.0f, 0.0f,
     -0.30f, -0.20f, 0.0f,  0.5f, 1.0f, 0.0f, // เขียวตองอ่อน
     -0.30f, -0.10f, 0.0f,  0.3f, 1.0f, 0.0f,
     -0.30f,  0.00f, 0.0f,  0.0f, 1.0f, 0.0f, // เขียวสด
     -0.30f,  0.10f, 0.0f,  0.0f, 1.0f, 0.3f,
     -0.30f,  0.20f, 0.0f,  0.0f, 1.0f, 0.5f, // เขียวมิ้นต์
     -0.30f,  0.30f, 0.0f,  0.0f, 1.0f, 0.7f,
     -0.30f,  0.40f, 0.0f,  0.0f, 1.0f, 1.0f, // ฟ้า (Cyan)
     -0.30f,  0.50f, 0.0f,  0.0f, 0.7f, 1.0f,
     -0.30f,  0.60f, 0.0f,  0.0f, 0.5f, 1.0f, // ฟ้าอมน้ำเงิน
     -0.30f,  0.70f, 0.0f,  0.0f, 0.3f, 1.0f,
     -0.30f,  0.80f, 0.0f,  0.0f, 0.0f, 1.0f, // น้ำเงิน

     
     -0.20f,  0.80f, 0.0f,  0.2f, 0.0f, 1.0f,
     -0.10f,  0.80f, 0.0f,  0.4f, 0.0f, 1.0f, // ม่วงน้ำเงิน
      0.00f,  0.80f, 0.0f,  0.5f, 0.0f, 1.0f,
      0.10f,  0.80f, 0.0f,  0.6f, 0.0f, 1.0f, // ม่วงสด
      0.20f,  0.80f, 0.0f,  0.7f, 0.0f, 1.0f,
      0.30f,  0.80f, 0.0f,  0.8f, 0.0f, 1.0f, // ม่วงอมชมพู
      0.40f,  0.80f, 0.0f,  1.0f, 0.0f, 1.0f, // ชมพูสด 

      
      -0.20f,  0.20f, 0.0f,  0.0f,  0.8f, 0.6f,
      -0.10f,  0.20f, 0.0f,  0.0f,  0.9f, 0.4f, // เขียวอมฟ้า
       0.00f,  0.20f, 0.0f,  0.2f,  0.9f, 0.2f,
       0.10f,  0.20f, 0.0f,  0.5f,  0.9f, 0.0f, // เขียวอมเหลือง
       0.20f,  0.20f, 0.0f,  0.8f,  0.8f, 0.0f, // เหลืองมัสตาร์ด

    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    // glBindVertexArray(0);

    // as we only have a single shader, we could also just activate our shader once beforehand if we want to 
    glUseProgram(shaderProgram);

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(1.0f, 0.71f, 0.76f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // render the triangle
        glBindVertexArray(VAO);
        glPointSize(42.0f);            
        glDrawArrays(GL_POINTS, 0, 28); 



        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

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