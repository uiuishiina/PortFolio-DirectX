#pragma once

#include"System.h"
#include"InputSystem.h"
#include"DebugSystem.h"
#include"WindowsSystem.h"

#include"../Component/TransformComponent.h"

namespace App
{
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

		}

		RectVector2 get_click_pos()
		{
			return click_pos;
		}
		RectVector2 get_mouse_pos()
		{
			return mouse_pos;
		}

	private:

		RectVector2 click_pos{};
		RectVector2 mouse_pos{};

		EntityManager* entity_{};
		DebugSystem* debug_{};
		WindowsSystem* window_{};

		WindowsSystem::SystemProc ui_proc();

	};
}