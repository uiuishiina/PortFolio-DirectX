#pragma once

#include<string>
#include<cstdint>
#include<unordered_map>
#include<memory>

#include"../Component/Component.h"

namespace App
{

	using EntityID = std::uint64_t;
	using EntityName = std::string;

	class Entity : HandyItems::others::NonCopyableBase
	{
	public:

		explicit Entity(
			const EntityID& id,
			const EntityName& name
		) :
			id_{ id },
			name_{ name }
		{

		};

		template<typename Component>
		Component* add_component(
			SharedPtr<Component> component
		)
		{
			if (!component)
			{
				return nullptr;
			}

			const auto id = get_component_id<Component>();

			if (components_.contains(id))
			{
				return nullptr;
			}

			auto* p = component.get();

			components_.emplace(
				id,
				std::move(component)
			);

			return p;
		}

		template<typename Component>
		Component* get_component()
		{
			const auto it = components_.find(get_component_id<Component>());

			if (it == components_.end())
			{
				return nullptr;
			}

			return static_cast<Component*>(
				it->second.get()
				);
		}

		template<typename Component>
		WeakPtr<Component> get_weak_component()
		{
			const auto it = components_.find(get_component_id<Component>());

			if (it == components_.end())
			{
				return {};
			}

			auto derived = std::dynamic_pointer_cast<Component>(it->second);

			return derived;
		}

		template<typename Component>
		void remove_component()
		{
			const auto id = get_component_id<Component>();
			const auto it = components_.find(id);

			if (it != components_.end())
			{
				components_.erase(id);
			}
		}

		virtual void start() {}
		virtual void update() {}
		virtual void ondestroy() {}

		EntityID get_id() const noexcept
		{
			return id_;
		}

		EntityName get_name() const noexcept
		{
			return name_;
		}

	private:

		EntityID id_{};

		EntityName name_{};

		std::unordered_map<ComponentID, SharedPtr<IComponent>> components_{};

	};
}