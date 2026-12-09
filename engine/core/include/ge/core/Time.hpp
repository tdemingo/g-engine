#pragma once

#include <ge/core/Types.hpp>

#include <chrono>

namespace ge 
{

    class HighResClock 
    {
    public:
        using Clock     = std::chrono::steady_clock;
        using TimePoint = Clock::time_point;

        HighResClock() noexcept;

        [[nodiscard]] f64 tick() noexcept;

        [[nodiscard]] f64 elapsedSeconds() const noexcept;

    private:
        TimePoint m_startedTime;
        TimePoint m_lastTickTime;
    };

    class FixedTimestep 
    {
    public:
        explicit FixedTimestep(f64 fixedDeltaSeconds = 1.0 / 60.0, 
                            f64 maxFrameTimeSeconds = 0.25) noexcept;

        void accumulate(f64 frameTimeSeconds) noexcept;

        [[nodiscard]] bool consumeStep() noexcept;

        [[nodiscard]] f64 alpha() const noexcept;

        [[nodiscard]] f64 fixedDelta() const noexcept { return m_fixedDelta; }
        [[nodiscard]] f32 fixedDeltaF32() const noexcept { return static_cast<f32>(m_fixedDelta); }

    private:
        f64 m_fixedDelta;
        f64 m_maxFrameTime;
        f64 m_accumulator = 0.0;
    };

}