#pragma once

#include"System.h"
#include"../Component/ComponentManager.h"
#include"../Component/TransformComponent.h"

namespace App
{
	/*
		Transfromを扱うシステム
		Compoennt作成の機能のみ
	*/
	class TransformSystem final : public ISystem
	{
	public:

		explicit TransformSystem()
		{
			name_ = "TransformSystem";
		}

		bool init_system(SystemManager& manager) override
		{
			auto* entity = manager.get_system<EntityManager>();
			if (!entity)
			{
				return false;
			}

			entity_ = entity;
			is_init = true;

			return true;
		}

		void update_system() override
		{

		}

		void shutdown_system() override
		{
			if (is_init)
			{
				entity_->remove_component_to_all<TransformComponent>();
			}

			is_init = false;
		}

		template<typename Component>
		SharedPtr<Component> create_component()
		{
			if constexpr (std::is_same_v<Component, TransformComponent>)
			{
				return transform_components.create_component();
			}
			else if constexpr (std::is_same_v<Component, RectTransformComponent>)
			{
				return rect_components.create_component();
			}
			else
			{
				return nullptr;
			}
		}

	private:

		EntityManager* entity_{};

		ComponentManager<TransformComponent> transform_components{};
		ComponentManager<RectTransformComponent> rect_components{};

	};

	template<>
	struct ComponentTraits<TransformComponent>
	{
		using System = TransformSystem;
	};

	template<>
	struct ComponentTraits<RectTransformComponent>
	{
		using System = TransformSystem;
	};

}