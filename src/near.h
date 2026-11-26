#pragma once

#include <algorithm>
#include <e172/entity.h>
#include <e172/utility/ptr.h>

namespace proj172::core {

class Capability;
class Unit;

class Near : public e172::Entity {
private:
    static constexpr double DEFAULT_RADIUS_DELTA = 16;
    static constexpr double DEFAULT_RADIUS = 512;
    static constexpr double WARP_RADIUS_MILTIPLIER = 8;

    std::vector<e172::ptr<e172::Entity>> m_entitiesInFocus;
    e172::ptr<Capability> m_center;

    size_t removingIterator = 0;

    double m_radius = 0;
    double m_delta = 0;

    void removeEntities(e172::Context*);
    void addEntities(e172::Context* context);

    double localRadius(const e172::ptr<Unit>& center);

    auto findEntityInFocus(const e172::ptr<e172::Entity>& entity)
    {
        return std::find_if(m_entitiesInFocus.begin(), m_entitiesInFocus.end(), [entity](auto a) {
            return a == entity;
        });
    }

public:
    Near(e172::FactoryMeta&& meta,
        double radius = DEFAULT_RADIUS,
        double delta = DEFAULT_RADIUS_DELTA);

    Near(e172::FactoryMeta&& meta,
        Capability* center,
        double radius = DEFAULT_RADIUS,
        double delta = DEFAULT_RADIUS_DELTA);

    int entityInFocusCount() const;
    e172::ptr<Entity> entityInFocus(int index) const;
    bool containsEntity(const e172::ptr<Entity>& entity) const;

    // Entity interface
public:
    virtual void proceed(e172::Context* context, e172::EventHandler*) override;
    virtual void render(e172::Context* context, e172::AbstractRenderer*) override {};
    e172::ptr<Capability> center() const { return m_center; }
    void setCenter(const e172::ptr<Capability>& center) { m_center = center; }
};

} // namespace proj172::core
