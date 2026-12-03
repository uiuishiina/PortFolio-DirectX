#pragma once

#include"Component.h"

namespace App
{

	template<typename Component>
	class ComponentManager final
	{
	public:

		explicit ComponentManager(
			const std::function<void(const ComponentUniqueID&)>& func = {}
		):
			on_erase_func{ func }
		{
		}

		template<typename T = Component,typename... Args>
		std::unique_ptr<T> create_component(
			Args&&... args
		)
		{
			const auto id = ++next_id;

			auto component = std::make_unique<T>(
				id,
				[this, id]()
				{
					if (this)
					{
						this->unlink_component(id);
					}
				},
				std::forward<Args>(args)...
			);

			return components_.try_emplace(id, component.get()).second ?
				std::move(component) : nullptr;
		}

		void unlink_component(ComponentUniqueID id)
		{
			auto it = components_.find(id);
			if (it != components_.end())
			{
				/*
					UnlinkにSystemのUnlinkがが入っている
					入れ替えると再起するため抜けれない
					しかし、
				*/
				components_.erase(id);
				if (on_erase_func)
				{
					on_erase_func(id);
				}
			}
		}

		Component* get_component(const ComponentUniqueID& id) const noexcept
		{
			const auto it = components_.find(id);
			if (it == components_.end())
			{
				return nullptr;
			}
			return it->second;
		}

		std::vector<Component*> get_components() const noexcept
		{
			std::vector<Component*> vec{};

			for (auto& [id, component] : components_)
			{
				vec.push_back(component);
			}
			return vec;
		}

	private:

		ComponentID next_id{};

		std::function<void(const ComponentUniqueID&)> on_erase_func{};

		std::unordered_map<ComponentUniqueID, Component*> components_{};

	};
}