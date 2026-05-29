#ifndef _HEAL_H
#define _HEAL_H

#include "Competence.h"
#include "../entity/Hero.h"

class Heal : public Competence {
    private:
        int m_ratio;

    public:
        Heal(Hero* user, int cout, float ratio) : 
        Competence(user, "Soin Magique", cout, "assets/player/heal_icon.png", "HealIcon"), m_ratio(ratio) {
            m_description = "Capacité magique qui permet de se soigner de "+ std::to_string((int)(m_ratio*100)) + "%";
        }

        virtual ~Heal() {}

        void use(std::vector<std::shared_ptr<Projectile>>& projectileVector, std::vector<std::shared_ptr<Entity>>& entityVector) override {
            if (m_user != nullptr) {
                int montantSoin = 5 * m_ratio;
                m_user->setPV(montantSoin);
                std::cout << "[SORT] Le Heros se soigne de " << montantSoin << " PV." << std::endl;
            }
        }

        void levelUpCompetence() {
            Competence::levelUpCompetence();
            m_ratio += 2;
            m_description = "Capacite magique qui permet de se soigner de " + std::to_string(m_ratio * 100) + "%";
        }
};

#endif