#ifndef _PROJECTILE_VISE_H
#define _PROJECTILE_VISE_H

#include "Projectile.h"

class ProjectileVise : public Projectile {
    protected:
        Vector2<float> m_cible;

    Vector2<float> calculerMouvement() {
        Vector2<float> direction = m_cible - getPosition();
        float longueur = std::sqrt(direction.getX() * direction.getX() + direction.getY() * direction.getY());
        if (longueur < 1.0f) return Vector2<float>(0.0f, 0.0f);
        return direction.normalized();
    }
    
    public:

    ProjectileVise(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int speed, const Vector2<float>& cible) 
        : Entity(position, size, filename, nameEntity, camp),
          Projectile(position, size, filename, nameEntity, camp, speed), m_cible(cible) {}
    
    virtual ~ProjectileVise() {}

    void update() override {
        m_position = m_position + (calculerMouvement() * m_speed * 0.05f);
        makeBox();
    }

    virtual void takeDamage(int amount) override {}
};

#endif // _PROJECTILE_VISE_H