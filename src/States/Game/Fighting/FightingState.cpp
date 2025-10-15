#include "FightingState.h"
#include <iostream>

FightingState::FightingState(StateManager* manager, sf::Vector2f& windowSize, sf::RenderWindow& window)
    : stateManager(manager)
    , windowSize(windowSize)
    , currentTurnState(TurnState::PLAYER_TURN)
    , activeEntityId(INVALID_ENTITY)
    , selectedEntityId(INVALID_ENTITY)
    , isSpellSelectionMode(false)
    , selectedSpell(nullptr)
{
    // Load spells
    registry.loadFromFile("data/spells/frost_nova.json");
    
    // Initialize shapes for rendering
    float tileSize = std::min(windowSize.x, windowSize.y) / fight::Board::BOARD_SIZE;
    tileShape.setSize(sf::Vector2f(tileSize, tileSize));
    
    // Entity shape is a circle that fits within the tile
    entityShape.setRadius(tileSize * 0.4f);
    entityShape.setOrigin(entityShape.getRadius(), entityShape.getRadius());
    
    initializeBoard();
    spawnPlayer();
    spawnEnemies();
}

FightingState::~FightingState() {}

void FightingState::initializeBoard()
{
    // Add some variety to the board with different tile types
    board.setTileFlag(sf::Vector2u(2, 2), fight::TileFlags::TALL_GRASS);
    board.setTileFlag(sf::Vector2u(7, 7), fight::TileFlags::WATER);
}

void FightingState::spawnPlayer() {
    EntityID playerId = ecs.entityManager.newEntity();
    
    // Add components to player
    auto* health = ecs.entityManager.addComponent<fight::HealthComponent>(playerId);
    auto* mana = ecs.entityManager.addComponent<fight::ManaComponent>(playerId);
    auto* stats = ecs.entityManager.addComponent<fight::CombatStatsComponent>(playerId);
    auto* pos = ecs.entityManager.addComponent<fight::BoardPositionComponent>(playerId);
    
    // Set initial position
    pos->position = sf::Vector2u(1, 1);
    
    // Place player on board
    board.setEntityAtPosition(pos->position, playerId);
    
    // Add to turn order
    turnOrder.push(playerId);
    activeEntityId = playerId;
}

void FightingState::spawnEnemies()
{
    // Spawn two enemies for testing
    for (int i = 0; i < 2; ++i)
    {
        EntityID enemyId = ecs.entityManager.newEntity();
        
        // Add components
        auto* health = ecs.entityManager.addComponent<fight::HealthComponent>(enemyId);
        auto* mana = ecs.entityManager.addComponent<fight::ManaComponent>(enemyId);
        auto* stats = ecs.entityManager.addComponent<fight::CombatStatsComponent>(enemyId);
        auto* pos = ecs.entityManager.addComponent<fight::BoardPositionComponent>(enemyId);
        auto* ai = ecs.entityManager.addComponent<fight::AIControllerComponent>(enemyId);
        
        // Set position (simple placement for now)
        pos->position = sf::Vector2u(8 - i, 8 - i);
        
        // Place on board
        board.setEntityAtPosition(pos->position, enemyId);
        
        // Add to turn order
        turnOrder.push(enemyId);
    }
}

void FightingState::update(const float deltaTime) {
    switch (currentTurnState)
    {
        case TurnState::PLAYER_TURN:
            handlePlayerTurn();
            break;
        case TurnState::ENEMY_TURN:
            handleEnemyTurn();
            break;
        case TurnState::ANIMATION_PLAYING:
            // Handle any ongoing animations
            break;
    }
}

void FightingState::handlePlayerTurn() {
    // Player turn logic is primarily handled through event handling
}

