#ifndef _BOSS_H
#define _BOSS_H

#include "Enemy.h"
#include "ProjectileVise.h"

class Boss : public Enemy {
    private:
        int m_phase;
        int m_attackCounter;

    public:
        Boss(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) 
            : Entity(position, size, filename, nameEntity, Entity::Camps::enemy), 
              PVEntity(position, size, filename, nameEntity, Entity::Camps::enemy, 2000),
              MoveEntity(position, size, filename, nameEntity, Entity::Camps::enemy, 1),
              AttackEntity(position, size, filename, nameEntity, Entity::Camps::enemy),
              Enemy(position, size, filename, nameEntity),
              m_phase(1), m_attackCounter(0) {}
        
        virtual ~Boss() {}

        virtual void updateBoss(std::vector<std::shared_ptr<Projectile>>& m_projectiles, const Vector2<float>& heroPos) {
            m_attackCounter++;
            if (m_attackCounter >= 150) {
                shootVise(m_projectiles, heroPos);
                m_attackCounter = 0;
            }
        }

        void shootVise(std::vector<std::shared_ptr<Projectile>>& projectileVector, const Vector2<float>& heroPos) {
            auto p = std::make_shared<ProjectileVise>(m_position, Vector2<float>(15.0f, 15.0f), "assets/player/fireball.png", "BossProjectile", Entity::Camps::enemy, 4.0f, heroPos);
            projectileVector.push_back(p);
        }

        virtual void render() override {
            Entity::render();
        }
};

#endif