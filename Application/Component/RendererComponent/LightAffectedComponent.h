#pragma once

#include"LightComponent.h"

namespace App 
{
	class LightAffectedComponent final : public IComponent
	{
	public:

		explicit LightAffectedComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			WeakPtr<LightComponent> main_right
		) :
			IComponent{ id,func }
		{
			light_vec.push_back(main_right);
		}

		void add_light(
			WeakPtr<LightComponent> light
		)
		{
			light_vec.push_back(light);
		}

		void update()
		{
			light_vec.erase(
				std::remove_if(
					light_vec.begin(),
					light_vec.end(),
					[](const auto& light)
					{
						return light.expired();
					}
				),
				light_vec.end()
			);
		}

		std::vector<WeakPtr<LightComponent>> get_lights()const noexcept
		{
			return light_vec;
		}

		bool has_light()const noexcept
		{
			return !light_vec.empty();
		}

	private:
		
		std::vector<WeakPtr<LightComponent>> light_vec;

	};
}