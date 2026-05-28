#ifndef _HEAL_H
#define _HEAL_H

#include "Competence.h"

class Heal : public Competence {

private:
    float m_ratio;

public:
    Heal(Hero user, int cout, float ratio) : 
    Competence(user, "Capacité magique qui permet de se soigner. PV soignés :"+(std::string) m_ratio*100+"%.", cout), m_ratio(ratio) {}

    void use() override {
        m_user.setPV(m_user.m_nbPV, m_user.m_maxPV*ratio)
    }

    void level_up() override {
        m_ratio *= 1.1
    }
};

#endif