#ifndef _ENEMY_H
#define _ENEMY_H

#include "PVEntity.h"
#include "MoveEntity.h"
#include "AttackEntity.h"
#include "ProjectileRectiligne.h"
#include "../utils/Timer.h"
#include <iostream>
#include <vector>
#include <string>
#include <random>

class Enemy : public virtual PVEntity, public virtual MoveEntity, public virtual AttackEntity {
    private : 
        Vector2<float> m_direction;
        int m_DirectionTimer = 50;
        float m_shootTimer = 0.0f; 
        float m_shootInterval = 300.0f;

        void calculerDirection() {
            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_int_distribution<> dis(-1, 1); 
            static std::uniform_int_distribution<> timeDis(30, 90);

            // Choix d'une direction aléatoire en X et en Y
            m_direction[0] = static_cast<float>(dis(gen)); 
            m_direction[1] = static_cast<float>(dis(gen));

            // On réinitialise le timer pour maintenir cette direction pendant un moment
            m_DirectionTimer = timeDis(gen);
        } 

    public :
        Enemy(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) : 
            Entity(position, size, filename, nameEntity, Entity::Camps::enemy),
            PVEntity(position, size, filename, nameEntity, Entity::Camps::enemy, 1000),     
            MoveEntity(position, size, filename, nameEntity, Entity::Camps::enemy, 250),   
            AttackEntity(position, size, filename, nameEntity, Entity::Camps::enemy) {
            calculerDirection();
        }

        virtual ~Enemy() {
        }

        // Cycle de vie du jeu
        virtual void update() override {
            m_DirectionTimer--;
            if (m_DirectionTimer <= 0) calculerDirection();
            m_position = m_position + (m_direction * m_speed * Timer::getInstance().dt());
            makeBox();
        }

        void render() override {
            Entity::render();
        }

        // Gestion des PV
        virtual void takeDamage(int amount) override {
            PVEntity::takeDamage(amount);
            if (getPV() <= 0) m_status = Entity::dead;
        }   

        bool isAlive() const {
            return m_status == alive;
        }

        void updateShootTimer(std::vector<std::shared_ptr<Projectile>>& projectileVector) {
            m_shootTimer++;
            if (m_shootTimer >= m_shootInterval) {
                shoot(projectileVector, Vector2<float>(0, 0)); 
                m_shootTimer = 0.0f;
            }
        }

        void shoot(std::vector<std::shared_ptr<Projectile>>& projectileVector, const Vector2<float>& targetPos) {
            auto projectile = std::make_shared<ProjectileRectiligne>(m_position, Vector2<float>(10.0f, 10.0f), "assets/player/laser.png", "ProjectileEnnemi", Entity::Camps::enemy, 10.0);
            projectileVector.push_back(projectile);
        }
};

#endif