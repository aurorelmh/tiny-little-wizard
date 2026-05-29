#include "Game.h"
#include "../theme.h"


#include <iostream>

bool checkCollision(const std::vector<float>& boxA, const std::vector<float>& boxB) {
	bool hit =  boxA[0] < boxB[2] && 
		boxA[2] > boxB[0] &&  
		boxA[1] < boxB[3] &&  
		boxA[3] > boxB[1];  
	if (hit) std::cout << "[COLLISION]" << std::endl;
    return hit; 
}

Game::Game(unsigned int width, unsigned int height) : m_gameState(GameState::START) {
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
	loadHero(Vector2<float>(JeuESIR::screenWidth/2, JeuESIR::screenHeight/2), Vector2<float>(20, 20), "assets/player/back_right_wizard.png", "Player");
	m_barre = TextureManager::getInstance()->loadTexture("assets/player/barre.png", "Barre");
    m_vie = TextureManager::getInstance()->loadTexture("assets/player/rouge.png", "Vie");
	m_mana = TextureManager::getInstance()->loadTexture("assets/player/bleu.png", "Mana");
	m_gameover = TextureManager::getInstance()->loadTexture("assets/maps/game_over.png", "GameOver");
	m_gameover2 = TextureManager::getInstance()->loadTexture("assets/maps/game_over2.png", "GameOver2");
	m_choosecapa = TextureManager::getInstance()->loadTexture("assets/maps/fond_skills.png", "ChooseCapa");
	m_card = TextureManager::getInstance()->loadTexture("assets/player/card2.png", "CarteCapa"); 
	m_start = TextureManager::getInstance()->loadTexture("assets/maps/start.png", "Start"); 
	m_wizard_left = TextureManager::getInstance()->loadTexture("assets/player/front_left_wizard.png", "Left"); 
	m_wizard_right = TextureManager::getInstance()->loadTexture("assets/player/front_right_wizard.png", "Right"); 
	m_wizard_top = TextureManager::getInstance()->loadTexture("assets/player/back_right_wizard.png", "Top"); 

	if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        SDL_Log("SDL init failed: %s", SDL_GetError());
    }

    // 2. Initialize Mixer (supports MP3/OGG)
    int flags = MIX_INIT_MP3 | MIX_INIT_OGG;
    if ((Mix_Init(flags) & flags) != flags) {
        SDL_Log("Mixer init failed: %s", Mix_GetError());
    }

    // 3. Open Audio Device
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        SDL_Log("Mixer OpenAudio failed: %s", Mix_GetError());
    }

    // 4. Load and Play Music
    m_music = Mix_LoadMUS("assets/music.mp3");
    if (!m_music) {
        SDL_Log("Failed to load music: %s", Mix_GetError());
    }

    // Play music infinitely (-1), or specific times (0, 1, etc.)
    Mix_PlayMusic(m_music, -1);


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
	while(m_gameState != GameState::EXIT) {

		Timer::getInstance().start();

		switch(m_gameState) {

			case GameState::START:
			loopStart();
			break;

			case GameState::PLAY:
			handleEvent();
			update();
			render();
			break;

			case GameState::DEAD:
			loopGameOver();
			break;


			case GameState::CHOICE_CAPA:
			loopChoixCapacite();
			break;

			case GameState::CHOICE_SLOT:
			break;

			default:
			break;
		}
		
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
			case 'd':
				m_gameState = GameState::DEAD;
				break;
			case SDLK_RETURN: 
				loadGame("assets/maps/map.txt");
				break;

			case 'c':
				m_gameState = GameState::CHOICE_CAPA;
				break; 
                
			case SDLK_RIGHT:
				m_hero->setRightPressed(true);
				m_hero->setTexture(m_wizard_right);
				break;
			case SDLK_LEFT:
				m_hero->setLeftPressed(true);
				m_hero->setTexture(m_wizard_left);
				break;
			case SDLK_UP:
				m_hero->setUpPressed(true);
				m_hero->setTexture(m_wizard_top);
				break;
			case SDLK_DOWN:
				m_hero->setDownPressed(true);
				break;
			case 's' :
				loadGame("assets/maps/map2.txt");
				break;
			case SDLK_SPACE:
				std::cout << "space down" << ::std::endl;
				m_projectiles.push_back(std::make_shared<ProjectileRectiligne>(m_hero->getPosition()+50,Vector2<float>(10, 10), "assets/player/laser.png", "LaserHero", Entity::Camps::hero, 15));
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
	handleCollisions(*m_hero, m_enemies, m_projectiles);
	if (!m_hero->isAlive())  {
        m_gameState = GameState::DEAD;
    }

	m_projectiles.erase(std::remove_if(m_projectiles.begin(), m_projectiles.end(), [](const std::shared_ptr<Projectile>& p) { Vector2<float> pos = p->getPosition(); return (pos.getX() < 0 || pos.getX() > JeuESIR::screenWidth || pos.getY() < 0 || pos.getY() > JeuESIR::screenHeight);}),m_projectiles.end());

    if (m_hero->checkLevelUp() && m_gameState != GameState::DEAD) {
        m_gameState = GameState::CHOICE_CAPA;
    }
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
	Mix_FreeMusic(m_music);
    Mix_CloseAudio();
    Mix_Quit();
    SDL_Quit();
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

Competence * Game::handleEvent_capa(std::vector<Competence*>  competences) {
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
			case SDLK_KP_1 :
				std::cout << "Touche [1] : Choix nouvelle compétence 1" << std::endl;
				m_gameState = GameState::CHOICE_SLOT;
				return competences[0];
				break;
			case SDLK_KP_2 :
				std::cout << "Touche [2] : Choix nouvelle compétence 2" << std::endl;
				m_gameState = GameState::CHOICE_SLOT;
				return competences[1];
				break;
			case SDLK_KP_3 :
				std::cout << "Touche [3] : Choix nouvelle compétence 3" << std::endl;
				m_gameState = GameState::CHOICE_SLOT;
				return competences[2];
				break;

			case 'e':
				return nullptr;
				break;
			}
		}
	}
	return nullptr;
}
void Game::handleEvent_slot(Competence * competence) {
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
			case SDLK_KP_1 :
				std::cout << "Touche [1] : Choix nouvelle compétence 1" << std::endl;
				m_hero->setCompetence(0, competence);
				m_gameState = GameState::PLAY;
				break;
			case SDLK_KP_2 :
				std::cout << "Touche [2] : Choix nouvelle compétence 2" << std::endl;
				m_hero->setCompetence(1, competence);
				m_gameState = GameState::PLAY;
				break;
			case SDLK_KP_3 :
				std::cout << "Touche [3] : Choix nouvelle compétence 3" << std::endl;
				m_hero->setCompetence(2, competence);
				m_gameState = GameState::PLAY;
				break;
			case SDLK_KP_4 :
				std::cout << "Touche [4] : Choix nouvelle compétence 4" << std::endl;
				m_hero->setCompetence(3, competence);
				m_gameState = GameState::PLAY;
				break;
			case SDLK_KP_5 :
				std::cout << "Touche [5] : Choix nouvelle compétence 5" << std::endl;
				m_hero->setCompetence(4, competence);
				m_gameState = GameState::PLAY;
				break;
			case 'e':
				break;
			}
		}
	}
}


