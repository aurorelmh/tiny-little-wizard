#ifndef _PVENTITY_H
#define _PVENTITY_H

#include "Entity.h"

/// <summary>
/// Classe représentant une entité qui possède des PV
/// </summary>
class PVEntity : virtual public Entity {

private:
    int m_nbPV;
    int m_maxPV;

public : 
    PVEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp, int nbPV):
    Entity(position, size, filename, nameEntity, camp), m_nbPV(nbPV), m_maxPV(nbPV){}
    
    virtual ~PVEntity();

    int getPV(){ return m_nbPV; }

    void setPV(int change){
        m_nbPV += change;
        if (m_nbPV <= 0){
            setStatus(Status stat);
        } else if (m_nbPV > m_maxPV) {
            m_nbPV = m_maxPV;
        }
    }

    void setMaxPV(int change){
        m_maxPV += change;
        m_nbPV = m_maxPV;
    }

};

#endif