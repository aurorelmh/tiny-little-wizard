#ifndef _PROJECTILERECTILIGNE_H
#define _PROJECTILERECTILIGNE_H

#include "Projectile.h"

class ProjectileRectiligne : public Projectile {
    public : 
        const float pixel_scale = 750.0f;

        ProjectileRectiligne(const Vector2<float>& position, const Vector2<float>& size, const std::string& filename, const std::string& nameEntity, Entity::Camps camp, float speed)
            : Entity(position, size, filename, nameEntity, 0, camp),
              Projectile(position, size, filename, nameEntity, camp, speed) {}
        
        void update() {
            float direction = (m_camp == Entity::Camps::enemy) ? 1.0f : -1.0f;
            float deplacementY = (m_speed * pixel_scale) * direction * Timer::dt();
            setPosition(getPosition() + Vector2<float>(0, deplacementY));
            makeBox();
        }

        virtual void takeDamage(int amount) override {
            m_status = dead; 
        }
};

#endif