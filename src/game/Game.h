#ifndef _GAME_H
#define _GAME_H

#include "Map.h"
#include "../utils/Timer.h"
#include "../entity/Hero.h"
#include "../entity/Boss.h"
#include "../entity/Enemy.h"
#include "../entity/ProjectileRectiligne.h"
#include "../entity/ProjectileVise.h"
#include "../competence/FireBall.h"
#include "../competence/Heal.h"
#include "../competence/Shield.h"
#include "../config.h"
#include <SDL2/SDL_mixer.h>

/// <summary>
/// Classe représentant la gestion du jeu
/// </summary>
class Game {

private :

	enum class GameState { PLAY, EXIT, DEAD, CHOICE_CAPA, CHOICE_SLOT, START};

	int m_i=0;

	GameState m_gameState;			//Etat du jeu
    std::shared_ptr<Map> m_map;		//Carte du jeu
	std::shared_ptr<Hero> m_hero;	//Personnage dans le jeu
	std::vector<std::shared_ptr<Projectile>> m_projectiles; // Projectiles dans le jeu
	std::vector<std::shared_ptr<Entity>> m_entities; // Entities dans le jeu

	std::shared_ptr<Texture> m_barre;
    std::shared_ptr<Texture> m_vie;
	std::shared_ptr<Texture> m_mana;

	std::shared_ptr<Texture> m_gameover;
	std::shared_ptr<Texture> m_gameover2;
	std::shared_ptr<Texture> m_choosecapa;
	std::shared_ptr<Texture> m_card; 
	std::shared_ptr<Texture> m_start;
	std::shared_ptr<Texture> m_wizard_left;
	std::shared_ptr<Texture> m_wizard_right;
	std::shared_ptr<Texture> m_wizard_top;

	std::vector<std::shared_ptr<Enemy>> m_enemies;

	Mix_Music* m_music;

	float m_waveChrono = 0.0f;
	int m_currentWave = 0;
    bool m_waveInProgress = false;

public : 
    /// <summary>
	/// Constructeur permattant d'initialiser la fen�tre du jeu.
	/// </summary>
	/// <param name="width">Taille de la fenêtre</param>
	/// <param name="height">Taille de la fenêtre</param>
	Game(unsigned int width, unsigned int height);
	/// <summary>
	/// Destucteur
	/// </summary>
	virtual ~Game();

	/// <summary>
	/// Fonction permettant de lancer le jeu.
	/// </summary>
	void run();

private : 

	/// <summary>
	/// Initialise les paramètres de la fenêtre et le jeu.
	/// </summary>
	/// <param name="width">Taille de la fenêtre</param>
	/// <param name="height">Taille de la fenêtre</param>
	void initGame(unsigned int width, unsigned int height);
	/// <summary>
	/// Charge la carte du jeu
	/// </summary>
	/// <param name="width">nom et chemin du fichier contenant la carte du jeu.</param>
	void loadGame(const std::string & filename = "assets/maps/map.txt");
	/// <summary>
	/// Charge lles caractéristique du personnage.
	/// </summary>
	/// <param name="position">Position dans le monde.</param>
    /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
    /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
	void loadHero(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity);
	/// <summary>
	/// Charge lles caractéristique du personnage.
	/// </summary>
	/// <param name="position">Position dans le monde.</param>
    /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
    /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
	void loadEnemy(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity);
	/// <summary>
	/// Charge lles caractéristique du personnage.
	/// </summary>
	/// <param name="position">Position dans le monde.</param>
    /// <param name="size">Taille (largeur et hauteur) de l'entité.</param>
    /// <param name="filename">nom et chemin du fichier contenant la texture.</param>
    /// <param name="nameEntity">Nom donné à l'entité pour l'associer à la texture</param>
	void loadBoss(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity);

    /// <summary>
	/// Boucle principale du jeu, permet de gérer toutes les "tapes d'un tour de jeu.
	/// </summary>
	void gameLoop();
	/// <summary>
	/// Gestion des évènements du jeu.
	/// </summary>
	void handleEvent();
	/// <summary>
	/// Fonction permettant de mettre à jour tous les éléments du jeu.
	/// </summary>
	void update();
	/// <summary>
	/// Fonction pour mettre à jour le renderer.
	/// </summary>
	void render();
	/// <summary>
	/// Fonction pour quitter le jeu et terminer SDL.
	/// </summary>
	void endGame();

	void updateScore();

	void updateLife();

	void updateMana();

	Competence * loopChoixCapacite();

	void loopChoixSlot(Competence * competence);

	Competence * handleEvent_capa(std::vector<Competence*> competences);

	void handleEvent_slot(Competence * competence);

	void loopGameOver();

	void loopStart();

	void handleEvent_start();

	void handleEvent_GameOver();

	void gererVagues();

	void handleCollisions(Hero& hero, std::vector<std::shared_ptr<Enemy>>& enemies, std::vector<std::shared_ptr<Projectile>>& projectiles);
};

#endif //_GAME_H