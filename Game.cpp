#include "Game.h"
#include "Gamestate.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 350.f, 4.f, -3.f, 8.f) {

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt) {

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        m_odbicia++;
    }

    sf::FloatRect pilkaBounds = m_pilka.getGlobalBounds();
    for (auto& blk : m_bloki) {
        if (blk.isDestroyed()) continue;

        if (const auto overlap = pilkaBounds.findIntersection(blk.getGlobalBounds())) {
            if (overlap->size.x < overlap->size.y) {
                m_pilka.bounceX();
            } else {
                m_pilka.bounceY();
            }

            blk.trafienie();
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& blk) {
            return blk.isDestroyed();
        }),
        m_bloki.end()
    );

    if (m_bloki.empty()) {
        std::cout << "WYGRANA! Zniszczono wszystkie bloki - Odbicia: " << m_odbicia << "\n";
        m_gameOver = true;
    }
    else if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "PRZEGRANA! Odbicia: " << m_odbicia << "\n";
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (auto& blk : m_bloki) {
        blk.draw(target);
    }
}
bool Game::saveGame(const std::string& filename) const {
    GameState snapshot;
    snapshot.capture(m_paletka, m_pilka, m_bloki);
    return snapshot.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
    GameState snapshot;
    if (!snapshot.loadFromFile(filename)) {
        return false;
    }

    const int ILOSC_KOLUMN = 6;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    snapshot.apply(m_paletka, m_pilka, m_bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y});
    m_gameOver = false;
    return true;
}