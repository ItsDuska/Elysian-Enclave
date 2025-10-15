#pragma once
#include "Tiles.h"
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <unordered_map>

namespace fight {

class Board {
public:
    static constexpr uint32_t BOARD_SIZE = 10;
    
    Board();
    
    // Tile operations
    bool isValidPosition(const sf::Vector2u& pos) const;
    Tile& getTile(const sf::Vector2u& pos);
    const Tile& getTile(const sf::Vector2u& pos) const;
    void setTileFlag(const sf::Vector2u& pos, TileFlags flag);
    void removeTileFlag(const sf::Vector2u& pos, TileFlags flag);
    
    // Entity operations
    bool setEntityAtPosition(const sf::Vector2u& pos, uint64_t entityId);
    bool removeEntityFromPosition(const sf::Vector2u& pos);
    uint64_t getEntityAtPosition(const sf::Vector2u& pos) const;
    bool moveEntity(const sf::Vector2u& from, const sf::Vector2u& to);
    
    // Movement validation
    std::vector<sf::Vector2u> getValidMovePositions(const sf::Vector2u& currentPos, uint32_t moveRange) const;
    
    // Board size access
    sf::Vector2u getSize() const { return sf::Vector2u(BOARD_SIZE, BOARD_SIZE); }

private:
    std::vector<Tile> tiles;
    //std::unordered_map<sf::Vector2u, uint64_t> entityTable;
    
    size_t posToIndex(const sf::Vector2u& pos) const {
        return pos.y * BOARD_SIZE + pos.x;
    }
};

} // namespace fight
