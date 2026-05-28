#ifndef _ENTITY_H
#define _ENTITY_H


#include "../utils/Vector2.h"
#include "../game/Game.h"
#include "../game/Map.h"
#include "../graphics/Renderer.h"
#include "../graphics/Texture.h"
#include "../graphics/TextureManager.h"
#include <set>
#include <iostream>

class Entity {

private:
    static std::set<Entity*> s_contenant;

public:
    typedef enum {neutral, enemy, hero} Camps;
    typedef enum {alive, dead} Status;

protected:

    Vector2<float> m_position;          //Position de l'entité dans le monde
    Vector2<float> m_size;              //Taille (width-height) de l'entie
    std::shared_ptr<Texture> m_texture; //Texture associé à l'entité
    std::string m_nameEntity;           //Nom de l'entité dans la liste
    float m_perception;                 //Distance de perception de l'entité
    Camps m_camp;
    Status m_status;

public : 
    /// <summary>
	/// Constructeur de l'entité.
	/// </summary>
	/// <param name="position">Position dans le monde.</param>
    /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
    /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
    Entity(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity, Camps camp=neutral, int numMap);

    /// <summary>
	/// Destucteur de l'entité.
	/// </summary>
    virtual ~Entity();

    const Vector2<float> & getPosition() ;
    const Vector2<float> & getSize();
    std::vector<Vector2<float>> * makeBox();
    std::vector<Vector2<float>> * makeBoxPerception(const std::vector<Vector2<float>> & box);

    /// <summary>
	/// Permet de charger la texutre et de l'associer à l'entité.
	/// </summary>
     /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
    void loadTexture(const std::string &filename, const std::string &nameEntity);
    
    /// <summary>
	/// Met à jour les caractéristiques de l'entité.
	/// </summary>
    virtual void update() = 0;

    /// <summary>
	/// Affichage de l'entité dans la fenêtre du jeu.
	/// </summary>
    virtual void render();

    /// <summary>
	/// Perçoit les obstacles/ennemis (autres entités) autour de lui
	/// </summary>
    /// <returns> Les entités perçues autour de la position de notre entité </returns> 
    template <class T>
	std::vector<T*> perceive();

    void isDead();

};

#endif //_ENTITY_H