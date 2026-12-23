#pragma once

#include <ge/core/Assert.hpp>
#include <ge/core/Containers.hpp>
#include <ge/core/Types.hpp>
#include <ge/platform/Input.hpp>
#include <ge/platform/KeyCodes.hpp>

#include <algorithm>
#include <array>
#include <type_traits>

namespace ge::platform
{

template <typename ActionEnum>
class ActionMap
{
    static_assert(std::is_enum_v<ActionEnum>, "ActionMap requires an enum type with a Count entry");

public:
    static constexpr usize kActionCount = static_cast<usize>(ActionEnum::Count);
    static constexpr usize kMaxBindings = 4u;

    explicit ActionMap(f32 bufferWindowSeconds = 0.12f) noexcept
        : m_bufferWindow(bufferWindowSeconds) {}

    void bindButton(ActionEnum action, Key key)
    {
        auto& keys = slot(action).keys;
        GE_ASSERT(keys.size() < kMaxBindings, "Exceeded max Key bindings for action");
        keys.push_back(key);
    }

    void bindButton(ActionEnum action, GamepadButton button)
    {
        auto& buttons = slot(action).padButtons;
        GE_ASSERT(buttons.size() < kMaxBindings, "Exceeded max GamepadButton bindings for action");
        buttons.push_back(button);
    }

    void bindAxis(ActionEnum action, Key negativeKey, Key positiveKey) 
    {
        auto& axes = slot(action).keyAxes;
        GE_ASSERT(axes.size() < kMaxBindings, "Exceeded max Key axis bindings for action");
        axes.push_back(KeyAxisPair{negativeKey, positiveKey});
    }

    void bindAxis(ActionEnum action, GamepadAxis axis, f32 scale = 1.0f, f32 deadzone = 0.15f) 
    {
        auto& axes = slot(action).padAxes;
        GE_ASSERT(axes.size() < kMaxBindings, "Exceeded max GamepadAxis bindings for action");
        axes.push_back(PadAxisBinding{axis, scale, deadzone});
    }    

    void poll(const Input& input, u8 gamepadIndex = 0u) noexcept 
    {
        for (auto& s : m_slots) 
        {
            bool downNow    = false;
            bool pressedNow = false;

            for (const Key k : s.keys) 
            {
                downNow    = downNow    || input.isKeyDown(k);
                pressedNow = pressedNow || input.isKeyPressed(k);
            }
            for (const MouseButton mb : s.mouseButtons) 
            {
                downNow    = downNow    || input.isMouseDown(mb);
                pressedNow = pressedNow || input.isMousePressed(mb);
            }
            for (const GamepadButton pb : s.padButtons) 
            {
                downNow    = downNow    || input.isGamepadDown(pb, gamepadIndex);
                pressedNow = pressedNow || input.isGamepadPressed(pb, gamepadIndex);
            }

            s.down = downNow;
            if (pressedNow) 
            {
                s.bufferTimer = m_bufferWindow;
            }

            f32 totalAxis = 0.0f;
            for (const KeyAxisPair& pair : s.keyAxes) 
            {
                if (input.isKeyDown(pair.negative)) { totalAxis -= 1.0f; }
                if (input.isKeyDown(pair.positive)) { totalAxis += 1.0f; }
            }
            for (const PadAxisBinding& pad : s.padAxes) 
            {
                totalAxis += input.gamepadAxis(pad.axis, pad.deadzone, gamepadIndex) * pad.scale;
            }
            s.axisValue = std::clamp(totalAxis, -1.0f, 1.0f);
        }
    }

    void injectPress(ActionEnum action) noexcept 
    {
        auto& s       = slot(action);
        s.down        = true;
        s.bufferTimer = m_bufferWindow;
    }

    void injectDown(ActionEnum action, bool isDown) noexcept 
    {
        slot(action).down = isDown;
    }

    void injectAxis(ActionEnum action, f32 value) noexcept 
    {
        slot(action).axisValue = std::clamp(value, -1.0f, 1.0f);
    }

    void decayBuffers(f32 dt) noexcept 
    {
        for (auto& s : m_slots) 
        {
            if (s.bufferTimer > 0.0f) 
            {
                s.bufferTimer = std::max(0.0f, s.bufferTimer - dt);
            }
        }
    }

    [[nodiscard]] bool isDown(ActionEnum action) const noexcept 
    {
        return slot(action).down;
    }

    [[nodiscard]] bool isBuffered(ActionEnum action) const noexcept 
    {
        return slot(action).bufferTimer > 0.0f;
    }

        [[nodiscard]] bool consumePressed(ActionEnum action) noexcept 
        {
        auto& s = slot(action);
        if (s.bufferTimer > 0.0f) 
        {
            s.bufferTimer = 0.0f;
            return true;
        }
        return false;
    }

    [[nodiscard]] f32 axis(ActionEnum action) const noexcept 
    {
        return slot(action).axisValue;
    }
private:
    struct KeyAxisPair 
    {
        Key negative = Key::Unknown;
        Key positive = Key::Unknown;
    };

    struct PadAxisBinding 
    {
        GamepadAxis axis     = GamepadAxis::LeftX;
        f32         scale    = 1.0f;
        f32         deadzone = 0.15f;
    };

    struct Slot 
    {
        InplaceVector<Key, kMaxBindings>            keys;
        InplaceVector<MouseButton, kMaxBindings>    mouseButtons;
        InplaceVector<GamepadButton, kMaxBindings>  padButtons;
        InplaceVector<KeyAxisPair, kMaxBindings>    keyAxes;
        InplaceVector<PadAxisBinding, kMaxBindings> padAxes;

        f32  axisValue   = 0.0f;
        f32  bufferTimer = 0.0f;
        bool down        = false;
    };

    [[nodiscard]] Slot& slot(ActionEnum action) noexcept 
    {
        const auto idx = static_cast<usize>(action);
        GE_ASSERT(idx < kActionCount, "Invalid ActionEnum index");
        return m_slots[idx];
    }

    [[nodiscard]] const Slot& slot(ActionEnum action) const noexcept 
    {
        const auto idx = static_cast<usize>(action);
        GE_ASSERT(idx < kActionCount, "Invalid ActionEnum index");
        return m_slots[idx];
    }

    std::array<Slot, kActionCount> m_slots{};
    f32                            m_bufferWindow = 0.12f;
};

} // namespace ge::platform