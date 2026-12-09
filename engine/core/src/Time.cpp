#include <ge/core/Time.hpp>

#include <algorithm>

namespace ge 
{

    HighResClock::HighResClock() noexcept
        : m_startedTime(Clock::now())
        , m_lastTickTime(m_startedTime) {}

    f64 HighResClock::tick() noexcept 
    {
        const TimePoint now = Clock::now();
        const std::chrono::duration<f64> delta = now - m_lastTickTime;
        m_lastTickTime = now;
        return delta.count();
    }

    f64 HighResClock::elapsedSeconds() const noexcept 
    {
        const std::chrono::duration<f64> elapsed = Clock::now() - m_startedTime;
        return elapsed.count();
    }

    FixedTimestep::FixedTimestep(f64 fixedDeltaSeconds, f64 maxFrameTimeSeconds) noexcept
        : m_fixedDelta(fixedDeltaSeconds)
        , m_maxFrameTime(maxFrameTimeSeconds) {}

    void FixedTimestep::accumulate(f64 frameTimeSeconds) noexcept 
    {
        if(frameTimeSeconds < 0.0) 
        {
            return;
        }
        m_accumulator += std::min(frameTimeSeconds, m_maxFrameTime);
    }

    bool FixedTimestep::consumeStep() noexcept
    {
        if(m_accumulator >= m_fixedDelta)
        {
            m_accumulator -= m_fixedDelta;
            return true;
        }
        return false;
    }

    f64 FixedTimestep::alpha() const noexcept
    {
        return m_accumulator / m_fixedDelta;
    }

}