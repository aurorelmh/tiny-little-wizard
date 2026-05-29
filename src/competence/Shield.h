#ifndef _SHIELD_H
#define _SHIELD_H

#include "../entity/Hero.h"
#include "../entity/PVEntity.h"

class Shield : public Competence, public Entity {
    private:
        Vector2<float> m_size;
        int m_nbPV;
        Entity* m_owner;

    public:
        Shield(Hero* user, int cout, const Vector2<float>& size, int nbPV) : 
            Entity(user->getPosition(), size, "assets/player/shield.png", "Shield", Entity::neutral),
            Competence(user, "Bouclie Protecteur", cout, "assets/player/shield_icon.png", "ShieldIcon"), m_size(size), m_nbPV(nbPV), m_owner(user) {
            m_description = "Génère un bouclier. PV du bouclier: "+ std::to_string(m_nbPV);
        }

        virtual ~Shield() {}

        void use(std::vector<std::shared_ptr<Projectile>>& projectileVector, std::vector<std::shared_ptr<Entity>>& entityVector) override {
            Hero* heroOwner = dynamic_cast<Hero*>(m_owner);
            if (heroOwner != nullptr) {
                auto monBouclier = std::make_shared<Shield>(heroOwner, m_cout, m_size, m_nbPV);
                entityVector.push_back(monBouclier);
            }
        }

        void levelUpCompetence() override {
            Competence::levelUpCompetence();
            m_nbPV = static_cast<int>(m_nbPV * 1.1f);
            m_description = "Genere un bouclier. PV du bouclier: " + std::to_string(m_nbPV);
        }

        void update() override {
            if (m_owner != nullptr) {
                this->m_position = m_owner->getPosition();
            }
        }

        virtual void takeDamage(int amount) override {
            m_nbPV -= amount;
            if (m_nbPV <= 0) m_status = dead;
        }
};

#endif //_SHIELD_H