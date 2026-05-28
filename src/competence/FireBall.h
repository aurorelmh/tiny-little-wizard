#ifndef _FIREBALL_H
#define _FIREBALL_H

#include "Competence.h"

class FireBall : public Competence {

private:
    int m_degats;
    Vector2<float> m_size;

public:
    FireBall(Hero user, "Tire une boule de Feu. Projets Rectilignes. Dégats infligés: "+(std::string) , int cout, Vector2<float>& size) : 
    Competence(user, description, cout), m_size(size) {}

    void use() override {
        new ProjectileRectiligne(m_user.getPosition(), m_size, filename, nameentity, user.m_camp);
    }

    void level_up() override {
        m_size *= 1.05
        m_degats *= 1.05
    }
};

#endif