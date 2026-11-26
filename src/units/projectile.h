#pragma once

#include "unit.h"
#include <e172/utility/ptr.h>

namespace proj172::core {

class Projectile : public Unit {
public:
    Projectile(e172::FactoryMeta &&meta);

    // Entity interface
public:
    void proceed(e172::Context *context, e172::EventHandler *eventHandler) override;
    void setMother(const e172::ptr<Unit> &value);

private:
    bool collision(e172::Context *context, const e172::ptr<Unit> &collider);

private:
    static constexpr double DEFAULT_HIT_RADIUS = 16.0;
    static constexpr int DEFAULT_DAMAGE = 4;
    static constexpr int DEFAULT_AVERAGE_LIFE_TIME = 6000;
    static constexpr int DEFAULT_LIFE_TIME_DELTA = 4000;

    e172::ptr<Unit> m_mother;
    e172::ElapsedTimer *m_destroyTimer = nullptr;
    double m_damage;
    int m_lifetimeDelta;
    int m_averageLifetime;
};

} // namespace proj172::core
