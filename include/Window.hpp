#pragma once

#include <string>

struct GLFWwindow;

class Window
{
private:
    GLFWwindow* m_window    = nullptr;
    bool        m_glfwReady = false;
    int         m_width     = 0;
    int         m_height    = 0;
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool   isValid()     const { return m_window != nullptr; };

    bool   shouldClose() const;
    double getTime()     const;
    void   pollEvents();
    void   setShouldClose(bool v = true);
    bool   keyIsPressed(int key) const;
    void   swapBuffers();

    int    getWidth()    const { return m_width;  };
    int    getHeight()   const { return m_height; };

    GLFWwindow* nativeHandle() const { return m_window; } // -> Vulkan
};
