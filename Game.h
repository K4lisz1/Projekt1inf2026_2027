#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_odbicia = 0;
    bool m_gameOver = false;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_gameOver; }

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }
    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);
};