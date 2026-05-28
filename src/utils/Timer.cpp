#include "Timer.h"

std::unique_ptr<Timer> Timer::m_singleton = nullptr;

Timer &Timer::getInstance()
{
    if (m_singleton == nullptr)
        m_singleton = std::unique_ptr<Timer>(new Timer());

    return *m_singleton;
}

Timer::Timer() : m_startTicks(0), m_count(0), m_lastTicks(0), m_deltaTime(0.0f)
{
    m_lastTicks = SDL_GetTicks64();
}

Timer::~Timer(){
}

Uint64 Timer::getTicks() const {
    if(m_startTicks>0){
        return SDL_GetTicks64() - m_startTicks;
    }
    return 0;
}

double Timer::getSeconds() const {
    return (double)SDL_GetTicks64() / 1000;
}

void Timer::start() {
    m_startTicks = SDL_GetTicks64();
    m_lastTicks = SDL_GetTicks64();
}

void Timer::stop() {
    m_startTicks = 0;
}

void Timer::update() {
    Uint64 currentTicks = SDL_GetTicks64();
    Uint64 elapsedTicks = currentTicks - m_lastTicks; 
    m_deltaTime = elapsedTicks / 1000.0f; 
    if (m_deltaTime > 0.1f) {
        m_deltaTime = 0.1f;
    }
    m_lastTicks = currentTicks;
}
