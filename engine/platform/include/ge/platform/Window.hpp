#pragma once

#include <ge/core/Error.hpp>
#include <ge/core/Types.hpp>
#include <ge/platform/KeyCodes.hpp>

#include <string>

struct GLFWwindow;

namespace ge::platform
{

class Input;

struct WindowDesc
{
    std::string title     = "g-engine";
    i32         width     = 1280;
    i32         height    = 720;
    bool        vsync     = true;
    bool        resizable = true;
};

class Window
{
public:
    using GlProc = void (*)();

    [[nodiscard]] static Result<Window> create(const WindowDesc& desc = {});

    ~Window();

    Window(const Window&)            = delete;
    Window& operator=(const Window&) = delete;

    Window(Window&& other) noexcept;
    Window& operator=(Window&& other) noexcept;

    void pollEvents() noexcept;
    void swapBuffers() noexcept;

    [[nodiscard]] bool shouldClose() const noexcept;
    void setShouldClose(bool value = true) noexcept;

    void setVSync(bool enabled) noexcept;
    [[nodiscard]] bool isVSync() const noexcept { return m_vsync; }

    void setCursorMode(CursorMode mode) noexcept;
    [[nodiscard]] CursorMode cursorMode() const noexcept { return m_cursorMode; }

    [[nodiscard]] i32 width()  const noexcept { return m_logicalWidth; }
    [[nodiscard]] i32 height() const noexcept { return m_logicalHeight; }

    [[nodiscard]] i32  framebufferWidth()  const noexcept { return m_fbWidth; }
    [[nodiscard]] i32  framebufferHeight() const noexcept { return m_fbHeight; }
    [[nodiscard]] bool isMinimized() const noexcept { return m_fbWidth == 0 || m_fbHeight == 0; }

    [[nodiscard]] static GlProc getGlProcAddress(const char* name) noexcept;

    [[nodiscard]] GLFWwindow* nativeHandle() const noexcept { return m_window; }
    
    void attachInput(Input* input) noexcept { m_attachedInput = input; }
    [[nodiscard]] Input* attachedInput() const noexcept { return m_attachedInput; }

private:
    Window(GLFWwindow* handle, i32 logicalW, i32 logicalH, i32 fbW, i32 fbH, bool vsync) noexcept;
    void destroy() noexcept;
    void bindCallbacks() noexcept;

    GLFWwindow* m_window        = nullptr;
    i32         m_logicalWidth  = 0;
    i32         m_logicalHeight = 0;
    i32         m_fbWidth       = 0;
    i32         m_fbHeight      = 0;
    bool        m_vsync         = true;
    CursorMode  m_cursorMode    = CursorMode::Normal;
    Input*      m_attachedInput = nullptr;
};

}