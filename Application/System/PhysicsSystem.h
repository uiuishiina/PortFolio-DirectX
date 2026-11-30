#pragma once
#include"System.h"
#include"DebugSystem.h"
#include"ClockSystem.h"
#include"RendererSystem.h"
#include"../Component/ComponentManager.h"
#include"../Component/PhysicsComponent.h"

namespace App
{
	class PhysicsSystem final : public ISystem
	{
	public:

		explicit PhysicsSystem()
		{
			name_ = "PhysicsSystem";
		}

		bool init_system(SystemManager& manager) override
		{
			auto* entity = manager.get_system<EntityManager>();
			auto* debug = manager.get_system<DebugSystem>();
			auto* clock = manager.get_system<ClockSystem>();
			auto* renderer = manager.get_system<RendererSystem>();

			if (!entity ||!debug || !clock || !renderer)
			{
				return false;
			}
			
			entity_ = entity;
			debug_ = debug;
			clock_ = clock;
			renderer_ = renderer;

			is_init = true;
			return true;
		}

		void update_system() override
		{
			auto components = physics_components.get_components();
			if (!components.empty())
			{
				auto delta_time = clock_->get_delta_time();
				for (auto& component : components)
				{
					component->update(delta_time);
				}
			}
		}

		void shutdown_system() override
		{

			if (entity_ && is_init)
			{
				if (entity_->has_entitys())
				{
					entity_->remove_component_to_all<PhysicsComponent>();
				}
			}
			is_init = false;
		}

		template<typename Component>
		std::unique_ptr<Component> create_component(
			Entity* entity
		)
		{
			if constexpr (std::is_same_v<Component, PhysicsComponent>)
			{
				auto* transform = entity->get_component<TransformComponent>();
				if (!transform)
				{
					return nullptr;
				}
				return physics_components.create_component(transform);
			}
			else
			{
				return nullptr;
			}
		}

		void unlink_component(ComponentUniqueID id)
		{
			physics_components.unlink_component(id);
		}

	private:

		EntityManager* entity_{};
		DebugSystem* debug_{};
		ClockSystem* clock_{};
		RendererSystem* renderer_{};

		ComponentManager<PhysicsComponent> physics_components{};

	};

	template<>
	struct ComponentTraits<PhysicsComponent>
	{
		using System = PhysicsSystem;
	};
}