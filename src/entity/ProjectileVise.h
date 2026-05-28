#ifndef _PROJECTILEVISE_H
#define _PROJECTILEVISE_H

#include "Projectile.h"

class ProjectileVise : public Projectile {

protected:
    Vector2<float> m_cible;

    Vector2<float> calculerMouvement() {
        return (m_cible-getPosition()).normalized();
    } 
    
public:
    ProjectileVise(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Vector2<float>& cible, Camps camp, const int speed = 1): 
    Projectile(position, size, filename, nameEntity, camp, speed), m_cible(cible) {}
    
    void update() override {
        setPosition(getPosition()+calculereMouvement()*m_speed);
    }
};

#endif