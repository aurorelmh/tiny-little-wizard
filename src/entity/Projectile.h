#ifndef _PROJECTILE_H
#define _PROJECTILE_H

#include "../utils/Vector2.h"
#include "MoveEntity.h"
#include "../utils/Timer.h"

class Projectile : public MoveEntity {
    protected:
        Entity::Camps m_camp;
        int m_degats;

    public:
        Projectile(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int degats, int speed = 1):
            Entity(position, size, filename, nameEntity, camp),
            MoveEntity(position, size, filename, nameEntity, camp, speed),
            m_camp(camp), m_degats(degats)
        {}

        virtual ~Projectile() {}

        int getDegats() {
            return m_degats;
        }

        void update() override {
            m_position = m_position + Vector2<float>(1.0f, 0.0f) * (m_speed * 0.01f);
            makeBox();
        }
};

#endif // _PROJECTILE_H