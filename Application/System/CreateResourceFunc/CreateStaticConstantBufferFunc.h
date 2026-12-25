#pragma once

#include"../RendererSystem.h"

#include"../../../DirectX/CoreContext.h"
#include"../../../DirectX/ContainerContext.h"
#include"../../../DirectX/ClassModule/StaticDescriptor/StaticConstantBufferResource.h"

namespace App
{

	class CreateStaticConstnatBufferFunc final
	{
	public:

		template<typename T>
		using StaitcConstantBuffer = DirectX::ClassModule::StaticConstantBufferResource<T>;

		template<typename T>
		static RendererSystem::CreateResourceFunc create_static_constant_buffer_func(
			const std::string& name,
			const T& data
		)
		{
			return [name, data](
				DirectX::CoreContext* core,
				DirectX::ContainerContext* container,
				DebugSystem* debug
				)
				{
					
					auto& upload = core->frame_resources[
						core->frame_resource_index->get_current_index()
					]->get_upload_resources();

					upload.add_upload(1);
					auto ref_vec = upload.allocate_references(1);

					auto buffer = std::make_unique<StaitcConstantBuffer<T>>();

					auto* allocator = container->heap_container.get_heap_allocator(
						DirectX::Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
					);

					const auto hr = buffer->create_static_constant_buffer_resource(
						core->device_.get(),
						core->graphic_list.get(),
						allocator,
						ref_vec[0],
						data
					);
					if (FAILED(hr))
					{
						if (debug)
						{
							debug->debug_error_log("Create StaitcConstantBuffer Failed : Name = ", name);
						}
						return;
					}

					//	登録
					if (!container->static_resource_container.add_static_resource(
						DirectX::Container::StaticResourceKey{ name.c_str() },
						std::move(buffer)
					)) {
						if (debug)
						{
							debug->debug_error_log("Add StaitcConstantBuffer Failed : Name = ", name);
						}
						return;
					}
					if (debug)
					{
						debug->debug_log("Create StaitcConstantBuffer SUCCEEDED : Name = ", name);
					}
				};
		}

	private:

		~CreateStaticConstnatBufferFunc() = default;

	};
}