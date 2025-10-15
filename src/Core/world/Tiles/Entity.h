#pragma once
#include "BaseAnimationHandler.h"

class EntityHandler : public BaseAnimationHandler
{
public:
	EntityHandler(std::string& filepath, sf::Vector2f& spritePixelSize);

	void constructTileBuffer(chunk::ChunkHandler& handler) override;
	void UpdateVATexCoords(chunk::ChunkHandler& handler) override;

	// wah
private:

	// Guh
};

