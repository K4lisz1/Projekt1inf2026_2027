#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

class Menu {
private:
    sf::Font m_font;
    std::vector<sf::Text> m_items;
    int m_selectedItem = 0;

public:
    Menu(float width, float height) {
        if (!m_font.openFromFile("arial.ttf")) {
            if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
                std::cout << "Blad: nie udalo sie zaladowac czcionki!\n";
            }
        }

        std::vector<std::string> opcje = { "Nowa gra", "Wczytaj gre", "Wyjscie" };

        for (size_t i = 0; i < opcje.size(); i++) {
            sf::Text text(m_font, opcje[i], 36);
            text.setFillColor(i == 0 ? sf::Color::Cyan : sf::Color::White);
            text.setPosition({ width / 2.f - 90.f, height / 4.f + i * 80.f });
            m_items.push_back(text);
        }
    }

    void draw(sf::RenderTarget& target) const {
        for (const auto& item : m_items) {
            target.draw(item);
        }
    }

    void moveUp() {
        if (m_selectedItem > 0) {
            m_items[m_selectedItem].setFillColor(sf::Color::White);
            m_selectedItem--;
            m_items[m_selectedItem].setFillColor(sf::Color::Cyan);
        }
    }

    void moveDown() {
        if (m_selectedItem < static_cast<int>(m_items.size()) - 1) {
            m_items[m_selectedItem].setFillColor(sf::Color::White);
            m_selectedItem++;
            m_items[m_selectedItem].setFillColor(sf::Color::Cyan);
        }
    }

    int getSelectedItem() const {
        return m_selectedItem;
    }
};