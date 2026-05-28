#include "Game.h"
#include "../theme.h"

#include <iostream>

Game::Game(unsigned int width, unsigned int height) : m_gameState(GameState::PLAY) {
    initGame(width, height);
    loadGame();
}

Game::~Game()
{
}

void Game::run()
{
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

	loadEnemy(Vector2<float>(100, 100), Vector2<float>(50, 50), "assets/enemy/Mechant.png", "Mechant1");

}

void Game::loadGame(const std::string & filename){
    if (m_map != nullptr) {
        m_map->loadMap(filename);
    } else {
        m_map = std::make_shared<Map>(filename);
    }
}

void Game::loadHero(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) {
	m_hero = std::shared_ptr<Hero>(new Hero(position, size, filename, nameEntity));
}

void Game::loadEnemy(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) {
	std::shared_ptr<Enemy> enemy = std::make_shared<Enemy>(position, size, filename, nameEntity);
	m_enemies.push_back(enemy);
}

void Game::gameLoop()
{

	//// The main event loop
	while (m_gameState != GameState::EXIT)
	{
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

void Game::handleEvent()
{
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
				loadGame("assets/maps/map.txt");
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
				loadGame("assets/maps/map2.txt");
				break;
				/*
			case SDLK_SPACE:
				std::cout << "space down" << ::std::endl;
				m_hero->shoot();
				break;
			*/
			/*
			case SDLK_KP_1 :
				std::cout << "Touche [1] : Choix nouvelle compétence 1" << std::endl;
				m_hero->setChoixCompetence(0); 
				break;
			case SDLK_KP_2 :
				std::cout << "Touche [2] : Choix nouvelle compétence 2" << std::endl;
				m_hero->setChoixCompetence(1); 
				break;
			case SDLK_KP_3 :
				std::cout << "Touche [3] : Choix nouvelle compétence 3" << std::endl;
				m_hero->setChoixCompetence(2); 
				break;
            case 'a':
				std::cout << "Touche [A] : Choix compétence 1" << std::endl;
				m_hero->setChoixCompetence(0); 
				break;
			case 'z':
				std::cout << "Touche [Z] : Choix compétence 2" << std::endl;
				m_hero->setChoixCompetence(1); 
				break;
			case 'e':
				std::cout << "Touche [E] : Choix compétence 3" << std::endl;
				m_hero->setChoixCompetence(2); 
				break;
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

void Game::update()
{
	Timer::getInstance().update();
	m_hero->update();
	for (std::shared_ptr<Enemy> enemy : m_enemies) {
		enemy->update();
    }
}

void Game::render()
{
	m_map->drawMap();
	m_hero->render();
	for (std::shared_ptr<Enemy> enemy : m_enemies) {
		enemy->render();
    }
	Renderer::getInstance()->render();
}

void Game::endGame()
{
	std::cout << "Shutting down renderer..." << std::endl;
	Renderer::finalize();
	std::cout << "Shutting down SDL" << std::endl;
	SDL_Quit();
}
