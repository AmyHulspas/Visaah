#include <VisaahFramework/renderer.h>

Renderer::Renderer() {
}

Renderer::~Renderer() {
}

void Renderer::initialize() {
    //Initialize and configure glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //Create a window usuing glfw
    this->_window = glfwCreateWindow(screenWidth, screenHeight, "Visaah", NULL, NULL);
    if (this->_window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(this->_window);
    glfwSetFramebufferSizeCallback(this->_window, framebuffer_size_callback);

    //Load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }    

    //Load shader files
    // Load shader files
    std::ifstream vertexFile("shaders/2D/sprite.vert");
    std::ifstream fragmentFile("shaders/2D/sprite.frag");

    std::stringstream vertexStream;
    std::stringstream fragmentStream;

    vertexStream << vertexFile.rdbuf();
    fragmentStream << fragmentFile.rdbuf();

    std::string vertexShaderCode = vertexStream.str();
    std::string fragmentShaderCode = fragmentStream.str();

    const char* vertexShaderSource = vertexShaderCode.c_str();
    const char* fragmentShaderSource = fragmentShaderCode.c_str();

    //Build and compile shader
    //Vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    //Check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    //Fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    //Check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    
    //Link shaders
    this->_shaderProgram = glCreateProgram();
    glAttachShader(this->_shaderProgram, vertexShader);
    glAttachShader(this->_shaderProgram, fragmentShader);
    glLinkProgram(this->_shaderProgram);
    
    
    //Check for linking errors
    glGetProgramiv(this->_shaderProgram, GL_LINK_STATUS, &success);
    
    if (!success) {
        glGetProgramInfoLog(this->_shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    //Set up vertex data and attributes
    float vertices[] = {
         0.5f,  0.5f, 0.0f,  //Top right
         0.5f, -0.5f, 0.0f,  //Bottom right
        -0.5f, -0.5f, 0.0f,  //Bottom left
        -0.5f,  0.5f, 0.0f   //Top left 
    };
    
    unsigned int indices[] = {  
        0, 1, 3,  //First Triangle
        1, 2, 3   //Second Triangle
    };

    glGenVertexArrays(1, &this->_VAO);
    glGenBuffers(1, &this->_VBO);
    glGenBuffers(1, &this->_EBO);
    
    //Bind the vertex array and buffers
    glBindVertexArray(this->_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, this->_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0); 
}

void Renderer::update() {
    //Process user inputs
    processInput(this->_window);
    this->render();
    glfwPollEvents();

}

void Renderer::render() {
    //Render the viewport
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    //Render a triangle
    glUseProgram(this->_shaderProgram);
    glBindVertexArray(this->_VAO); // seeing as we only have a single VAO there's no need to bind it every time, but we'll do so to keep things a bit more organized
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    //Swap buffers and poll IO events (keys pressed/released, mouse moved, etc)
    glfwSwapBuffers(this->_window);
}

void Renderer::cleanup() {
    //Terminate, clearing all previously allocated GLFW resources.
    glDeleteVertexArrays(1, &this->_VAO);
    glDeleteBuffers(1, &this->_VBO);
    glDeleteBuffers(1, &this->_EBO);
    glDeleteProgram(this->_shaderProgram);

    if(_window != nullptr) {
        glfwDestroyWindow(this->_window);
        _window = nullptr;
    }

    glfwTerminate();
}

bool Renderer::isRunning() {
    return this->_window != nullptr && !glfwWindowShouldClose(this->_window);
}

//Whenever the window size changed (by OS or user resize) this callback function executes
void Renderer::framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    //Make sure the viewport matches the new window dimensions
    glViewport(0, 0, width, height);
}

//process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
void Renderer::processInput(GLFWwindow *window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

