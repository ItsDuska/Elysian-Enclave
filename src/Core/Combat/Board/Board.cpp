#include "Board.h"

fight::Board::Board()
	:tiles(100,WALKABLE)
{
}

bool fight::Board::isValidPosition(const sf::Vector2u& pos) const
{
	// TODO: T‰‰ oikeasti katsoo onko se esim sein‰ tai joku muu jonka p‰‰lle ei voi menn‰.
	return !tiles[posToIndex(pos)].hasFlag(TileFlags::NONE);
}

fight::Tile& fight::Board::getTile(const sf::Vector2u& pos)
{
	return tiles[posToIndex(pos)];
}

const fight::Tile& fight::Board::getTile(const sf::Vector2u& pos) const
{
	return tiles[posToIndex(pos)];
}

void fight::Board::setTileFlag(const sf::Vector2u& pos, TileFlags flag)
{
	tiles[posToIndex(pos)].setFlag(flag);
}

void fight::Board::removeTileFlag(const sf::Vector2u& pos, TileFlags flag)
{
	tiles[posToIndex(pos)].removeFlag(flag);
}

bool fight::Board::setEntityAtPosition(const sf::Vector2u& pos, uint64_t entityId)
{
	return false;
}

bool fight::Board::removeEntityFromPosition(const sf::Vector2u& pos)
{
	return false;
}

uint64_t fight::Board::getEntityAtPosition(const sf::Vector2u& pos) const
{
	return 0;
}

bool fight::Board::moveEntity(const sf::Vector2u& from, const sf::Vector2u& to)
{
	return false;
}

std::vector<sf::Vector2u> fight::Board::getValidMovePositions(const sf::Vector2u& currentPos, uint32_t moveRange) const
{
	return std::vector<sf::Vector2u>();
}
