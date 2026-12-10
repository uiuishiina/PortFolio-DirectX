#pragma once

#include"System.h"
#include"InputSystem.h"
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
			auto* window = manager.get_system<WindowsSystem>();
			if (!window)
			{
				return false;
			}

			window_ = window;
			is_init = true;

			return true;
		}

		void update_system() override
		{

		}

		void shutdown_system() override
		{

		}

	private:

		RectTransform click_pos{};
		RectTransform mouse_pos{};

		WindowsSystem* window_{};



	};
}