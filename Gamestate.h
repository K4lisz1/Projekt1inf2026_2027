#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <fstream>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    GameState() = default;

    GameState(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
        capture(paletka, pilka, bloki);
    }

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki) {
        paddlePosition = { paletka.getX(), paletka.getY() };
        ballPosition   = { pilka.getX(), pilka.getY() };
        ballVelocity   = { pilka.getVx(), pilka.getVy() };

        blocks.clear();
        for (const auto& blk : bloki) {
            if (blk.getHP() > 0) {
                sf::Vector2f pos = blk.getPosition();
                blocks.push_back({ pos.x, pos.y, blk.getHP() });
            }
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string label;

        if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE") {
            return false;
        }

        if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL") {
            return false;
        }

        size_t blocksCount = 0;
        if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT") {
            return false;
        }

        blocks.clear();
        blocks.reserve(blocksCount);
        for (size_t i = 0; i < blocksCount; ++i) {
            BlockData bd;
            if (!(file >> bd.x >> bd.y >> bd.hp)) {
                return false;
            }
            blocks.push_back(bd);
        }

        file.close();
        return true;
    }

    void apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki, sf::Vector2f blockSize) const {
        paletka.setPosition(paddlePosition);
        pilka.reset(ballPosition, ballVelocity);

        bloki.clear();
        bloki.reserve(blocks.size());
        for (const auto& bd : blocks) {
            if (bd.hp > 0) {
                bloki.emplace_back(sf::Vector2f(bd.x, bd.y), blockSize, bd.hp);
            }
        }
    }

    const sf::Vector2f& getPaddlePosition() const { return paddlePosition; }
    const sf::Vector2f& getBallPosition()   const { return ballPosition; }
    const sf::Vector2f& getBallVelocity()   const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
};