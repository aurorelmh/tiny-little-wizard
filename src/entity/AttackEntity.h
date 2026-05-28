#ifndef _ATTACKENTITY_H
#define _ATTACKENTITY_H

#include "Entity.h"

/// <summary>
/// Classe représentant une entité qui peut attaquer
/// </summary>
class AttackEntity : public Entity {

public : 
    /// <summary>
	/// Constructeur de l'entité qui peut attaquer.
	/// </summary>
	/// <param name="position">Position dans le monde.</param>
    /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
    /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
    AttackEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp):
    Entity(position, size, filename, nameEntity, camp){}
    virtual ~AttackEntity(){}

    void throwProjectile(){}

};

#endif //_ATTACKENTITY_H