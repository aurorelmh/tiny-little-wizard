#ifndef _FIREBALL_H
#define _FIREBALL_H

#include "Competence.h"
#include "../entity/Hero.h"
#include "../entity/ProjectileRectiligne.h"

class FireBall : public Competence {
    private:
        int m_degats;
        Vector2<float> m_size;

    public:
        FireBall(Hero* user, int cout, const Vector2<float>& size, int degats) : 
        Competence(user, "Boule de Feu", cout, "assets/player/fireball_icon.png", "FireBallIcon"), m_size(size), m_degats(degats) {
            m_description = "Tire une boule de Feu. Projets Rectilignes. Dégats infligés: "+ std::to_string(m_degats); 
        }

        virtual ~FireBall() {}

        void use(std::vector<std::shared_ptr<Projectile>>& projectileVector, std::vector<std::shared_ptr<Entity>>& entityVector) override {
            std::cout << "[SORT] Lancement d'une Boule de Feu !" << std::endl;
            int vitesseBouleDeFeu = 4 + m_level;
            m_user->shoot<ProjectileRectiligne>(projectileVector, "assets/player/fireball.png", "BouleDeFeu", vitesseBouleDeFeu);
        }

        void levelUpCompetence() override {
            Competence::levelUpCompetence();
            m_size += Vector2<float>(2.0f, 2.0f);
            m_degats += 2;
            m_description = "Tire une boule de Feu. Degats: " + std::to_string(m_degats);
        }
};

#endif //_FIREBALL_H