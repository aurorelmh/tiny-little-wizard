#ifndef _ENEMY_H
#define _ENEMY_H



#include "PVEntity.h"
#include "MoveEntity.h"
#include "AttackEntity.h"
#include <iostream>
#include <vector>
#include <string>
#include <random>

class Enemy : public PVEntity, public MoveEntity, public AttackEntity {
    private : 
        Vector2<float> m_direction;
        int m_DirectionTimer = 50;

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
            MoveEntity(position, size, filename, nameEntity, Entity::Camps::enemy, 1),   
            AttackEntity(position, size, filename, nameEntity, Entity::Camps::enemy) 
        
        {
        }

        virtual ~Enemy() {
        }

        // Cycle de vie du jeu
        virtual void update() override {

            m_DirectionTimer--;


            if (m_DirectionTimer <= 0) {
                calculerDirection();
            }

            m_position = m_position + m_direction * m_speed * Timer::dt();

        }

        virtual void render() override {
            Entity::render();
        }

        /*
        // Gestion des PV
        virtual void takeDamage(int amount) override {
            this->setPV(amount);
            std::cout << "[DÉGÂTS] Le Héros perd " << amount << " PV. Restant : " << this->getPV() << std::endl;
        }
        */

        virtual bool isAlive() const {
            return m_status == alive;
        }

        /*
        // Gestion Attack
        virtual void shoot() override {
            int vitesseProjectileDynamique = 4 * m_level;
            AttackEnttity::shoot("balle_hero.png", "ProjectileHero", v_dynamique);
        }
        */


};

#endif