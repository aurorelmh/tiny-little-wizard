#ifndef _SHIELD_H
#define _SHIELD_H

#include "Competence.h"
#include "../entity/Hero.h"

class Shield : public Competence {
    private:
        Vector2<float> m_size;
        int m_nbPV;

    public:
        Shield(Hero* user, int cout, const Vector2<float>& size, int nbPV) : 
        Competence(user, "Bouclie Protecteur", cout), m_size(size), m_nbPV(nbPV) {
            m_description = "Génère un bouclier. PV du bouclier: "+ std::to_string(m_nbPV) 
        }

        void use() override {
            if (m_user != nullptr) {
                new PVEntity(m_user->getPosition(), m_size, "shield.png", "Shield", Entity::hero, m_nbPV);
                std::cout << "[SORT] Bouclier actif (PV: " << m_nbPV << ")" << std::endl;
            }
        }

        void levelUpCompetence() override {
            Competence::levelUpCompetence();
            m_nbPV = static_cast<int>(m_nbPV * 1.1f);
            m_description = "Genere un bouclier. PV du bouclier: " + std::to_string(m_nbPV);
        }
};

#endif