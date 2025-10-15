#pragma once
#include "States/State/State.h"
#include "States/State/StateManager.h"
#include "SFML/Graphics.hpp"
#include "Resources/Data/Spells/SpellParser.h"
#include "Core/ECS/Ecs.hpp"
#include "Core/ECS/ECData/Defines.hpp"  // For EntityID
#include "Core/Combat/Board/Board.h"
#include "Core/Combat/Components/CombatComponents.h"
#include <queue>

class FightingState : public State {
public:
    FightingState(StateManager* manager, sf::Vector2f& windowSize, sf::RenderWindow& window);
    ~FightingState();

    void update(const float deltaTime) override;
    void render(sf::RenderTarget& window) override;
    void wake() override;
    void handleEvent(sf::Event& event) override;

private:
    enum class TurnState {
        PLAYER_TURN,
        ENEMY_TURN,
        ANIMATION_PLAYING
    };

    void initializeBoard();
    void spawnPlayer();
    void spawnEnemies();
    void advanceTurn();
    void handlePlayerTurn();
    void handleEnemyTurn();
    void renderBoard(sf::RenderTarget& window);
    void highlightValidMoves(EntityID entityId);
    bool tryMoveEntity(EntityID entityId, const sf::Vector2u& targetPos);
    bool tryCastSpell(EntityID entityId, const elysian::Spell* spell, const sf::Vector2u& targetPos);
    
    // Helper methods for entity management
    void renderEntity(sf::RenderTarget& window, EntityID entityId);
    bool isPlayerControlled(EntityID entityId);
    void highlightSpellRange(const elysian::Spell* spell, const sf::Vector2u& sourcePos);

    sf::Vector2f windowSize;
    StateManager* stateManager;
    elysian::SpellRegistry registry;
    
    Ecs ecs;  // ECS instance
    fight::Board board;
    TurnState currentTurnState;
    std::queue<EntityID> turnOrder;
    EntityID activeEntityId;
    
    // Selection state
    EntityID selectedEntityId;
    bool isSpellSelectionMode;
    const elysian::Spell* selectedSpell;
    
    // Rendering
    sf::RectangleShape tileShape;
    sf::CircleShape entityShape;  // Simple circle shape for entities
    std::vector<sf::Vector2u> highlightedTiles;
};