void Game::loopStart() {
	Renderer::getInstance()->drawTexture(m_start.get(), Vector2<float>(m_start->getWidth()/2, m_start->getHeight()/2), Vector2<float>(m_start->getWidth(), m_start->getHeight()), 0.f);
	handleEvent_start();
	Renderer::getInstance()->render();
}
void Game::handleEvent_start() {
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
			case 'p':
				m_gameState = GameState::PLAY;
				break;
			}
		}
	}
}


Competence * Game::loopChoixCapacite() {

	// Tirage des 3 compétences
	static std::vector<Competence*> m_competences;
	static bool tirer = true;
	if (tirer) {
		m_competences = Competence::generateRandomChoices(m_hero.get());
		tirer = false;
	}

	Renderer::getInstance()->drawTexture(m_choosecapa.get(), Vector2<float>(m_choosecapa->getWidth()/2, m_choosecapa->getHeight()/2), Vector2<float>(m_choosecapa->getWidth(), m_choosecapa->getHeight()), 0.f);
	for (int i = 0; i<3; i ++) {
		Renderer::getInstance()->drawTexture(m_card.get(), Vector2<float>(JeuESIR::screenWidth/4*(i+1), JeuESIR::screenHeight-m_card->getHeight()/2), Vector2<float>(m_card->getWidth(), m_card->getHeight()), 0.f);
		std::shared_ptr<Texture> texture = TextureManager::getInstance()->loadTexture(m_competences[i]->getFilename(), m_competences[i]->getNameEntity());
		Renderer::getInstance()->drawTexture(texture.get(), Vector2<float>(JeuESIR::screenWidth/4*(i+1)+7, JeuESIR::screenHeight-m_card->getHeight()/4*3+20), Vector2<float>(texture->getWidth(), texture->getHeight()), 0.f);
	}

	Renderer::getInstance()->render();

	Competence * competence = handleEvent_capa(m_competences);

	if (competence != nullptr) {
		tirer = true;
		m_competences.clear();

		bool boucle = true;
        for (int i = 0; i < 5; i++) {
            if (m_hero->getCompetence(i) == nullptr && boucle == true) {
                boucle = false;
                m_hero->setCompetence(i, competence);
                m_gameState = GameState::PLAY;
            }
        }
        if (boucle) {
            m_gameState = GameState::CHOICE_SLOT;
            loopChoixSlot(competence);
        }
		return competence;
	}
	return nullptr;	
}
void Game::loopChoixSlot(Competence * competence) {

	while (m_gameState == GameState::CHOICE_SLOT) {
		Renderer::getInstance()->drawTexture(m_choosecapa.get(), Vector2<float>(m_choosecapa->getWidth()/2, m_choosecapa->getHeight()/2), Vector2<float>(m_choosecapa->getWidth(), m_choosecapa->getHeight()), 0.f);
		for (int i = 0; i<5; i ++) {
			Renderer::getInstance()->drawTexture(m_card.get(), Vector2<float>(JeuESIR::screenWidth/6*(i+1), JeuESIR::screenHeight-m_card->getHeight()/2), Vector2<float>(m_card->getWidth(), m_card->getHeight()), 0.f);
			std::shared_ptr<Texture> texture = TextureManager::getInstance()->loadTexture(m_hero->getCompetence(i)->getFilename(), m_hero->getCompetence(i)->getNameEntity());
			Renderer::getInstance()->drawTexture(texture.get(), Vector2<float>(JeuESIR::screenWidth/6*(i+1)+7, JeuESIR::screenHeight-m_card->getHeight()/4*3+20), Vector2<float>(texture->getWidth(), texture->getHeight()), 0.f);
		}

		handleEvent_slot(competence);
		Renderer::getInstance()->render();
	}

}
void Game::handleEvent_GameOver() {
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
			case 'r':
				m_gameState = GameState::PLAY;
				break;
			}
		}
	}
}

