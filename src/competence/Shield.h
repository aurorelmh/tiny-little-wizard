#ifndef _SHIELD_H
#define _SHIELD_H

#include "Competence.h"

class Shield : public Competence {

private:
    Vector2<float> m_size;
    int m_nbPV;

public:
    Shield(Hero user, "Génère un bouclier. PV du bouclier: "+(std::string) , int cout, Vector2<float>& size, int nbPV) : 
    Competence(user, description, cout), m_size(size), m_nbPV(nbPV) {}

    void use() override {
        new PVEntity(getPosition(), m_size, #filename, #nameEntity, m_user.m_camp, m_nbPV)
    }

    void level_up() override {
        m_nbPV *= 1.1
    }
};

#endif