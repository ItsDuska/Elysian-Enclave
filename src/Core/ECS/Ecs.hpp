#pragma once
#include "Core/ECS/ECData/View.hpp"
#include "Core/ECS/Event.hpp"
#include "Core/ECS/System.hpp"


// guh... do something better for this maybe?
struct Ecs
{
	EntityManager entityManager;
	EventManager eventManager;
	SystemManager systems;

	Ecs() : systems(entityManager, eventManager) {}
};