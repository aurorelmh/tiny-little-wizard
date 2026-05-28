#ifndef _PROJECTILERECTILIGNE_H
#define _PROJECTILERECTILIGNE_H

#include "Projectile.h"

class ProjectileRectiligne : public Projectile {
    public : 
        ProjectileRectiligne(const Vector2<float>& position, const Vector2<float>& size, const std::string& filename, const std::string& nameEntity, Entity::Camps camp, float speed)
            : Entity(position, size, filename, nameEntity, camp),
              Projectile(position, size, filename, nameEntity, camp, speed) {}
        
        void update() { 
            int val;
            (m_camp == Entity::Camps::enemy) ? val = m_speed : val = -m_speed; 
            setPosition(getPosition() + Vector2<float>(0, val));
        }
};

#endif