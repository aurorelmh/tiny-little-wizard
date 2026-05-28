#ifndef _PROJECTILE_VISE_H
#define _PROJECTILE_VISE_H

#include "Projectile.h"

class ProjectileVise : public Projectile {
    protected:
        Vector2<float> m_cible;

    Vector2<float> calculerMouvement() {
        if (m_cible == getPosition()) {
            return Vector2<float>(0.0f, 0.0f);
        }
        return (m_cible - getPosition()).normalized();
    }
    
    public:

    ProjectileVise(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int speed, const Vector2<float>& cible) 
        : Entity(position, size, filename, nameEntity, camp),
          Projectile(position, size, filename, nameEntity, camp, speed), m_cible(cible) {}
    
    virtual ~ProjectileVise() {}

    void update() override {
        m_position = m_position + calculerMouvement() * m_speed * Timer::dt();
    }
};

#endif // _PROJECTILE_VISE_H