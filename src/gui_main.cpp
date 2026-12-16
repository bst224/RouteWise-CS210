#include "Gui.cpp"

#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>

#include <iostream>

// Opens the window and keeps drawing it until the user closes it.
int main() {
    if (!glfwInit()) {
        std::cout << "Could not start the window. Run the routewise target for the terminal version.\n";
        return 1;
    }

    // GLFW makes the window, and OpenGL 3 draws in it
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);   // needed on a Mac
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
    GLFWwindow* window = glfwCreateWindow(1200, 800, "RouteWise", nullptr, nullptr);
    if (window == nullptr) {
        std::cout << "Could not open the window. Run the routewise target for the terminal version.\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);   // draw at the speed of the screen, not faster

    float scale = 1;
    glfwGetWindowContentScale(window, &scale, nullptr);
    glfwSetWindowSizeLimits(window, static_cast<int>(900 * scale), static_cast<int>(600 * scale),
                            GLFW_DONT_CARE, GLFW_DONT_CARE);

    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;   // don't save a settings file
    setupStyle(scale);
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    Gui gui;
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();   // read the mouse and keyboard
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        gui.draw();

        ImGui::Render();
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
