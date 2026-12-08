#include "Window.hpp"
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>

static void onGlfwError(int code, const char* description)
{
    std::cerr << "[GLFW] error " << code << ": " << description << std::endl;
}

Window::Window(int width, int height, const std::string& title)
    : m_width(width), m_height(height)
{
    glfwSetErrorCallback(onGlfwError);

    if(!glfwInit())
    {
        std::cerr << "Error al iniciar GLFW!" << std::endl;
        return;
    }
    m_glfwReady = true;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    #endif

    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if(!m_window)
    {
        std::cerr << "Error al crear la ventana\n";
        return;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* win, int fbWidth, int fbHeight) {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
        self->m_width = fbWidth;
        self->m_height = fbHeight;
        glViewport(0, 0, fbWidth, fbHeight);
    });

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Error al iniciar GLAD\n";
        glfwDestroyWindow(m_window); // sin GL no hay ventana usable
        m_window = nullptr;
        return;
    }

    glViewport(0, 0, m_width, m_height);
}

Window::~Window()
{
    if(m_window)    glfwDestroyWindow(m_window);
    if(m_glfwReady) glfwTerminate();
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(m_window);
}

double Window::getTime() const
{
    return glfwGetTime();
}

void Window::pollEvents()
{
    glfwPollEvents();
}

void Window::setShouldClose(bool v)
{
    glfwSetWindowShouldClose(m_window, v);
}

bool Window::keyIsPressed(int key) const
{
    return (glfwGetKey(m_window, key) == GLFW_PRESS);
}

void Window::swapBuffers()
{
    glfwSwapBuffers(m_window);
}
