#ifndef _FIREBALL_H
#define _FIREBALL_H

#include "Competence.h"
#include "Hero.h"

class FireBall : public Competence {
    private:
        int m_degats;
        Vector2<float> m_size;

    public:
        FireBall(Hero* user, int cout, const Vector2<float>& size, int degats) : 
        Competence(user, "Boule de Feu", cout), m_size(size) {
            m_description = "Tire une boule de Feu. Projets Rectilignes. Dégats infligés: "+ std::string(m_degats); 
        }

        void use() override {
            std::cout << "[SORT] Lancement d'une Boule de Feu via AttackEntity !" << std::endl;
            int vitesseBouleDeFeu = 4 + m_level;
            m_user->shoot("fireball.png", "BouleDeFeu", vitesseBouleDeFeu);
        }

        void levelUpCompetence() override {
            Competence::levelUpCompetence();
            m_size += 2;
            m_degats += 2;
            m_description = "Tire une boule de Feu. Degats: " + std::to_string(m_degats);
        }
};

#endif