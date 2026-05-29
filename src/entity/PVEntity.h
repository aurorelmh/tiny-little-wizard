#ifndef _PVENTITY_H
#define _PVENTITY_H

#include "Entity.h"

/// <summary>
/// Classe représentant une entité qui peut se déplacer
/// </summary>
class PVEntity : public virtual Entity {
    private:
        int m_nbPV;
        int m_maxPV;

    public : 
        /// <summary>
        /// Constructeur de l'entité qui peut se déplacer.
        /// </summary>
        /// <param name="position">Position dans le monde.</param>
        /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
        /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
        /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
        PVEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int nbPV):
        Entity(position, size, filename, nameEntity, camp), m_nbPV(nbPV), m_maxPV(nbPV+500){}
        
        virtual ~PVEntity() {}

        int getPV(){ return m_nbPV; }

        int getPVMax() { return m_maxPV; }

        void setPV(int change) {
            m_nbPV += change;
            if (m_nbPV <= 0){
                this->isDead();
            } else if (m_nbPV > m_maxPV) {
                m_nbPV = m_maxPV;
            }
        }

        void setMaxPV(int change) {
            m_maxPV += change;
            m_nbPV = m_maxPV;
        }

        virtual void update() override {}

        virtual void takeDamage(int amount) override {
            m_nbPV -= amount;
            if (m_nbPV < 0) { m_nbPV = 0 ;}
        }
};

#endif //_PVENTITY_H