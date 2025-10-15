#pragma once
#include "Core/ECS/Ecs.hpp"

namespace global
{
	class SpellContainer
	{
	public:
		SpellContainer(const SpellContainer&) = delete;
		SpellContainer& operator=(const SpellContainer&) = delete;
	
		static void load();
		static void shutDown();


	
	private:
		SpellContainer();
		~SpellContainer();

	private:
		Ecs system;
	};
}