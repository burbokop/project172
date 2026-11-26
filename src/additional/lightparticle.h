#pragma once

#include <e172/entity.h>
#include <e172/math/vector.h>
#include <e172/time/elapsedtimer.h>

namespace proj172::core {

class LightParticle : public e172::Entity {
public:
    static constexpr unsigned PIXEL = 0;
    static constexpr unsigned SQUARE = 1;
    static constexpr unsigned CIRCLE = 2;

    static constexpr int DEFAULT_AVERAGE_LIFE_TIME = 6000;
    static constexpr int DEFAULT_LIFE_TIME_DELTA = 4000;

    static constexpr double STOP_MOVING_VELOCITY = 0.015;

public:
    LightParticle(e172::FactoryMeta &&meta,
                  unsigned shape = PIXEL,
                  int averageLifeTime = DEFAULT_AVERAGE_LIFE_TIME,
                  int lifeTimeDelta = DEFAULT_LIFE_TIME_DELTA);
    void place(e172::Vector<double> pos, e172::Vector<double> vel);

    // Entity interface
public:
    void proceed(e172::Context *context, e172::EventHandler *eventHandler);
    void render(e172::Context *context, e172::AbstractRenderer *renderer);

private:
    e172::Vector<double> m_pos;
    e172::Vector<double> m_vel;

    unsigned m_shape = PIXEL;
    int m_radius = 2;
    uint32_t m_color = 0xff00ff;
    e172::ElapsedTimer *m_destroyTimer = nullptr;
    double m_velocityMultiplier = 0;
};

} // namespace proj172::core
