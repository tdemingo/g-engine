#pragma once

#include <ge/core/Types.hpp>
#include <ge/platform/KeyCodes.hpp>

#include <glm/vec2.hpp>

#include <array>

namespace ge::platform
{

class Window;

class Input
{
public:
    static constexpr usize kKeyCount       = static_cast<usize>(Key::Count);
    static constexpr usize kMouseCount     = static_cast<usize>(MouseButton::Count);
    static constexpr usize kPadButtonCount = static_cast<usize>(GamepadButton::Count);
    static constexpr usize kPadAxisCount   = static_cast<usize>(GamepadAxis::Count);
    static constexpr usize kMaxGamepads    = 4u;

    explicit Input(Window& window) noexcept;
    ~Input();

    Input(const Input&)            = delete;
    Input& operator=(const Input&) = delete;
    Input(Input&&)                 = delete;
    Input& operator=(Input&&)      = delete;

    [[nodiscard]] bool isKeyDown(Key key) const noexcept;
    [[nodiscard]] bool isKeyPressed(Key key) const noexcept;
    [[nodiscard]] bool isKeyReleased(Key key) const noexcept;

    [[nodiscard]] bool isMouseDown(MouseButton button) const noexcept;
    [[nodiscard]] bool isMousePressed(MouseButton button) const noexcept;
    [[nodiscard]] bool isMouseReleased(MouseButton button) const noexcept;

    [[nodiscard]] glm::vec2 mousePosition() const noexcept { return m_mousePos; }
    [[nodiscard]] glm::vec2 mouseDelta() const noexcept { return m_mouseDelta; }
    [[nodiscard]] glm::vec2 scrollDelta() const noexcept { return m_scrollDelta; }

    void setCursorMode(CursorMode mode) noexcept;
    [[nodiscard]] CursorMode cursorMode() const noexcept;

    [[nodiscard]] bool isGamepadConnected(u8 gamepadIndex = 0u) const noexcept;
    [[nodiscard]] bool isGamepadDown(GamepadButton button, u8 gamepadIndex = 0u) const noexcept;
    [[nodiscard]] bool isGamepadPressed(GamepadButton button, u8 gamepadIndex = 0u) const noexcept;
    [[nodiscard]] bool isGamepadReleased(GamepadButton button, u8 gamepadIndex = 0u) const noexcept;
    [[nodiscard]] f32  gamepadAxis(GamepadAxis axis, f32 deadzone = 0.15f, u8 gamepadIndex = 0u) const noexcept;

    void beginFrame() noexcept;
    void pollGamepads() noexcept;
    void onWindowMoved(Window* newWindowPtr) noexcept { m_window = newWindowPtr; }

private:
    void bindCallbacks() noexcept;
    void onKeyEvent(Key key, bool down) noexcept;
    void onMouseButtonEvent(MouseButton button, bool down) noexcept;
    void onCursorPosEvent(f32 x, f32 y) noexcept;
    void onScrollEvent(f32 dx, f32 dy) noexcept;

    Window* m_window = nullptr;

    std::array<bool, kKeyCount>   m_currKeys{};
    std::array<bool, kKeyCount>   m_prevKeys{};
    std::array<bool, kMouseCount> m_currMouse{};
    std::array<bool, kMouseCount> m_prevMouse{};

    glm::vec2 m_mousePos{0.0f, 0.0f};
    glm::vec2 m_mouseDelta{0.0f, 0.0f};
    glm::vec2 m_scrollDelta{0.0f, 0.0f};
    bool      m_firstMouseSample = true;

    using PadButtons = std::array<bool, kPadButtonCount>;
    using PadAxes    = std::array<f32, kPadAxisCount>;

    std::array<bool, kMaxGamepads>       m_padConnected{};
    std::array<PadButtons, kMaxGamepads> m_currPadButtons{};
    std::array<PadButtons, kMaxGamepads> m_prevPadButtons{};
    std::array<PadAxes, kMaxGamepads>    m_padAxes{};
};

} // namespace ge::platform