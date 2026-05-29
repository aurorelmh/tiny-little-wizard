#include "Game.h"
#include "../theme.h"


#include <iostream>

Game::Game(unsigned int width, unsigned int height) : m_gameState(GameState::PLAY) {
    initGame(width, height);
    loadGame();
}

Game::~Game() { }

void Game::run() {
	gameLoop();
	endGame();
}

void Game::initGame(unsigned int width, unsigned int height) {
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		exit(3);
	}
    Renderer::initialize(width, height);
    Theme::loadTextureMap();
	loadHero(Vector2<float>(50, 50), Vector2<float>(20, 20), "assets/player/p1_walk01.png", "SuperHero");
	m_barre = TextureManager::getInstance()->loadTexture("assets/player/barre.png", "Barre");
    m_vie = TextureManager::getInstance()->loadTexture("assets/player/rouge.png", "Vie");
	m_mana = TextureManager::getInstance()->loadTexture("assets/player/bleu.png", "Mana");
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

void Game::loadBoss(const Vector2<float>& position, const Vector2<float>& size, const std::string &filename, const std::string &nameEntity) {
    auto boss = std::make_shared<Boss>(position, size, filename, nameEntity);
    m_enemies.push_back(boss);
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
			case 's' :
				loadGame("assets/maps/map2.txt");
				break;
			case SDLK_SPACE:
				std::cout << "space down" << ::std::endl;
				m_projectiles.push_back(std::make_shared<ProjectileRectiligne>(m_hero->getPosition(),Vector2<float>(10, 10), "assets/player/laser.png", "LaserHero", Entity::Camps::hero, 15));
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

void Game::update()
{
	Timer::getInstance().update();
	gererVagues();
	m_hero->update();
	for (std::shared_ptr<Enemy> enemy : m_enemies) {
		if (enemy) {
            enemy->update();
            enemy->updateShootTimer(m_projectiles);
            if (auto boss = std::dynamic_pointer_cast<Boss>(enemy)) {
                boss->updateBoss(m_projectiles, m_hero->getPosition());
            }
        }
	}
	for (auto& projectile : m_projectiles) {
        projectile->update(); 
    }
	for (auto& entity : m_entities) {
		entity->update();
	}
	if (!m_hero->isAlive())  {
		m_gameState = GameState::DEAD;
	}
	m_projectiles.erase(std::remove_if(m_projectiles.begin(), m_projectiles.end(), [](const std::shared_ptr<Projectile>& p) { Vector2<float> pos = p->getPosition(); return (pos.getX() < 0 || pos.getX() > JeuESIR::screenWidth || pos.getY() < 0 || pos.getY() > JeuESIR::screenHeight);}),m_projectiles.end());
}

void Game::render() {
	m_map->drawMap();
	m_hero->render();
	for (std::shared_ptr<Enemy> enemy : m_enemies) {
		enemy->render();
    }
	for (auto& projectile : m_projectiles) {
        projectile->render();
    }
	for (auto& entity : m_entities) {
		entity->render();
	}
	updateScore();
	updateLife();
	updateMana();
	Renderer::getInstance()->render();
}

void Game::endGame() {
	std::cout << "Shutting down renderer..." << std::endl;
	Renderer::finalize();
	std::cout << "Shutting down SDL" << std::endl;
	SDL_Quit();
}

void Game::updateScore() {
	std::string score = "SCORE : "+std::to_string(m_hero->getScore());
	Renderer::getInstance()->drawString(score, Vector2<float>(JeuESIR::screenWidth/20, JeuESIR::screenHeight/20), Renderer::getInstance()->font(), {0, 0, 0, 255}, 10);
}

void Game::updateLife() {
    float tauxLife = (float) m_hero->getPV()/ (float) m_hero->getPVMax();
    float pourcentage = tauxLife*100;
	int pourcentage_int = (int) pourcentage;

    Renderer::getInstance()->drawTexture(m_barre.get(), Vector2<float>(m_barre->getWidth()/2+JeuESIR::screenWidth/10*7, JeuESIR::screenHeight/10*9), Vector2<float>(m_barre->getWidth(), m_barre->getHeight()), 0.f);
    for (int i = 0; i < pourcentage_int; i++) {
       Renderer::getInstance()->drawTexture(m_vie.get(), Vector2<float>(JeuESIR::screenWidth/10*7+7+i, JeuESIR::screenHeight/10*9+6.5), Vector2<float>(m_vie->getWidth(), m_vie->getHeight()), 0.f);
    }
}

void Game::updateMana() {
    float tauxMana = (float) m_hero->getMana()/ (float) m_hero->getManaMax();
    float pourcentage = tauxMana*100;
	int pourcentage_int = (int) pourcentage;

    Renderer::getInstance()->drawTexture(m_barre.get(), Vector2<float>(m_barre->getWidth()/2+JeuESIR::screenWidth/10*7, JeuESIR::screenHeight/10*8), Vector2<float>(m_barre->getWidth(), m_barre->getHeight()), 0.f);
    for (int i = 0; i < pourcentage_int; i++) {
       Renderer::getInstance()->drawTexture(m_mana.get(), Vector2<float>(JeuESIR::screenWidth/10*7+7+i, JeuESIR::screenHeight/10*8+6.5), Vector2<float>(m_mana->getWidth(), m_mana->getHeight()), 0.f);
    }
}

void Game::gererVagues() {
	
    if (m_enemies.empty() && !m_waveInProgress) {
        m_currentWave++;
        m_waveChrono = 0.0f; 
        m_waveInProgress = true;
    }

    if (m_waveInProgress) {

		loadGame("assets/maps/map.txt");

        m_waveChrono += Timer::dt(); 
        
        if (m_currentWave == 1) {
            static bool s1 = false, s2 = false, s3 = false;
            
            if (m_waveChrono >= 0.2f && !s1) {
                loadEnemy(Vector2<float>(100, 100), Vector2<float>(50, 50), "assets/enemy/Mechant.png", "V1_E1");
                s1 = true;
            }
            if (m_waveChrono >= 0.4f && !s2) {
                loadEnemy(Vector2<float>(75, 75), Vector2<float>(50, 50), "assets/enemy/Mechant.png", "V1_E2");
                s2 = true;
            }
            if (m_waveChrono >= 0.6f && !s3) {
                loadEnemy(Vector2<float>(125, 125), Vector2<float>(50, 50), "assets/enemy/Mechant.png", "V1_E3");
                s3 = true;
                m_waveInProgress = false; 
                s1 = s2 = s3 = false;   
            }
        }
        else if (m_currentWave == 2) {

			loadGame("assets/maps/map2.txt");

            static bool s1 = false, s2 = false;

            if (m_waveChrono >= 1.0f && !s1) {
                loadEnemy(Vector2<float>(100, 300), Vector2<float>(50, 50), "assets/enemy/Mechant.png", "V2_E1");
                loadEnemy(Vector2<float>(600, 300), Vector2<float>(50, 50), "assets/enemy/Mechant.png", "V2_E2");
                s1 = true;
            }
            if (m_waveChrono >= 4.0f && !s2) {

                loadBoss(Vector2<float>(400, 50), Vector2<float>(100, 100), "assets/enemy/monster1_1.png", "BossV2");
                s2 = true;
                m_waveInProgress = false; 
                s1 = s2 = false;
            }
        }
    }
}
