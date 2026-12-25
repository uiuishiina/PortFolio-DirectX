
/* ========== Includeファイル ========== */

#include"../DescriptorResource.h"
#include"../../ClassObject/GPUResource/StaticTexture.h"


/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// オブジェクト機能統合名前空間
	/// </summary>
	namespace ClassModule {

		class StaticTextureResource final : public ClassObject::StaticTexture, public StaticDescriptorResource
		{
			using Resource = Microsoft::WRL::ComPtr<ID3D12Resource>;
		public:
			[[nodiscard]] HRESULT create_static_texture_resource(
				ID3D12Device* device_,
				ID3D12GraphicsCommandList* list_,
				DescriptorHeapAllocator* allocator,
				std::reference_wrapper<Resource> upload_resource,
				const std::wstring& path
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

				const auto hr = ClassObject::StaticTexture::create_texture(
					device_,
					list_,
					StaticDescriptorResource::get_handles(),
					upload_resource.get(),
					path
				);
				if (FAILED(hr)) {
					return hr;
				}

				return S_OK;
			}
		};


	}
}
