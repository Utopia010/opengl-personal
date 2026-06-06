#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>
#include <tools.h>
#include <fmt/core.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb_image.h>

// MVP Uniform
const glm::vec3 z_axis = glm::vec3(0.f, 1.f, 0.f);
glm::mat4 model = glm::mat4(1.f);
glm::mat4 view = glm::mat4(1.f);
glm::mat4 project = glm::perspective(glm::radians(45.f), 800 / 600.f, 0.1f, 100.f);

// Function prototypes
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);
void glfw_error_callback(int error, const char *description);
void APIENTRY glDebugOutput(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length,
                            const GLchar *message, const void *userParam);
void glfwKeyboardCallBack(GLFWwindow *window, int key, int scancode, int action, int mods);
int main() {
  glfwSetErrorCallback(glfw_error_callback);
  // GLFW Init
  if (!glfwInit()) {
    std::cout << "Failed to initialize GLFW" << std::endl;
    return -1;
  }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
  GLFWwindow *window = glfwCreateWindow(800, 600, "OpenGL Window", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetKeyCallback(window, glfwKeyboardCallBack);

  // GLAD Init
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  // debug
  glEnable(GL_DEBUG_OUTPUT);
  glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
  glDebugMessageCallback(glDebugOutput, nullptr);

  glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);

  // Window Viewport
  int scrWidth, scrHeight;
  glfwGetFramebufferSize(window, &scrWidth, &scrHeight);
  glViewport(0, 0, scrWidth, scrHeight);

  // imgui Init
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  // platform init
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init();

  // Shaders
  std::string vertexShaderPath{"/home/utopia010/project/mine/imgui-pro/simple.vert"},
      fragShaderPath{"/home/utopia010/project/mine/imgui-pro/simple.frag"};

  GLuint shaderProgram = glCreateProgram();
  my::ShaderProgram(shaderProgram, vertexShaderPath, fragShaderPath);
  glUseProgram(shaderProgram);

  // Load Data
  std::string teapot_path{"/home/utopia010/project/mine/imgui-pro/art/obj/teapot.obj"};
  std::string diablo_path{"/home/utopia010/project/mine/imgui-pro/art/obj/diablo3_pose.obj"};

  std::vector<glm::vec3> pos, norms;
  std::vector<uint32_t> indices;
  my::objReader(diablo_path, pos, indices, norms);

  // load image
  std::string path = "/home/utopia010/project/mine/imgui-pro/art/picture/grass.png";
  int pic_width{}, pic_height{}, pic_channel{};
  unsigned char *img_data{};
  stbi_set_flip_vertically_on_load(1);
  if (!stbi_info(path.c_str(), &pic_width, &pic_height, &pic_channel)) {
    fmt::println("[WARNING] : [IMG] : [LOAD] : [FALURE]\n path : {}", path);
  } else {
    img_data = stbi_load(path.c_str(), &pic_width, &pic_height, &pic_channel, STBI_rgb_alpha);
    if (!img_data) {
      fmt::println("[WARNING] : [IMG] : [LOAD] : [FALURE]\n path : {}", path);
    }
  }

  float quad[] = {-0.5f, -0.5f, 0.f, 0.5f, -0.5f, 0.f, 0.5f, 0.5f, 0.f, -0.5f, 0.5f, 0.f};
  float quad_texCoord[] = {0.f, 0.f, 1.f, 0.f, 1.f, 1.f, 0.f, 1.f};
  uint32_t quad_index[] = {0, 1, 2, 2, 3, 0};
  // Replace CLAMP_TO_BORDER with this:
  // glActiveTexture(GL_TEXTURE1);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  float borderColor[] = {0.0f, 0.0f, 0.0f, 0.0f};
  glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

  unsigned int image;
  glGenTextures(1, &image);
  glBindTexture(GL_TEXTURE_2D, image);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, pic_width, pic_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               img_data);
  glGenerateTextureMipmap(image);
  stbi_image_free(img_data);
  glUniform1i(glGetUniformLocation(shaderProgram, "texture1"), 1);
  glBindTextureUnit(1, image);
  // glBindTexture(GL_TEXTURE_2D, image);

  // glBindTextureUnit(, image);

  // Buffers
  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  unsigned int VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, 0);
  glEnableVertexAttribArray(0);

  unsigned int VBO_norm;
  glGenBuffers(1, &VBO_norm);
  glBindBuffer(GL_ARRAY_BUFFER, VBO_norm);
  glBufferData(GL_ARRAY_BUFFER, sizeof(quad_texCoord), quad_texCoord, GL_STATIC_DRAW);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, 0);
  glEnableVertexAttribArray(1);

  unsigned int VEO;
  glGenBuffers(1, &VEO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, VEO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quad_index), quad_index, GL_STATIC_DRAW);

  glBindVertexArray(0);

  // uniforms
  glUseProgram(shaderProgram);
  int locationModel, locationView, locationProjection;
  locationModel = glGetUniformLocation(shaderProgram, "model");
  locationView = glGetUniformLocation(shaderProgram, "view");
  locationProjection = glGetUniformLocation(shaderProgram, "projection");

  glUniformMatrix4fv(locationModel, 1, false, glm::value_ptr(model));
  glUniformMatrix4fv(locationView, 1, false, glm::value_ptr(view));
  glUniformMatrix4fv(locationProjection, 1, false, glm::value_ptr(project));

  // color buffer
  glClearColor(0.1f, 0.3f, 0.3f, 1.0f); // Dark teal
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  //  Main Loop
  glUseProgram(shaderProgram);
  while (!glfwWindowShouldClose(window)) {
    // clear and input
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glfwPollEvents();
    processInput(window);

    // updata
    glUniformMatrix4fv(locationModel, 1, false, glm::value_ptr(model));
    glUniformMatrix4fv(locationView, 1, false, glm::value_ptr(view));
    glUniformMatrix4fv(locationProjection, 1, false, glm::value_ptr(project));
    // start imgui
    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    // imgui do something
    ImGui::ShowDemoWindow();

    glBindVertexArray(VAO);
    glBindTexture(GL_TEXTURE_2D, image);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    // rendering
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
    // Swap buffers and poll IO events
  }
  // 5. Cleanup
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  glfwTerminate();
  return 0;
}

// Check for Escape key press
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    view = glm::translate(view, glm::vec3{0.f, -0.1f, 0.f});
  else if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    view = glm::translate(view, glm::vec3{0.f, 0.1f, 0.f});
  else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    view = glm::translate(view, glm::vec3{-0.1f, 0.f, 0.f});
  else if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    view = glm::translate(view, glm::vec3{0.1f, 0.f, 0.f});
  else if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    model = glm::rotate(model, glm::radians(5.f), z_axis);
  else if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    model = glm::rotate(model, glm::radians(-5.f), z_axis);
  else if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    view = glm::translate(view, glm::vec3{0.f, 0.f, 0.1f});
  else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    view = glm::translate(view, glm::vec3{0.f, 0.f, -0.1f});
}

// Update viewport when window is resized
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}
void glfw_error_callback(int error, const char *description) {
  fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}
void APIENTRY glDebugOutput(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length,
                            const GLchar *message, const void *userParam) {
  // 可以过滤掉不重要的消息
  if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
    return;

  fprintf(stderr, "OpenGL Debug: %s\n", message);
  // 根据 severity 可以 break 进调试器等
}
void glfwKeyboardCallBack(GLFWwindow *window, int key, int scancode, int action, int mods) {
  if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE) {
    glfwSetWindowShouldClose(window, true);
  }
}