void FightingState::handleEnemyTurn()
{
    auto* ai = ecs.entityManager.getComponentPtr<fight::AIControllerComponent>(activeEntityId);
    auto* pos = ecs.entityManager.getComponentPtr<fight::BoardPositionComponent>(activeEntityId);
    auto* stats = ecs.entityManager.getComponentPtr<fight::CombatStatsComponent>(activeEntityId);
    auto* mana = ecs.entityManager.getComponentPtr<fight::ManaComponent>(activeEntityId);
    
    if (!ai || !pos || !stats || !mana)
    {
        advanceTurn();
        return;
    }
    
    // Find nearest player-controlled entity
    EntityID targetId = INVALID_ENTITY;
    float shortestDistance = std::numeric_limits<float>::max();
    sf::Vector2u targetPos;
    
    for (unsigned int y = 0; y < fight::Board::BOARD_SIZE; ++y)
    {
        for (unsigned int x = 0; x < fight::Board::BOARD_SIZE; ++x)
        {
            sf::Vector2u checkPos(x, y);
            if (auto entityId = board.getEntityAtPosition(checkPos))
            {
                if (isPlayerControlled(entityId))
                {
                    int dx = abs(static_cast<int>(x) - static_cast<int>(pos->position.x));
                    int dy = abs(static_cast<int>(y) - static_cast<int>(pos->position.y));
                    float distance = dx + dy; // Manhattan distance
                    
                    if (distance < shortestDistance)
                    {
                        shortestDistance = distance;
                        targetId = entityId;
                        targetPos = checkPos;
                    }
                }
            }
        }
    }
    
    if (targetId != INVALID_ENTITY)
    {
        // If in spell range and have enough mana, try to cast spell
        const elysian::Spell* enemySpell = registry.getSpell("Frost_Nova");
        
        if (enemySpell && shortestDistance <= enemySpell->getRangeInTiles() &&
            mana->currentMana >= enemySpell->getManaCost())
        {
            if (tryCastSpell(activeEntityId, enemySpell, targetPos))
            {
                advanceTurn();
                return;
            }
        }
        
        // If not in range or couldn't cast spell, try to move closer
        std::vector<sf::Vector2u> validMoves = board.getValidMovePositions(
            pos->position,
            static_cast<uint32_t>(stats->moveRange)
        );
        
        if (!validMoves.empty())
        {
            // Find move that gets us closest to target
            sf::Vector2u bestMove = validMoves[0];
            float bestDistance = std::numeric_limits<float>::max();
            
            for (const auto& move : validMoves)
            {
                int dx = abs(static_cast<int>(move.x) - static_cast<int>(targetPos.x));
                int dy = abs(static_cast<int>(move.y) - static_cast<int>(targetPos.y));
                float distance = dx + dy;
                
                if (distance < bestDistance)
                {
                    bestDistance = distance;
                    bestMove = move;
                }
            }
            
            tryMoveEntity(activeEntityId, bestMove);
        }
    }
    
    advanceTurn();
}

void FightingState::advanceTurn()
{
    if (turnOrder.empty()) return;
    
    // Move current entity to back of queue
    turnOrder.push(turnOrder.front());
    turnOrder.pop();
    
    // Update active entity
    activeEntityId = turnOrder.front();
    
    // Determine turn state based on whether active entity is player or enemy
    if (ecs.entityManager.getComponentPtr<fight::AIControllerComponent>(activeEntityId))
    {
        currentTurnState = TurnState::ENEMY_TURN;
    }
    else
    {
        currentTurnState = TurnState::PLAYER_TURN;
    }
}

void FightingState::render(sf::RenderTarget& window)
{
    renderBoard(window);
    
    // Render all entities
    for (unsigned int y = 0; y < fight::Board::BOARD_SIZE; ++y)
    {
        for (unsigned int x = 0; x < fight::Board::BOARD_SIZE; ++x)
        {
            sf::Vector2u pos(x, y);
            if (auto entityId = board.getEntityAtPosition(pos))
            {
                renderEntity(window, entityId);
            }
        }
    }
}

