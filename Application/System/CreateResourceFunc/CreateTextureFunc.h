#pragma once
#include"../RendererSystem.h"

#include"../../../DirectX/CoreContext.h"
#include"../../../DirectX/ContainerContext.h"
#include"../../../DirectX/ClassModule/StaticDescriptor/StaticTextureResource.h"

namespace App
{
	class CreateTextureFunc final
	{
	public:
		using StaticTextureResource = DirectX::ClassModule::StaticTextureResource;

		RendererSystem::CreateResourceFunc create_texture(
			const std::wstring& path,
			const std::string& name
		)
		{
			return[path, name](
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

					auto texture = std::make_unique<StaticTextureResource>();

					auto* allocator = container->heap_container.get_heap_allocator(
						DirectX::Container::DescriptorHeapKey{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV }
					);

					const auto hr = texture->create_static_texture_resource(
						core->device_.get(),
						core->graphic_list.get(),
						allocator,
						ref_vec[0],
						path
					);
					if (FAILED(hr))
					{
						if (debug)
						{
							debug->debug_error_log("Create StaticTexture Failed : Name = ", name);
						}
						return;
					}

					//	登録
					if (!container->static_resource_container.add_static_resource(
						DirectX::Container::StaticResourceKey{ name.c_str() },
						std::move(texture)
					)) {
						if (debug)
						{
							debug->debug_error_log("Add StaticTexture Failed : Name = ", name);
						}
						return;
					}
					if (debug)
					{
						debug->debug_log("Create StaticTexture SUCCEEDED : Name = ", name);
					}
			};
		}
	};
}