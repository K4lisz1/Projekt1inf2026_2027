#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <memory>
#include "Menu.h"
#include "Game.h"

enum class Appstate {
    Menu,
    Playing,
    Scores,
    Exiting
};

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    std::unique_ptr<Game> game;

    Appstate currentState = Appstate::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == Appstate::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.moveUp();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.moveDown();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        if (menu.getSelectedItem() == 0) {
                            game = std::make_unique<Game>();
                            currentState = Appstate::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) {
                            auto loadedGame = std::make_unique<Game>();
                            if (loadedGame->loadGame("zapis.txt")) {
                                game = std::move(loadedGame);
                                currentState = Appstate::Playing;
                                std::cout << "Gra wczytana!\n";
                            } else {
                                std::cout << "Brak pliku zapisu lub blad odczytu!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) {
                            currentState = Appstate::Exiting;
                        }
                    }
                }
                else if (currentState == Appstate::Playing) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        currentState = Appstate::Menu;
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::F5 ||
                             keyPressed->code == sf::Keyboard::Key::S) {
                        if (game && game->saveGame("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        } else {
                            std::cout << "Blad zapisu gry!\n";
                        }
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::F9 ||
                             keyPressed->code == sf::Keyboard::Key::L) {
                        if (game && game->loadGame("zapis.txt")) {
                            std::cout << "Gra wczytana!\n";
                        } else {
                            std::cout << "Blad wczytywania gry!\n";
                        }
                    }
                }
            }
        }

        if (currentState == Appstate::Playing && game) {
            game->update(dt);
            if (game->isGameOver()) {
                currentState = Appstate::Menu;
            }
        }
        else if (currentState == Appstate::Exiting) {
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == Appstate::Menu) {
            menu.draw(window);
        }
        else if (currentState == Appstate::Playing && game) {
            game->render(window);
        }

        window.display();
    }

    return 0;
}