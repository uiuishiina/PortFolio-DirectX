#pragma once

/* ========== Includeファイル ========== */

#include<memory>

//	DirectX
#include"StaticResourceBase.h"

#include"../../Helpers/TextureLoadHelper.h"
#include"../../Helpers/DescriptorHeapHandles.h"

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// DirectXオブジェクト名前空間
	/// </summary>
	namespace ClassObject {

		class StaticTexture : public StaticResourceBase
		{
		public:
			StaticTexture();
			~StaticTexture();

			[[nodiscard]] HRESULT create_texture(
				ID3D12Device* device_,
				ID3D12GraphicsCommandList* list_,
				Helper::DescriptorHeapHandles handles,
				Microsoft::WRL::ComPtr<ID3D12Resource>& upload_resource,
				const std::wstring& path
			);

			void set_texture(
				UINT register_index,
				ID3D12GraphicsCommandList* list_
			) const {

				list_->SetGraphicsRootDescriptorTable(
					register_index,
					handles_.gpu_handle
				);
			}

			[[nodiscard]] Helper::TextureLoadHelper::ScratchImage* get_image()const
			{
				return image_.get();
			}

			[[nodiscard]] Helper::DescriptorHeapHandles get_handles() const noexcept {

				return handles_;
			}
		private:

			/// <summary>
			/// ディスクリプターハンドル補助構造体
			/// </summary>
			Helper::DescriptorHeapHandles handles_{};

			std::unique_ptr<Helper::TextureLoadHelper::ScratchImage> image_{};

			DXGI_FORMAT format_{};
			UINT mip_levels{};

			[[nodiscard]] HRESULT create_resource_object(
				ID3D12Device* device_
			) override;
		};

	}
}