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

    template <class T, class... Args>
    void shoot(std::vector<std::shared_ptr<Projectile>>& projectileVector, const std::string &filename, const std::string &nameEntity, Args&&... args){
        projectileVector.push_back(std::make_shared<T>(m_position, m_size, filename, nameEntity, m_camp, std::forward<Args>(args)...));
    }
};

#endif //_ATTACKENTITY_H