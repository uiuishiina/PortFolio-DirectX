#pragma once
#include"System.h"
#include"DebugSystem.h"
#include"PhysicsSystem.h"
#include"../Component/ColliderComponent.h"
#include"../Component/ComponentManager.h"

#include<concepts>

namespace App
{
	struct CollitionInfo
	{
		bool is_collition = false;


	};

	template<typename T,typename U>
	class CollitionAlgorithm final
	{
	public:

		static CollitionInfo check(const T& t, const U& u) { return {}; }
	};

	class ColliderSystem final : public ISystem
	{
	public:

		explicit ColliderSystem()
		{
			name_ = "ColliderSystem";
		}

		bool init_system(SystemManager& manager) override
		{
			auto* entity = manager.get_system<EntityManager>();
			auto* debug = manager.get_system<DebugSystem>();
			auto* physics = manager.get_system<PhysicsSystem>();

			if (!debug || !entity || !physics)
			{
				return false;
			}

			entity_ = entity;
			debug_ = debug;
			physics_ = physics;

			is_init = true;

			return true;
		}

		void update_system() override
		{

		}

		void shutdown_system() override
		{
			if (entity_ && is_init)
			{
				if (entity_->has_entitys())
				{
					entity_->remove_component_to_all<IColliderConponent>();
				}
			}
			is_init = false;
		}

		template<typename Component,typename... Args>
		requires std::derived_from<Component,IColliderConponent>
		std::unique_ptr<Component> create_component(
			Entity* entity,
			Args&&... args
		)
		{
			auto* transform = entity->get_component<TransformComponent>();
			if (!transform)
			{
				return nullptr;
			}
			return collider_components.create_component(
				transform,
				std::forward<Args>(args)...
			);
		}

		void unlink_component(ComponentUniqueID id)
		{
			collider_components.unlink_component(id);
		}

	private:

		EntityManager* entity_{};
		DebugSystem* debug_{};
		PhysicsSystem* physics_{};

		ComponentManager<IColliderConponent> collider_components{};
	};
}