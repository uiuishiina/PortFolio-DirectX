#pragma once

#include"../RendererSystem.h"

#include"../../../DirectX/CoreContext.h"
#include"../../../DirectX/ContainerContext.h"
#include"../../../DirectX/ClassModule/DescriptorGroup/ConstantBufferGroup.h"

namespace App
{

	class CreateConstnatBufferGroupFunc final
	{
	public:
		template<typename T>
		using ConstantBufferGroup = DirectX::ClassModule::StaticConstantBufferResource<T>;

		template<typename T>
		static RendererSystem::CreateResourceFunc create_constant_buffer_group_func(
			const T& data
		)
		{
			return[data](
				DirectX::CoreContext* core,
				DirectX::ContainerContext* container,
				DebugSystem* debug
				)
				{

				};
		}
	};
}