void FightingState::renderEntity(sf::RenderTarget& window, EntityID entityId)
{
    auto* pos = ecs.entityManager.getComponentPtr<fight::BoardPositionComponent>(entityId);
    if (!pos)
    {
        return;
    }

    float tileSize = tileShape.getSize().x;
    float boardOffsetX = (windowSize.x - (fight::Board::BOARD_SIZE * tileSize)) / 2;
    float boardOffsetY = (windowSize.y - (fight::Board::BOARD_SIZE * tileSize)) / 2;
    
    // Position for entity circle
    float entityX = boardOffsetX + (pos->position.x + 0.5f) * tileSize;
    float entityY = boardOffsetY + (pos->position.y + 0.5f) * tileSize;
    
    entityShape.setPosition(entityX, entityY);

    // Color based on entity type and state
    if (entityId == activeEntityId)
    {
        entityShape.setFillColor(sf::Color::Yellow);
    }
    else if (entityId == selectedEntityId)
    {
        entityShape.setFillColor(sf::Color::Green);
    }
    else if (ecs.entityManager.getComponentPtr<fight::AIControllerComponent>(entityId))
    {
        entityShape.setFillColor(sf::Color::Red);
    }
    else
    {
        entityShape.setFillColor(sf::Color::Blue);
    }
    
    window.draw(entityShape);
    
    // Draw health and mana bars
    auto* health = ecs.entityManager.getComponentPtr<fight::HealthComponent>(entityId);
    auto* mana = ecs.entityManager.getComponentPtr<fight::ManaComponent>(entityId);
    
    if (health)
    {
        // Health bar background
        sf::RectangleShape healthBarBg;
        healthBarBg.setSize(sf::Vector2f(tileSize * 0.8f, tileSize * 0.1f));
        healthBarBg.setOrigin(healthBarBg.getSize().x / 2, 0);
        healthBarBg.setPosition(entityX, entityY - tileSize * 0.3f);
        healthBarBg.setFillColor(sf::Color(50, 50, 50));
        window.draw(healthBarBg);
        
        // Health bar fill
        sf::RectangleShape healthBar;
        float healthPercent = health->currentHealth / health->maxHealth;
        healthBar.setSize(sf::Vector2f(tileSize * 0.8f * healthPercent, tileSize * 0.1f));
        healthBar.setOrigin(healthBarBg.getSize().x / 2, 0);
        healthBar.setPosition(entityX, entityY - tileSize * 0.3f);
        healthBar.setFillColor(sf::Color::Green);
        window.draw(healthBar);
    }
    
    if (mana)
    {
        // Mana bar background
        sf::RectangleShape manaBarBg;
        manaBarBg.setSize(sf::Vector2f(tileSize * 0.8f, tileSize * 0.1f));
        manaBarBg.setOrigin(manaBarBg.getSize().x / 2, 0);
        manaBarBg.setPosition(entityX, entityY - tileSize * 0.15f);
        manaBarBg.setFillColor(sf::Color(50, 50, 50));
        window.draw(manaBarBg);
        
        // Mana bar fill
        sf::RectangleShape manaBar;
        float manaPercent = mana->currentMana / mana->maxMana;
        manaBar.setSize(sf::Vector2f(tileSize * 0.8f * manaPercent, tileSize * 0.1f));
        manaBar.setOrigin(manaBarBg.getSize().x / 2, 0);
        manaBar.setPosition(entityX, entityY - tileSize * 0.15f);
        manaBar.setFillColor(sf::Color::Blue);
        window.draw(manaBar);
    }
}

void FightingState::renderBoard(sf::RenderTarget& window)
{
    float tileSize = tileShape.getSize().x;
    float boardOffsetX = (windowSize.x - (fight::Board::BOARD_SIZE * tileSize)) / 2;
    float boardOffsetY = (windowSize.y - (fight::Board::BOARD_SIZE * tileSize)) / 2;
    
    for (unsigned int y = 0; y < fight::Board::BOARD_SIZE; ++y)
    {
        for (unsigned int x = 0; x < fight::Board::BOARD_SIZE; ++x)
        {
            sf::Vector2u pos(x, y);
            const fight::Tile& tile = board.getTile(pos);
            
            tileShape.setPosition(boardOffsetX + x * tileSize, boardOffsetY + y * tileSize);
            
            // Set tile color based on type and state
            sf::Color tileColor = sf::Color::White;
            if (!tile.hasFlag(fight::TileFlags::WALKABLE))
            {
                tileColor = sf::Color(100, 100, 100);
            }
            if (tile.hasFlag(fight::TileFlags::WATER))
            {
                tileColor = sf::Color(100, 100, 255);
            }
            if (tile.hasFlag(fight::TileFlags::TALL_GRASS))
            {
                tileColor = sf::Color(100, 255, 100);
            }
            
            // Highlight selected tiles
            for (const auto& highlightPos : highlightedTiles)
            {
                if (highlightPos == pos) {
                    tileColor = sf::Color(255, 255, 0, 128);
                    break;
                }
            }
            
            tileShape.setFillColor(tileColor);
            window.draw(tileShape);
        }
    }
}

void FightingState::handleEvent(sf::Event& event)
{
    if (currentTurnState != TurnState::PLAYER_TURN)
    {
        return;
    }
    
    if (event.type == sf::Event::MouseButtonPressed)
    {
        float tileSize = tileShape.getSize().x;
        float boardOffsetX = (windowSize.x - (fight::Board::BOARD_SIZE * tileSize)) / 2;
        float boardOffsetY = (windowSize.y - (fight::Board::BOARD_SIZE * tileSize)) / 2;
        
        sf::Vector2u boardPos(
            static_cast<unsigned int>((event.mouseButton.x - boardOffsetX) / tileSize),
            static_cast<unsigned int>((event.mouseButton.y - boardOffsetY) / tileSize)
        );
        
        if (!board.isValidPosition(boardPos))
        {
            return;
        }

        // Right click for spell casting
        if (event.mouseButton.button == sf::Mouse::Right)
        {
            if (selectedEntityId != INVALID_ENTITY)
            {
                if (!isSpellSelectionMode)
                {
                    // Start spell selection
                    selectedSpell = registry.getSpell("Frost_Nova"); // For now, just use Frost Nova
                    isSpellSelectionMode = true;
                    
                    auto* pos = ecs.entityManager.getComponentPtr<fight::BoardPositionComponent>(selectedEntityId);
                    if (pos)
                    {
                        highlightSpellRange(selectedSpell, pos->position);
                    }
                }
                else
                {
                    // Try to cast the selected spell
                    if (tryCastSpell(selectedEntityId, selectedSpell, boardPos))
                    {
                        advanceTurn();
                    }
                    isSpellSelectionMode = false;
                    selectedSpell = nullptr;
                    highlightedTiles.clear();
                }
            }
        }
        // Left click for movement and selection
        else if (event.mouseButton.button == sf::Mouse::Left)
        {
            if (isSpellSelectionMode)
            {
                isSpellSelectionMode = false;
                selectedSpell = nullptr;
                highlightedTiles.clear();
            }
            else
            {
                if (auto entityId = board.getEntityAtPosition(boardPos))
                {
                    if (isPlayerControlled(entityId))
                    {
                        selectedEntityId = entityId;
                        highlightValidMoves(selectedEntityId);
                    }
                }
                else if (selectedEntityId != INVALID_ENTITY)
                {
                    if (tryMoveEntity(selectedEntityId, boardPos))
                    {
                        advanceTurn();
                    }
                }
            }
        }
    }
}

