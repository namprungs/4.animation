#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/filesystem.h>
#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/animator.h>
#include <learnopengl/model_animation.h>

#include <iostream>

// Function Prototypes
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

// Settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Camera
Camera camera(glm::vec3(0.0f, 2.0f, 5.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// Timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// --- ตัวแปรสำหรับตัวละคร ---
glm::vec3 modelPos = glm::vec3(0.0f, -0.4f, 0.0f);
float modelRotation = 0.0f;
float movementSpeed = 2.5f;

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
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Animated Character - Multi Actions", NULL, NULL);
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

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    stbi_set_flip_vertically_on_load(true);
    glEnable(GL_DEPTH_TEST);

    // build and compile shaders
    Shader ourShader("anim_model.vs", "anim_model.fs");

    // load models
    Model ourModel(FileSystem::getPath("resources/objects/Happy_Idle_model/Happy_Idle.dae"));

    // --- Load Animations ---
    Animation idleAnimation(FileSystem::getPath("resources/objects/Happy_Idle_model/Happy_Idle.dae"), &ourModel);
    Animation walkAnimation("C:/Users/nampr/Source/Repos/LearnOpenGL/resources/objects/Floating/Floating.dae", &ourModel);

    // ท่าทางใหม่ที่เพิ่มเข้ามา
    Animation excitedAnimation("C:/Users/nampr/Source/Repos/LearnOpenGL/resources/objects/Excited/Excited.dae", &ourModel);
    Animation milkingAnimation("C:/Users/nampr/Source/Repos/LearnOpenGL/resources/objects/Cow__Milking/Cow_Milking.dae", &ourModel);
    Animation standingPoseAnimation("C:/Users/nampr/Source/Repos/LearnOpenGL/resources/objects/Female_Standing_Pose/Female__Standing_Pose.dae", &ourModel);

    Animator animator(&idleAnimation);
    Animation* currentAnimation = &idleAnimation;

    // render loop
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        // --- Logic: การเคลื่อนที่และหมุนตัวละคร ---
        bool isMoving = false;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            modelPos.z -= movementSpeed * deltaTime;
            modelRotation = 180.0f;
            isMoving = true;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            modelPos.z += movementSpeed * deltaTime;
            modelRotation = 0.0f;
            isMoving = true;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            modelPos.x -= movementSpeed * deltaTime;
            modelRotation = -90.0f;
            isMoving = true;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            modelPos.x += movementSpeed * deltaTime;
            modelRotation = 90.0f;
            isMoving = true;
        }

        // ปรับมุมหมุนเมื่อกดเฉียง
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) modelRotation = -135.0f;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) modelRotation = 135.0f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) modelRotation = -45.0f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) modelRotation = 45.0f;

        // --- Logic: เลือก Animation ตามลำดับความสำคัญ ---
        Animation* targetAnimation = nullptr;
        float bgR = 0.05f;
        float bgG = 0.05f;
        float bgB = 0.05f;

        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
            targetAnimation = &excitedAnimation;
            float time = glfwGetTime();
            bgR = sin(time * 2.0f) * 0.5f + 0.5f;
            bgG = sin(time * 0.7f) * 0.5f + 0.5f;
            bgB = sin(time * 1.3f) * 0.5f + 0.5f;
        }
        else if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
            targetAnimation = &milkingAnimation;
        }
        else if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
            targetAnimation = &standingPoseAnimation;
        }
        else if (isMoving) {
            targetAnimation = &walkAnimation;
        }
        else {
            targetAnimation = &idleAnimation;
        }

        // สลับ Animation เมื่อเป้าหมายเปลี่ยน
        if (currentAnimation != targetAnimation) {
            currentAnimation = targetAnimation;
            animator.PlayAnimation(currentAnimation);
        }

        animator.UpdateAnimation(deltaTime);

        // render
        glClearColor(bgR, bgG, bgB, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ourShader.use();

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        auto transforms = animator.GetFinalBoneMatrices();
        for (int i = 0; i < transforms.size(); ++i)
            ourShader.setMat4("finalBonesMatrices[" + std::to_string(i) + "]", transforms[i]);

        // --- Render Model ---
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, modelPos);
        model = glm::rotate(model, glm::radians(modelRotation), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(1.0f));

        ourShader.setMat4("model", model);
        ourModel.Draw(ourShader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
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

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(yoffset);
}