#ifndef _ATTACKENTITY_H
#define _ATTACKENTITY_H

#include "Entity.h"
#include "Projectile.h"

/// <summary>
/// Classe représentant une entité qui peut attaquer
/// </summary>
class AttackEntity : virtual public Entity {

public : 
    AttackEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp):
    Entity(position, size, filename, nameEntity, camp){}

    virtual ~AttackEntity(){}

    void shoot(const std::string &filename, const std::string &nameEntity, int speed=1){
        new Projectile(m_position, m_size, filename, nameEntity, m_camp, speed);
    }

};

#endif //_ATTACKENTITY_H