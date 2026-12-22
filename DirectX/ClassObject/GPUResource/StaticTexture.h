#pragma once

/* ========== Includeファイル ========== */

//	DirectX
#include"StaticResourceBase.h"

#include"../../Helpers/TextureLoadHelper.h"

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// DirectXオブジェクト名前空間
	/// </summary>
	namespace ClassObject {

		class StaticTexture final : public StaticResourceBase
		{

			[[nodiscard]] HRESULT create_texture(
				ID3D12Device* device_,
				ID3D12GraphicsCommandList* list_,
				Microsoft::WRL::ComPtr<ID3D12Resource>& upload_resource,
				const std::wstring& path
			)
			{
				auto image = Helper::TextureLoadHelper::load_texture(path);
				if (!image.has_value())
				{
					return E_INVALIDARG;
				}

				desc::StaticResourceDesc desc{};

				desc.resource_desc = Helper::TextureLoadHelper::create_texture2D_desc(
					image.value()
				);

				desc.final_state = D3D12_RESOURCE_STATE_GENERIC_READ;
			}
		private:

			[[nodiscard]] HRESULT create_resource_object(
				ID3D12Device* device_
			) override {

			}
		};

	}
}