void FightingState::highlightValidMoves(EntityID entityId)
{
    highlightedTiles.clear();
    
    auto* pos = ecs.entityManager.getComponentPtr<fight::BoardPositionComponent>(entityId);
    auto* stats = ecs.entityManager.getComponentPtr<fight::CombatStatsComponent>(entityId);
    
    if (pos && stats)
    {
        highlightedTiles = board.getValidMovePositions(
            pos->position,
            static_cast<uint32_t>(stats->moveRange)
        );
    }
}

bool FightingState::tryMoveEntity(EntityID entityId, const sf::Vector2u& targetPos)
{
    auto* pos = ecs.entityManager.getComponentPtr<fight::BoardPositionComponent>(entityId);
    if (!pos)
    {
        return false;
    }
    
    if (board.moveEntity(pos->position, targetPos))
    {
        pos->position = targetPos;
        return true;
    }
    
    return false;
}

bool FightingState::isPlayerControlled(EntityID entityId)
{
    return !ecs.entityManager.getComponentPtr<fight::AIControllerComponent>(entityId);
}

void FightingState::wake()
{
}

bool FightingState::tryCastSpell(EntityID entityId, const elysian::Spell* spell, const sf::Vector2u& targetPos)
{
    if (!spell) 
    { 
        return false;
    }
    
    auto* caster = ecs.entityManager.getComponentPtr<fight::BoardPositionComponent>(entityId);
    auto* mana = ecs.entityManager.getComponentPtr<fight::ManaComponent>(entityId);
    
    if (!caster || !mana)
    {
        return false; 
    }
    
    // Check mana cost
    if (mana->currentMana < spell->getManaCost())
    {
        return false;
    }
    // Check if target is in range
    // For now, using simple Manhattan distance
    int dx = abs(static_cast<int>(targetPos.x) - static_cast<int>(caster->position.x));
    int dy = abs(static_cast<int>(targetPos.y) - static_cast<int>(caster->position.y));
    if (dx + dy > spell->getRangeInTiles())
    {
        return false;
    }
    
    // Apply spell effects
    if (auto targetEntity = board.getEntityAtPosition(targetPos))
    {
        // Direct damage to entity
        if (auto* health = ecs.entityManager.getComponentPtr<fight::HealthComponent>(targetEntity))
        {
            health->currentHealth -= spell->getValue();
            
            // Check for entity death
            if (health->currentHealth <= 0)
            {
                board.removeEntityFromPosition(targetPos);
                ecs.entityManager.removeEntity(targetEntity);
            }
        }
    }
    
    // Apply tile effects based on spell type
    board.setTileFlag(targetPos, fight::TileFlags::FIRE); // Example effect
    
    // Consume mana
    mana->currentMana -= spell->getManaCost();
    
    return true;
}

void FightingState::highlightSpellRange(const elysian::Spell* spell, const sf::Vector2u& sourcePos)
{
    if (!spell)
    {
        return;
    }

    highlightedTiles.clear();
    
    // For now, highlight all tiles within spell range using Manhattan distance
    int range = spell->getRangeInTiles();
    
    for (unsigned int y = 0; y < fight::Board::BOARD_SIZE; ++y)
    {
        for (unsigned int x = 0; x < fight::Board::BOARD_SIZE; ++x)
        {
            sf::Vector2u pos(x, y);
            int dx = abs(static_cast<int>(x) - static_cast<int>(sourcePos.x));
            int dy = abs(static_cast<int>(y) - static_cast<int>(sourcePos.y));
            
            if (dx + dy <= range)
            {
                highlightedTiles.push_back(pos);
            }
        }
    }
}
