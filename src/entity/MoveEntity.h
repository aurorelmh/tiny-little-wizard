#ifndef _MOVEENTITY_H
#define _MOVEENTITY_H

#include "Entity.h"

/// <summary>
/// Classe représentant une entité qui peut se déplacer
/// </summary>
class MoveEntity : public Entity {

public : 
    /// <summary>
	/// Constructeur de l'entité qui peut se déplacer.
	/// </summary>
	/// <param name="position">Position dans le monde.</param>
    /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
    /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
    MoveEntity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp):
    Entity(position, size, filename, nameEntity, camp){}
    virtual ~MoveEntity();

    void setPosition(const Vector2<float>& position) {
        m_position = position;
    }

};

#endif //_MOVEENTITY_H