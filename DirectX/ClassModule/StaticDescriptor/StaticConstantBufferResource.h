#pragma once

/* ========== Includeファイル ========== */

#include"../DescriptorResource.h"
#include"../../ClassObject/GPUResource/StaticConstantBuffer.h"


/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// オブジェクト機能統合名前空間
	/// </summary>
	namespace ClassModule {

		template<typename T>
		class StaticConstantBufferResource final : public ClassObject::StaticConstantBuffer<T>, public StaticDescriptorResource
		{
			using Resource = Microsoft::WRL::ComPtr<ID3D12Resource>;
		public:
			[[nodiscard]] HRESULT create_static_constant_buffer_resource(
				ID3D12Device* device_,
				ID3D12GraphicsCommandList* list_,
				DescriptorHeapAllocator* allocator,
				std::reference_wrapper<Resource> upload_resource,
				const T& data
			) {
				{
					const auto hr = initialize_resource(
						allocator
					);
					if (FAILED(hr))
					{
						return hr;
					}
				}

				const auto hr = ClassObject::StaticConstantBuffer<T>::create_static_constant_buffer(
					device_,
					list_,
					get_handles(),
					upload_resource.get(),
					data
				);
				if (FAILED(hr)) {
					return hr;
				}

				return S_OK;
			}
		};


	}
}