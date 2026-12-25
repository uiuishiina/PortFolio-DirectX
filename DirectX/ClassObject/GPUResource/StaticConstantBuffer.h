#pragma once

/* ========== Includeファイル ========== */

//	DirectX
#include"StaticResourceBase.h"
#include"../../Helpers/DescriptorHeapHandles.h"

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// DirectXオブジェクト名前空間
	/// </summary>
	namespace ClassObject {


		template<typename T>
		class StaticConstantBuffer : public StaticResourceBase
		{
		public:

			[[nodiscard]] HRESULT create_static_constant_buffer(
				ID3D12Device* device_,
				ID3D12GraphicsCommandList* list_,
				Helper::DescriptorHeapHandles handles,
				Microsoft::WRL::ComPtr<ID3D12Resource>& upload_resource,
				const T& buffer_data
			)
			{
				handles_ = handles;

				//	変数取得
				buffer_size = static_cast<UINT64>((sizeof(T) + 255) & ~255);

				//	StaticConstantBuffer用リソース設定作成
				desc::StaticResourceDesc desc{};

				//	バッファサイズをデータサイズ分用意
				desc.resource_desc = Helper::GPUResourceDescHelper::get_buffer_desc(buffer_size);

				//	初期データ作成
				desc.add_buffer_data(&buffer_data, buffer_size);

				//	最終的なリソース設定を、読み取り専用で作成
				desc.final_state = D3D12_RESOURCE_STATE_GENERIC_READ;

				//	リソース作成
				return create_static_resource(device_, list_, upload_resource, desc);
			}

			void set_constant_buffer(
				UINT register_index,
				ID3D12GraphicsCommandList* list_
			) {

				list_->SetGraphicsRootDescriptorTable(
					register_index,
					handles_.gpu_handle
				);
			}

			[[nodiscard]] Helper::DescriptorHeapHandles get_handles() const noexcept {

				return handles_;
			}

		private:

			/// <summary>
			/// ディスクリプターハンドル補助構造体
			/// </summary>
			Helper::DescriptorHeapHandles handles_{};

			[[nodiscard]] HRESULT create_resource_object(
				ID3D12Device* device_
			) override {

				D3D12_CONSTANT_BUFFER_VIEW_DESC Desc{};
				Desc.BufferLocation = resource_->GetGPUVirtualAddress();
				Desc.SizeInBytes = static_cast<UINT>(buffer_size);

				device_->CreateConstantBufferView(
					&Desc,
					handles_.cpu_handle
				);

				return S_OK;
			}

		};

	}
}