#pragma once

#include"System.h"
#include"InputSystem.h"
#include"WindowsSystem.h"

namespace App
{
	class UISystem final : public ISystem
	{
	public:

		explicit UISystem()
		{
			ISystem::name_ = "UISystem";
		}




	};
}