#pragma once
#include"../RendererSystem.h"
#include<DirectXTex.h>

namespace App
{
	class CreateTextureFunc final
	{
	public:

		RendererSystem::CreateResourceFunc create_texture(
			const std::string& path,
			const std::string& name
		)
		{
			return[path, name](
				DirectX::CoreContext* core,
				DirectX::ContainerContext* container,
				DebugSystem* debug
				)
				{

			};
		}
	};
}