#ifndef _HERO_H
#define _HERO_H

#include "PVEntity.h"
#include "MoveEntity.h"
#include "AttackEntity.h"
#include "../competence/Competence.h"
#include <iostream>
#include <vector>
#include <string>

class Hero : public PVEntity, public MoveEntity, public AttackEntity {
    private : 
        int m_mana;
        int m_mana_max;

        int m_score;
        int m_xp;
        int m_level;

        bool m_upPressed = false;
        bool m_downPressed = false;
        bool m_leftPressed = false;
        bool m_rightPressed = false;

        Competence* m_competences[5];

    public :
        Hero(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) : 
            Entity(position, size, filename, nameEntity, 20, Entity::Camps::hero),
            PVEntity(position, size, filename, nameEntity, Entity::Camps::hero, 500),     
            MoveEntity(position, size, filename, nameEntity, Entity::Camps::hero, 1),   
            AttackEntity(position, size, filename, nameEntity, Entity::Camps::hero) {
            m_xp = 0;
            m_score = 0;
            m_level = 1;
            m_mana = 100;
            m_mana_max = 100;
            for (int i = 0; i < 5; ++i) {
                m_competences[i] = nullptr;
            }
        }

        virtual ~Hero() {
            for (int i = 0; i < 5; ++i) {
                if (m_competences[i] != nullptr) {
                    delete m_competences[i];
                }
            }   
        }

        // Cycle de vie du jeu
        virtual void update() override {
            if (!this->isAlive()) {
                std::cout << "GAME OVER : Le Héros n'a plus de PV !" << std::endl; return; 
                return;
            }
            /*
            this->checkLevelUp();
            */

            if (m_leftPressed) { this->goLeft(); }
            if (m_rightPressed) { this->goRight(); }
            if (m_upPressed) { this->goUp(); }
            if (m_downPressed) { this->goDown(); }

            /*
            if (this->searchCollision()) {
                this->takeDamage(1);   
                this->addScore(-10.0f);
                std::cout << "[COLLISION] -1 PV, -10 points !" << std::endl;
            }
            */
        }

        

        virtual void render() override {
            Entity::render();
        }

<<<<<<< HEAD
=======
        int getLevel() const { return m_level; }
        
        void addXp(int amount) { 
            m_xp += amount; 
            checkLevelUp();
        }

>>>>>>> 8441ee3b21a5a0200e2c9579bc63e547036164ca
        // Gestion des compétences
        bool checkLevelUp() {
            int xpRequis = m_level * 100;
            if (m_xp >= xpRequis) {
                m_xp -= xpRequis;
                m_level++;
                std::cout << "\n======= LEVEL UP ! Le Héros passe Niveau " << m_level << " ! =======" << std::endl;
                for (Competence* comp : m_competences) {
                    if (comp != nullptr) {
                        comp->levelUpCompetence(); 
                    }
                }
                return true;
            }
            return false;
        }

        void utiliserCompetenceParIndex(int index, std::vector<std::shared_ptr<Projectile>>& projectileVector, std::vector<std::shared_ptr<Entity>>& entityVector) {
            if (index < 0 || index >= 5) return;
            int cout = m_competences[index]->getCout();
            if (m_competences[index] != nullptr && canUseMana(cout)) {
                m_competences[index]->use(projectileVector, entityVector); 
                setMana(-cout); 
            } else {
                std::cout << "[INFO] Le slot " << (index + 1) << " est vide !" << std::endl;
            }
        }

        void ajouterCompetenceChoisie(Competence* newComp) {
            if (newComp == nullptr) return;
            for (int i = 0; i < 5; ++i) {
                if (m_competences[i] == nullptr) {
                    m_competences[i] = newComp;
                    std::cout << "[SUCCÈS] '" << newComp->getName() << "' équipée au slot " << (i + 1) << std::endl;
                    return;
                }
            }
            std::cout << "[SLOTS PLEINS] Remplacement de la compétence du slot 1 !" << std::endl;
            delete m_competences[0]; 
            m_competences[0] = newComp;
        }

        void afficherMenuChoix(const std::vector<Competence*>& options) {
            std::cout << "--- MENU DE SÉLECTION ---" << std::endl;
            for (size_t i = 0; i < options.size(); ++i) {
                if (options[i] != nullptr) {
                    std::cout << "[" << (i + 1) << "] " << options[i]->getName() << std::endl;
                }
            }
            std::cout << "[0] Ne rien choisir (Garder mon build actuel)" << std::endl;
        }

        // Setters des touches
        void setUpPressed(bool pressed) { m_upPressed = pressed; }
        void setDownPressed(bool pressed) { m_downPressed = pressed; }
        void setLeftPressed(bool pressed) { m_leftPressed = pressed; }
        void setRightPressed(bool pressed) { m_rightPressed = pressed; }

        // Gestion des PV
        virtual void takeDamage(int amount) {
            this->setPV(-amount);
            std::cout << "[DÉGÂTS] Le Héros perd " << amount << " PV. Restant : " << this->getPV() << std::endl;
        }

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

        bool canUseMana(int cout) const {
            return m_mana >= cout;
        }

        void setMana(int cout) {
            m_mana += cout;
        }

        // Getters / Setters
        float getScore() const { return m_score; }
        void addScore(float points) { m_score += points; }

        int getMana() { return m_mana; }
        int getManaMax() { return m_mana_max; }

        void setCompetence(const int i, Competence * c) {
            m_competences[i] = c;
        }
        Competence * getCompetence(const int i) {
            return m_competences[i];
        }
};

#endif