void Game::loopGameOver() {

	Uint32 temps = SDL_GetTicks();

	if (temps % 800 < 400) {
		Renderer::getInstance()->drawTexture(m_gameover.get(), Vector2<float>(m_gameover->getWidth()/2, m_gameover->getHeight()/2), Vector2<float>(m_gameover->getWidth(), m_gameover->getHeight()), 0.f);
	} else {
		Renderer::getInstance()->drawTexture(m_gameover2.get(), Vector2<float>(m_gameover2->getWidth()/2, m_gameover2->getHeight()/2), Vector2<float>(m_gameover2->getWidth(), m_gameover2->getHeight()), 0.f);
	}
	m_i++;
	if (m_i >= TICKS_PER_FRAME*32) {
		m_i = 0;
	}

	handleEvent_GameOver();
	Renderer::getInstance()->render();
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

void Game::handleCollisions(Hero& hero, std::vector<std::shared_ptr<Enemy>>& enemies, std::vector<std::shared_ptr<Projectile>>& projectiles) {
    for (auto projIt = projectiles.begin(); projIt != projectiles.end(); ) {
        bool projectileConsumed = false;
        auto& proj = *projIt;

        if (proj->getCamp() == Entity::Camps::enemy) {
            if (checkCollision(proj->getBox(), hero.getBox())) {
                hero.takeDamage(proj->getDegats());
                projectileConsumed = true;
            }
        }

        if (!projectileConsumed && proj->getCamp() == Entity::Camps::hero) {
            for (auto enemyIt = enemies.begin(); enemyIt != enemies.end(); ) {
                if (checkCollision(proj->getBox(), (*enemyIt)->getBox())) {
                    (*enemyIt)->takeDamage(proj->getDegats());
                    projectileConsumed = true;

                    if (!(*enemyIt)->isAlive()) {
                        hero.addXp(50);
                        hero.addScore(100);
                        enemyIt = enemies.erase(enemyIt);
                    } else {
                        ++enemyIt;
                    }
                    break;
                } else {
                    ++enemyIt;
                }
            }
        }

        if (projectileConsumed) {
            projIt = projectiles.erase(projIt);
        } else {
            ++projIt;
        }
    }
}
