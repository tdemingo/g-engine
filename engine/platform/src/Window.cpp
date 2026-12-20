#include <ge/platform/Window.hpp>
#include <ge/platform/Input.hpp>

#include <ge/core/Log.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <format>
#include <utility>

namespace ge::platform
{

namespace
{

u32 s_glfwWindowCount = 0u;

void onGlfwError(int code, const char* description)
{
    ge::log::error("GLFW error ({}): {}", code, description != nullptr ? description : "unknown");
}

} // namespace

Result<Window> Window::create(const WindowDesc& desc)
{
    if (s_glfwWindowCount == 0u)
    {
        glfwSetErrorCallback(onGlfwError);
        if (glfwInit() != GLFW_TRUE)
        {
            return std::unexpected(Error{
                ErrorCode::BackendInitFailed,
                "Failed to initialize GLFW"
            });
        }
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    glfwWindowHint(GLFW_STENCIL_BITS, 8);
    glfwWindowHint(GLFW_RESIZABLE, desc.resizable ? GLFW_TRUE : GLFW_FALSE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* rawWindow = glfwCreateWindow(
        desc.width, desc.height, desc.title.c_str(), nullptr, nullptr);

    if (rawWindow == nullptr)
    {
        if (s_glfwWindowCount == 0u)
        {
            glfwTerminate();
        }
        return std::unexpected(Error{
            ErrorCode::BackendInitFailed,
            std::format("Failed to create GLFW window '{}'", desc.title)
        });
    }

    ++s_glfwWindowCount;

    glfwMakeContextCurrent(rawWindow);
    glfwSwapInterval(desc.vsync ? 1 : 0);

    i32 winW = 0;
    i32 winH = 0;
    i32 fbW  = 0;
    i32 fbH  = 0;
    glfwGetWindowSize(rawWindow, &winW, &winH);
    glfwGetFramebufferSize(rawWindow, &fbW, &fbH);

    return Window{rawWindow, winW, winH, fbW, fbH, desc.vsync};
}

Window::Window(GLFWwindow* handle, i32 logicalW, i32 logicalH, i32 fbW, i32 fbH, bool vsync) noexcept
    : m_window(handle), m_logicalWidth(logicalW), m_logicalHeight(logicalH), m_fbWidth(fbW)
    , m_fbHeight(fbH), m_vsync(vsync)
{
    bindCallbacks();
}

Window::~Window()
{
    destroy();
}

Window::Window(Window&& other) noexcept
    : m_window(std::exchange(other.m_window, nullptr))
    , m_logicalWidth(std::exchange(other.m_logicalWidth, 0))
    , m_logicalHeight(std::exchange(other.m_logicalHeight, 0))
    , m_fbWidth(std::exchange(other.m_fbWidth, 0))
    , m_fbHeight(std::exchange(other.m_fbHeight, 0))
    , m_vsync(other.m_vsync)
    , m_cursorMode(other.m_cursorMode)
    , m_attachedInput(std::exchange(other.m_attachedInput, nullptr)) {
    if (m_window != nullptr) {
        if (m_attachedInput != nullptr) { m_attachedInput->onWindowMoved(this); }
        glfwSetWindowUserPointer(m_window, this);
    }
}

Window& Window::operator=(Window&& other) noexcept {
    if (this != &other) {
        destroy();
        m_window        = std::exchange(other.m_window, nullptr);
        m_logicalWidth  = std::exchange(other.m_logicalWidth, 0);
        m_logicalHeight = std::exchange(other.m_logicalHeight, 0);
        m_fbWidth       = std::exchange(other.m_fbWidth, 0);
        m_fbHeight      = std::exchange(other.m_fbHeight, 0);
        m_vsync         = other.m_vsync;
        m_cursorMode    = other.m_cursorMode;
        m_attachedInput = std::exchange(other.m_attachedInput, nullptr);
        if (m_attachedInput != nullptr) { m_attachedInput->onWindowMoved(this); }
        if (m_window != nullptr) {
            glfwSetWindowUserPointer(m_window, this);
        }
    }
    return *this;
}

void Window::destroy() noexcept {
    if (m_window != nullptr) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;

        if (s_glfwWindowCount > 0u) {
            --s_glfwWindowCount;
            if (s_glfwWindowCount == 0u) {
                glfwTerminate();
            }
        }
    }
}

void Window::bindCallbacks() noexcept {
    if (m_window == nullptr) {
        return;
    }

    glfwSetWindowUserPointer(m_window, this);

    glfwSetWindowSizeCallback(m_window, [](GLFWwindow* win, int newW, int newH) {
        if (auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win))) {
            self->m_logicalWidth  = newW;
            self->m_logicalHeight = newH;
        }
    });

    glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* win, int fbW, int fbH) {
        if (auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win))) {
            self->m_fbWidth  = fbW;
            self->m_fbHeight = fbH;
        }
    });
}

void Window::pollEvents() noexcept {
    if (m_attachedInput != nullptr)
    {
        m_attachedInput->beginFrame();
    }
    glfwPollEvents();
    if (m_attachedInput != nullptr)
    {
        m_attachedInput->pollGamepads();
    }
}

void Window::swapBuffers() noexcept {
    if (m_window != nullptr) {
        glfwSwapBuffers(m_window);
    }
}

bool Window::shouldClose() const noexcept {
    return m_window == nullptr || glfwWindowShouldClose(m_window) == GLFW_TRUE;
}

void Window::setShouldClose(bool value) noexcept {
    if (m_window != nullptr) {
        glfwSetWindowShouldClose(m_window, value ? GLFW_TRUE : GLFW_FALSE);
    }
}

void Window::setVSync(bool enabled) noexcept {
    m_vsync = enabled;
    if (m_window != nullptr) {
        glfwSwapInterval(enabled ? 1 : 0);
    }
}

void Window::setCursorMode(CursorMode mode) noexcept {
    m_cursorMode = mode;
    if (m_window == nullptr) {
        return;
    }

    int glfwMode = GLFW_CURSOR_NORMAL;
    switch (mode) {
        case CursorMode::Normal: glfwMode = GLFW_CURSOR_NORMAL;   break;
        case CursorMode::Hidden: glfwMode = GLFW_CURSOR_HIDDEN;   break;
        case CursorMode::Locked: glfwMode = GLFW_CURSOR_DISABLED; break;
    }
    glfwSetInputMode(m_window, GLFW_CURSOR, glfwMode);
}

Window::GlProc Window::getGlProcAddress(const char* name) noexcept {
    return glfwGetProcAddress(name);
}

} // ge::platform