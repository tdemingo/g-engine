#include <ge/platform/Input.hpp>
#include <ge/platform/Window.hpp>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cmath>

namespace ge::platform
{

static_assert(static_cast<int>(GamepadButton::DPadLeft) == GLFW_GAMEPAD_BUTTON_DPAD_LEFT);
static_assert(static_cast<int>(GamepadAxis::RightTrigger) == GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER);

namespace 
{

[[nodiscard]] Key translateGlfwKey(int key) noexcept 
{
    switch (key) {
        case GLFW_KEY_A: return Key::A;
        case GLFW_KEY_B: return Key::B;
        case GLFW_KEY_C: return Key::C;
        case GLFW_KEY_D: return Key::D;
        case GLFW_KEY_E: return Key::E;
        case GLFW_KEY_F: return Key::F;
        case GLFW_KEY_G: return Key::G;
        case GLFW_KEY_H: return Key::H;
        case GLFW_KEY_I: return Key::I;
        case GLFW_KEY_J: return Key::J;
        case GLFW_KEY_K: return Key::K;
        case GLFW_KEY_L: return Key::L;
        case GLFW_KEY_M: return Key::M;
        case GLFW_KEY_N: return Key::N;
        case GLFW_KEY_O: return Key::O;
        case GLFW_KEY_P: return Key::P;
        case GLFW_KEY_Q: return Key::Q;
        case GLFW_KEY_R: return Key::R;
        case GLFW_KEY_S: return Key::S;
        case GLFW_KEY_T: return Key::T;
        case GLFW_KEY_U: return Key::U;
        case GLFW_KEY_V: return Key::V;
        case GLFW_KEY_W: return Key::W;
        case GLFW_KEY_X: return Key::X;
        case GLFW_KEY_Y: return Key::Y;
        case GLFW_KEY_Z: return Key::Z;

        case GLFW_KEY_0: return Key::Num0;
        case GLFW_KEY_1: return Key::Num1;
        case GLFW_KEY_2: return Key::Num2;
        case GLFW_KEY_3: return Key::Num3;
        case GLFW_KEY_4: return Key::Num4;
        case GLFW_KEY_5: return Key::Num5;
        case GLFW_KEY_6: return Key::Num6;
        case GLFW_KEY_7: return Key::Num7;
        case GLFW_KEY_8: return Key::Num8;
        case GLFW_KEY_9: return Key::Num9;

        case GLFW_KEY_SPACE:         return Key::Space;
        case GLFW_KEY_APOSTROPHE:    return Key::Apostrophe;
        case GLFW_KEY_COMMA:         return Key::Comma;
        case GLFW_KEY_MINUS:         return Key::Minus;
        case GLFW_KEY_PERIOD:        return Key::Period;
        case GLFW_KEY_SLASH:         return Key::Slash;
        case GLFW_KEY_SEMICOLON:     return Key::Semicolon;
        case GLFW_KEY_EQUAL:         return Key::Equal;
        case GLFW_KEY_LEFT_BRACKET:  return Key::LeftBracket;
        case GLFW_KEY_BACKSLASH:     return Key::Backslash;
        case GLFW_KEY_RIGHT_BRACKET: return Key::RightBracket;
        case GLFW_KEY_GRAVE_ACCENT:  return Key::GraveAccent;

        case GLFW_KEY_ESCAPE:       return Key::Escape;
        case GLFW_KEY_ENTER:        return Key::Enter;
        case GLFW_KEY_TAB:          return Key::Tab;
        case GLFW_KEY_BACKSPACE:    return Key::Backspace;
        case GLFW_KEY_INSERT:       return Key::Insert;
        case GLFW_KEY_DELETE:       return Key::Delete;
        case GLFW_KEY_RIGHT:        return Key::Right;
        case GLFW_KEY_LEFT:         return Key::Left;
        case GLFW_KEY_DOWN:         return Key::Down;
        case GLFW_KEY_UP:           return Key::Up;
        case GLFW_KEY_PAGE_UP:      return Key::PageUp;
        case GLFW_KEY_PAGE_DOWN:    return Key::PageDown;
        case GLFW_KEY_HOME:         return Key::Home;
        case GLFW_KEY_END:          return Key::End;
        case GLFW_KEY_CAPS_LOCK:    return Key::CapsLock;
        case GLFW_KEY_SCROLL_LOCK:  return Key::ScrollLock;
        case GLFW_KEY_NUM_LOCK:     return Key::NumLock;
        case GLFW_KEY_PRINT_SCREEN: return Key::PrintScreen;
        case GLFW_KEY_PAUSE:        return Key::Pause;

        case GLFW_KEY_F1:  return Key::F1;
        case GLFW_KEY_F2:  return Key::F2;
        case GLFW_KEY_F3:  return Key::F3;
        case GLFW_KEY_F4:  return Key::F4;
        case GLFW_KEY_F5:  return Key::F5;
        case GLFW_KEY_F6:  return Key::F6;
        case GLFW_KEY_F7:  return Key::F7;
        case GLFW_KEY_F8:  return Key::F8;
        case GLFW_KEY_F9:  return Key::F9;
        case GLFW_KEY_F10: return Key::F10;
        case GLFW_KEY_F11: return Key::F11;
        case GLFW_KEY_F12: return Key::F12;

        case GLFW_KEY_KP_0:        return Key::KP0;
        case GLFW_KEY_KP_1:        return Key::KP1;
        case GLFW_KEY_KP_2:        return Key::KP2;
        case GLFW_KEY_KP_3:        return Key::KP3;
        case GLFW_KEY_KP_4:        return Key::KP4;
        case GLFW_KEY_KP_5:        return Key::KP5;
        case GLFW_KEY_KP_6:        return Key::KP6;
        case GLFW_KEY_KP_7:        return Key::KP7;
        case GLFW_KEY_KP_8:        return Key::KP8;
        case GLFW_KEY_KP_9:        return Key::KP9;
        case GLFW_KEY_KP_DECIMAL:  return Key::KPDecimal;
        case GLFW_KEY_KP_DIVIDE:   return Key::KPDivide;
        case GLFW_KEY_KP_MULTIPLY: return Key::KPMultiply;
        case GLFW_KEY_KP_SUBTRACT: return Key::KPSubtract;
        case GLFW_KEY_KP_ADD:      return Key::KPAdd;
        case GLFW_KEY_KP_ENTER:    return Key::KPEnter;
        case GLFW_KEY_KP_EQUAL:    return Key::KPEqual;

        case GLFW_KEY_LEFT_SHIFT:    return Key::LeftShift;
        case GLFW_KEY_LEFT_CONTROL:  return Key::LeftControl;
        case GLFW_KEY_LEFT_ALT:      return Key::LeftAlt;
        case GLFW_KEY_LEFT_SUPER:    return Key::LeftSuper;
        case GLFW_KEY_RIGHT_SHIFT:   return Key::RightShift;
        case GLFW_KEY_RIGHT_CONTROL: return Key::RightControl;
        case GLFW_KEY_RIGHT_ALT:     return Key::RightAlt;
        case GLFW_KEY_RIGHT_SUPER:   return Key::RightSuper;
        case GLFW_KEY_MENU:          return Key::Menu;

        default: return Key::Unknown;
    }
}

[[nodiscard]] Input* inputFromGlfwWindow(GLFWwindow* win) noexcept {
    auto* geWin = static_cast<Window*>(glfwGetWindowUserPointer(win));
    return geWin != nullptr ? geWin->attachedInput() : nullptr;
}

} // namespace

Input::Input(Window& window) noexcept
    : m_window(&window)
{
    m_window->attachInput(this);
    bindCallbacks();
    pollGamepads();
}

Input::~Input()
{
    if (m_window != nullptr && m_window->attachedInput() == this)
    {
        m_window->attachInput(nullptr);
    }
}

void Input::bindCallbacks() noexcept {
    GLFWwindow* raw = m_window != nullptr ? m_window->nativeHandle() : nullptr;
    if (raw == nullptr) {
        return;
    }

    glfwSetKeyCallback(raw, [](GLFWwindow* win, int key, int /*scancode*/, int action, int /*mods*/) {
        if (action == GLFW_REPEAT) {
            return;
        }
        if (auto* self = inputFromGlfwWindow(win)) {
            self->onKeyEvent(translateGlfwKey(key), action == GLFW_PRESS);
        }
    });

    glfwSetMouseButtonCallback(raw, [](GLFWwindow* win, int button, int action, int /*mods*/) {
        if (button < 0 || button >= static_cast<int>(kMouseCount)) {
            return;
        }
        if (auto* self = inputFromGlfwWindow(win)) {
            self->onMouseButtonEvent(static_cast<MouseButton>(button), action == GLFW_PRESS);
        }
    });

    glfwSetCursorPosCallback(raw, [](GLFWwindow* win, double xpos, double ypos) {
        if (auto* self = inputFromGlfwWindow(win)) {
            self->onCursorPosEvent(static_cast<f32>(xpos), static_cast<f32>(ypos));
        }
    });

    glfwSetScrollCallback(raw, [](GLFWwindow* win, double xoffset, double yoffset) {
        if (auto* self = inputFromGlfwWindow(win)) {
            self->onScrollEvent(static_cast<f32>(xoffset), static_cast<f32>(yoffset));
        }
    });
}

void Input::beginFrame() noexcept {
    m_prevKeys       = m_currKeys;
    m_prevMouse      = m_currMouse;
    m_prevPadButtons = m_currPadButtons;
    m_mouseDelta     = {0.0f, 0.0f};
    m_scrollDelta    = {0.0f, 0.0f};
}

void Input::pollGamepads() noexcept
{
    for (usize pad = 0u; pad < kMaxGamepads; ++pad)
    {
        const int jid = GLFW_JOYSTICK_1 + static_cast<int>(pad);
        GLFWgamepadstate state{};

        if (glfwJoystickIsGamepad(jid) == GLFW_TRUE &&
            glfwGetGamepadState(jid, &state) == GLFW_TRUE) 
        {
            m_padConnected[pad] = true;

            for (usize b = 0u; b < kPadButtonCount; ++b) 
            {
                m_currPadButtons[pad][b] = (state.buttons[b] == GLFW_PRESS);
            }
            for (usize a = 0u; a < kPadAxisCount; ++a) 
            {
                f32 val = state.axes[a];
                if (a == static_cast<usize>(GamepadAxis::LeftTrigger) ||
                    a == static_cast<usize>(GamepadAxis::RightTrigger)) 
                {
                    val = (val + 1.0f) * 0.5f;
                }
                m_padAxes[pad][a] = val;
            }
        } 
        else 
        {
            m_padConnected[pad] = false;
            m_currPadButtons[pad].fill(false);
            m_padAxes[pad].fill(0.0f);
        }
    }
}

void Input::onKeyEvent(Key key, bool down) noexcept
{
    const auto idx = static_cast<usize>(key);
    if (key != Key::Unknown && idx < kKeyCount)
    {
        m_currKeys[idx] = down;
    }
}

void Input::onMouseButtonEvent(MouseButton button, bool down) noexcept
{
    const auto idx = static_cast<usize>(button);
    if(idx < kMouseCount)
    {
        m_currMouse[idx] = down;
    }
}

void Input::onCursorPosEvent(f32 x, f32 y) noexcept
{
    const glm::vec2 newPos{x, y};
    if (m_firstMouseSample)
    {
        m_mousePos = newPos;
        m_firstMouseSample = false;
        return;
    }

    m_mouseDelta += (newPos - m_mousePos);
    m_mousePos    = newPos;
}

void Input::onScrollEvent(f32 dx, f32 dy) noexcept 
{
    m_scrollDelta.x += dx;
    m_scrollDelta.y += dy;
}

bool Input::isKeyDown(Key key) const noexcept 
{
    const auto idx = static_cast<usize>(key);
    return key != Key::Unknown && idx < kKeyCount && m_currKeys[idx];
}

bool Input::isKeyPressed(Key key) const noexcept 
{
    const auto idx = static_cast<usize>(key);
    return key != Key::Unknown && idx < kKeyCount && m_currKeys[idx] && !m_prevKeys[idx];
}

bool Input::isKeyReleased(Key key) const noexcept 
{
    const auto idx = static_cast<usize>(key);
    return key != Key::Unknown && idx < kKeyCount && !m_currKeys[idx] && m_prevKeys[idx];
}

bool Input::isMouseDown(MouseButton button) const noexcept 
{
    const auto idx = static_cast<usize>(button);
    return idx < kMouseCount && m_currMouse[idx];
}

bool Input::isMousePressed(MouseButton button) const noexcept 
{
    const auto idx = static_cast<usize>(button);
    return idx < kMouseCount && m_currMouse[idx] && !m_prevMouse[idx];
}

bool Input::isMouseReleased(MouseButton button) const noexcept 
{
    const auto idx = static_cast<usize>(button);
    return idx < kMouseCount && !m_currMouse[idx] && m_prevMouse[idx];
}

void Input::setCursorMode(CursorMode mode) noexcept 
{
    m_firstMouseSample = true;
    m_mouseDelta       = {0.0f, 0.0f};
    if (m_window != nullptr) {
        m_window->setCursorMode(mode);
    }
}

CursorMode Input::cursorMode() const noexcept 
{
    return m_window != nullptr ? m_window->cursorMode() : CursorMode::Normal;
}

bool Input::isGamepadConnected(u8 gamepadIndex) const noexcept 
{
    return gamepadIndex < kMaxGamepads && m_padConnected[gamepadIndex];
}

bool Input::isGamepadDown(GamepadButton button, u8 gamepadIndex) const noexcept 
{
    const auto b = static_cast<usize>(button);
    return gamepadIndex < kMaxGamepads && b < kPadButtonCount && m_currPadButtons[gamepadIndex][b];
}

bool Input::isGamepadPressed(GamepadButton button, u8 gamepadIndex) const noexcept 
{
    const auto b = static_cast<usize>(button);
    return gamepadIndex < kMaxGamepads && b < kPadButtonCount &&
           m_currPadButtons[gamepadIndex][b] && !m_prevPadButtons[gamepadIndex][b];
}

bool Input::isGamepadReleased(GamepadButton button, u8 gamepadIndex) const noexcept 
{
    const auto b = static_cast<usize>(button);
    return gamepadIndex < kMaxGamepads && b < kPadButtonCount &&
           !m_currPadButtons[gamepadIndex][b] && m_prevPadButtons[gamepadIndex][b];
}

f32 Input::gamepadAxis(GamepadAxis axis, f32 deadzone, u8 gamepadIndex) const noexcept 
{
    const auto a = static_cast<usize>(axis);
    if (gamepadIndex >= kMaxGamepads || a >= kPadAxisCount || !m_padConnected[gamepadIndex]) {
        return 0.0f;
    }

    const f32 raw = m_padAxes[gamepadIndex][a];
    if (axis == GamepadAxis::LeftTrigger || axis == GamepadAxis::RightTrigger) {
        return raw < deadzone ? 0.0f : raw;
    }

    const f32 mag = std::abs(raw);
    if (mag < deadzone || deadzone >= 1.0f) {
        return 0.0f;
    }
    const f32 rescaled = (mag - deadzone) / (1.0f - deadzone);
    return raw < 0.0f ? -rescaled : rescaled;
}

} // namespace ge::platform
