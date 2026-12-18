#pragma once

#include"System.h"
#include"InputSystem.h"
#include"DebugSystem.h"
#include"WindowsSystem.h"

#include"../Component/TransformComponent.h"

#include<algorithm>

namespace App
{
	class IUIObjComponent : public IComponent
	{
	public:

		explicit IUIObjComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			WeakPtr<RectTransformComponent> rect
		) :
			rect_{rect},
			IComponent{ id,func }
		{};

		virtual bool in_valid_range(const RectVector2& pos) = 0;

		virtual void on_mouse_down(const RectVector2& pos) {}

		virtual void on_mouse_up(const RectVector2& pos) {}


	protected:
		WeakPtr<RectTransformComponent> rect_{};

	};

	class UIButton : public IUIObjComponent
	{
	public:
		explicit UIButton(
			const ComponentUniqueID& id,
			RemoveFunc func,
			WeakPtr<RectTransformComponent> rect
		) :
			IUIObjComponent{ id,func,rect }
		{};

		bool in_valid_range(const RectVector2& pos) override
		{
			if (auto rect = rect_.lock())
			{
				auto transform = rect->get_transform();

				const auto s = HandyItems::Math::MathF::sin(transform.rotation_);
				const auto c = HandyItems::Math::MathF::cos(transform.rotation_);

				auto localPosition = pos - transform.pivot_;

				HandyItems::Math::Float2 rotatedPosition{};

				rotatedPosition.x_ = localPosition.x_ * c + localPosition.y_ * s;

				rotatedPosition.y_ = -localPosition.x_ * s + localPosition.y_ * c;

				// Buttonのローカル座標に変換
				rotatedPosition =  -transform.position_ + rotatedPosition;

				// 矩形内部か判定
				return
					rotatedPosition.x_ >= transform .position_.x_ -transform.size_.x_ &&
					rotatedPosition.y_ >= transform.position_.y_ -transform.size_.y_ &&
					rotatedPosition.x_ <= transform.size_.x_ &&
					rotatedPosition.y_ <= transform.size_.y_;

			}

			return false;
		}

		void on_mouse_down(const RectVector2& pos) override 
		{
			if (auto rect = rect_.lock())
			{
				rect->get_transform().position_.x_ -= 10;
			}
		}

	};

	class UISystem final : public ISystem
	{
	public:

		explicit UISystem()
		{
			ISystem::name_ = "UISystem";
		}

		bool init_system(SystemManager& manager) override
		{
			auto* entity = manager.get_system<EntityManager>();
			auto* debug = manager.get_system<DebugSystem>();
			auto* window = manager.get_system<WindowsSystem>();
			if (
				!entity	||
				!debug ||
				!window
				)
			{
				return false;
			}

			if (!window->is_initialize())
			{
				return false;
			}

			entity_ = entity;
			debug_ = debug;
			window_ = window;

			window_->add_system_proc<UISystem>(
				ui_proc()
			);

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
					entity_->remove_component_to_all<IUIObjComponent>();
				}
			}
			is_init = false;
		}

		RectVector2 get_click_pos()
		{
			return click_pos;
		}
		RectVector2 get_mouse_pos()
		{
			return mouse_pos;
		}

		template<typename Component, typename... Args>
			requires std::derived_from<Component, IUIObjComponent>
		SharedPtr<Component> create_component(
			Entity* entity,
			Args&&... args
		)
		{
			auto rect = entity->get_weak_component<RectTransformComponent>();
			if (!rect.lock())
			{
				return nullptr;
			}
			auto component = ui_obj_components.create_component<Component>(
				rect,
				std::forward<Args>(args)...
			);
			if (component)
			{
				ui_obj_chasu = get_chasu();
			}
			return component;
		}

	private:

		std::vector<IUIObjComponent*> get_chasu()
		{
			auto vec = ui_obj_components.get_components();
			std::sort(vec.begin(), vec.end());
			return vec;
		}

		void unlink_component(const ComponentUniqueID& id)
		{
			ui_obj_chasu = get_chasu();
		}

		RectVector2 click_pos{};
		RectVector2 mouse_pos{};

		EntityManager* entity_{};
		DebugSystem* debug_{};
		WindowsSystem* window_{};

		std::vector<IUIObjComponent*> ui_obj_chasu{};
		ComponentManager<IUIObjComponent> ui_obj_components{
			[this](const ComponentUniqueID& id)
			{
				unlink_component(id);
			}
		};

		WindowsSystem::SystemProc ui_proc();

	};

	template<>
	struct ComponentTraits<UIButton>
	{
		using System = UISystem;
	};
}