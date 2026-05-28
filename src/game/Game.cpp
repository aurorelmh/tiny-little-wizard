#include "Game.h"
#include "../theme.h"


#include <iostream>

Game::Game(unsigned int width, unsigned int height) : m_gameState(GameState::PLAY) {
    initGame(width, height);
    loadGame("assets/maps/map.txt");
}

Game::~Game() {
}

void Game::run() {
	gameLoop();
	endGame();
}

void Game::initGame(unsigned int width, unsigned int height) {
    // 1 - Initialization of SDL
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		exit(3);
	}
    Renderer::initialize(width, height);
    //Load Texture
    Theme::loadTextureMap();
	//Load Hero
	loadHero(Vector2<float>(50, 50), Vector2<float>(20, 20), "assets/player/p1_walk01.png", "SuperHero");

}

void Game::loadGame(const std::string & filename){
    m_map = std::make_shared<Map>(filename);
}

void Game::loadHero(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) {
	m_hero = std::shared_ptr<Hero>(new Hero(position, size, filename, nameEntity));
}

void Game::gameLoop() {
	//// The main event loop
	while (m_gameState != GameState::EXIT) {
		Timer::getInstance().start();
		// 1 - We handle events 
		handleEvent();
		// 2 - We update the simulation
		update();
		// 3 - We render the scene
		render();
		//4 - We limit the frame rate
		Uint64 frameTime = Timer::getInstance().getTicks();
		if(TICKS_PER_FRAME > frameTime) {
			SDL_Delay( TICKS_PER_FRAME - frameTime);
		}

	}
}

void Game::handleEvent() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type)
		{
		case SDL_QUIT:
			std::cout << "Exit signal detected" << ::std::endl;
			m_gameState = GameState::EXIT;
			break;
		case SDL_KEYDOWN:
			switch (event.key.keysym.sym)
			{
			case 'q':
				std::cout << "Exit signal detected" << ::std::endl;
				m_gameState = GameState::EXIT;
				break;
			case SDLK_RETURN:
				std::cout << "Enter" << ::std::endl;
				break;
			case SDLK_RIGHT:
				std::cout << "Right down" << ::std::endl;
				m_hero->setRightPressed(true);
				break;
			case SDLK_LEFT:
				std::cout << "Left down" << ::std::endl;
				m_hero->setLeftPressed(true);
				break;
			case SDLK_UP:
				std::cout << "Up down" << ::std::endl;
				m_hero->setUpPressed(true);
				break;
			case SDLK_DOWN:
				std::cout << "Down down" << ::std::endl;
				m_hero->setDownPressed(true);
				break;
			case SDLK_SPACE:
				std::cout << "space down" << ::std::endl;
				m_projectiles.push_back(std::make_shared<ProjectileRectiligne>(
					m_hero->getPosition(),
					Vector2<float>(10, 10),
					"assets/player/laser.png",
					"LaserHero",
					Entity::Camps::hero, 
					5                                 
				));
				break;
			case SDLK_KP_1 :
				std::cout << "Touche [1] : Choix nouvelle compétence 1" << std::endl;
				m_hero->ajouterCompetenceChoisie(new FireBall(m_hero.get(), 10, Vector2<float>(20.0f, 20.0f), 25)); 
				break;
			case SDLK_KP_2 :
				std::cout << "Touche [2] : Choix nouvelle compétence 2" << std::endl;
				m_hero->ajouterCompetenceChoisie(new Heal(m_hero.get(), 15, 4)); 
				break;
			case SDLK_KP_3 :
				std::cout << "Touche [3] : Choix nouvelle compétence 3" << std::endl;
				m_hero->ajouterCompetenceChoisie(new Shield(m_hero.get(), 20, Vector2<float>(50.0f, 50.0f), 150));
				break;
			case SDLK_KP_4 :
				std::cout << "[CHOIX] Option 4 : Aucune action définie" << std::endl;
    			break;
			case 'a':
				std::cout << "Touche [A] : Choix compétence 1" << std::endl;
				m_hero->utiliserCompetenceParIndex(0, m_projectiles, m_entities);
				break;
			case 'z':
				std::cout << "Touche [Z] : Choix compétence 2" << std::endl;
				m_hero->utiliserCompetenceParIndex(1, m_projectiles, m_entities);
				break;
			case 'e':
				std::cout << "Touche [E] : Choix compétence 3" << std::endl;
				m_hero->utiliserCompetenceParIndex(2, m_projectiles, m_entities);
			/*
			case 'r':
				std::cout << "Touche [R] : Choix compétence 4" << std::endl;
				m_hero->setChoixCompetence(3); 
				break;
			case 't':
				std::cout << "Touche [T] : Choix compétence 5" << std::endl;
				m_hero->setChoixCompetence(4); 
				break;
			*/
			default:
				break;
			}
			break;
		case SDL_KEYUP:
			switch (event.key.keysym.sym) {
			case SDLK_LEFT:
				std::cout << "Left up" << ::std::endl;
				m_hero->setLeftPressed(false);
				break;
			case SDLK_RIGHT:
				std::cout << "Right up" << ::std::endl;
				m_hero->setRightPressed(false);
				break;
			case SDLK_UP:
				std::cout << "up up" << ::std::endl;
				m_hero->setUpPressed(false);
				break;
			case SDLK_DOWN:
				std::cout << "down up" << ::std::endl;
				m_hero->setDownPressed(false);
				break;
			case SDLK_SPACE:
				std::cout << "space up" << ::std::endl;
				break;
			default:
				break;
			}
			break;
		default:
			break;
		}
	}

}

void Game::update() {
	Timer::getInstance().update();
	m_hero->update();
	for (auto& projectile : m_projectiles) {
        projectile->update(); 
    }
	for (auto& entity : m_entities) {
		entity->update();
	}
	m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [](const std::shared_ptr<Projectile>& p) {
                return p->getPosition().getX() > JeuESIR::screenWidth;
            }),
        m_projectiles.end()
    );
}

void Game::render() {
	m_map->drawMap();
	m_hero->render();
	for (auto& projectile : m_projectiles) {
        projectile->render();
    }
	for (auto& entity : m_entities) {
		entity->render();
	}
	Renderer::getInstance()->render();
}

void Game::endGame() {
	std::cout << "Shutting down renderer..." << std::endl;
	Renderer::finalize();
	std::cout << "Shutting down SDL" << std::endl;
	SDL_Quit();
}