#include <iostream>
#include <cmath>
#include <cstdio>
#include <vector>
#include <string>
#include "Stone.h"
#include "paletka.h"
#include "pilka.h"
#include "Gamestate.h"

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << "\n";
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << "\n";
        failed++;
    }
}

bool approx(float a, float b, float eps = 0.01f) {
    return std::fabs(a - b) < eps;
}

void testStone() {
    Stone blok({100.f, 50.f}, {80.f, 25.f}, 3);
    check(blok.getHP() == 3 && !blok.isDestroyed(), "Stone: stan poczatkowy (HP=3)");
    check(blok.getFillColor() == sf::Color::Blue, "Stone: kolor poczatkowy Blue (HP=3)");

    blok.trafienie();
    check(blok.getHP() == 2 && blok.getFillColor() == sf::Color::Yellow, "Stone: po 1. trafieniu HP=2, kolor Yellow");

    blok.trafienie();
    check(blok.getHP() == 1 && blok.getFillColor() == sf::Color::Red, "Stone: po 2. trafieniu HP=1, kolor Red");

    blok.trafienie();
    check(blok.getHP() == 0 && blok.isDestroyed(), "Stone: po 3. trafieniu zniszczony (HP=0)");

    blok.trafienie();
    check(blok.getHP() == 0, "Stone: kolejne trafienie nie schodzi ponizej 0 HP");
}

void testPaletka() {
    Paletka p(400.f, 550.f, 100.f, 20.f, 8.f);

    p.moveLeft();
    check(approx(p.getX(), 392.f), "Paletka: ruch w lewo");

    p.moveRight();
    check(approx(p.getX(), 400.f), "Paletka: ruch w prawo");

    p.setPosition({-50.f, 550.f});
    p.clampToBounds(800.f);
    check(approx(p.getX(), 50.f), "Paletka: blokada przy lewej krawedzi");

    p.setPosition({900.f, 550.f});
    p.clampToBounds(800.f);
    check(approx(p.getX(), 750.f), "Paletka: blokada przy prawej krawedzi");
}

void testPilka() {
    Pilka b(100.f, 100.f, 4.f, -3.f, 8.f);
    b.move();
    check(approx(b.getX(), 104.f) && approx(b.getY(), 97.f), "Pilka: ruch zgodny z wektorem predkosci");

    Pilka bLeft(5.f, 100.f, -4.f, 3.f, 8.f);
    bLeft.collideWalls(800.f, 600.f);
    check(approx(bLeft.getX(), 8.f) && approx(bLeft.getVx(), 4.f), "Pilka: odbicie od lewej sciany");

    Pilka bTop(100.f, 5.f, 4.f, -3.f, 8.f);
    bTop.collideWalls(800.f, 600.f);
    check(approx(bTop.getY(), 8.f) && approx(bTop.getVy(), 3.f), "Pilka: odbicie od gornej sciany");

    Paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    Pilka bHit(400.f, 535.f, 3.f, 4.f, 8.f);
    check(bHit.collidePaddle(p) && approx(bHit.getVy(), -4.f), "Pilka: wykrycie kolizji i odbicie od paletki");

    Pilka bMiss(100.f, 200.f, 3.f, 4.f, 8.f);
    check(!bMiss.collidePaddle(p), "Pilka: brak falszywej kolizji z dala od paletki");
}

void testGameState() {
    const std::string testFile = "test_zapis_tmp.txt";

    Paletka p1(320.f, 550.f, 100.f, 20.f, 8.f);
    Pilka b1(250.f, 300.f, -4.f, 3.f, 8.f);
    std::vector<Stone> bloki1;
    bloki1.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(80.f, 25.f), 3);
    bloki1.emplace_back(sf::Vector2f(100.f, 50.f), sf::Vector2f(80.f, 25.f), 1);
    bloki1[1].trafienie();

    GameState saved;
    saved.capture(p1, b1, bloki1);
    check(saved.saveToFile(testFile), "GameState: zapis do pliku");

    GameState loaded;
    check(loaded.loadFromFile(testFile), "GameState: odczyt z pliku");

    Paletka p2(400.f, 550.f, 100.f, 20.f, 8.f);
    Pilka b2(400.f, 350.f, 4.f, -3.f, 8.f);
    std::vector<Stone> bloki2;
    loaded.apply(p2, b2, bloki2, {80.f, 25.f});

    check(approx(p2.getX(), 320.f) && approx(p2.getY(), 550.f), "GameState: odtworzenie pozycji paletki");
    check(approx(b2.getX(), 250.f) && approx(b2.getY(), 300.f) &&
          approx(b2.getVx(), -4.f) && approx(b2.getVy(), 3.f), "GameState: odtworzenie pilki");
    check(bloki2.size() == 1 && bloki2[0].getHP() == 3, "GameState: pominiecie zniszczonych i odtworzenie zywych blokow");

    std::remove(testFile.c_str());
}

int main() {
    std::cout << "=== TESTY JEDNOSTKOWE ARKANOID ===\n";
    testStone();
    testPaletka();
    testPilka();
    testGameState();
    std::cout << "==================================\n";
    std::cout << "Wynik: " << passed << " PASS, " << failed << " FAIL\n";
    return failed == 0 ? 0 : 1;
}