#pragma once

#include<optional>
#include<string>
#include<d3d12.h>
#include<vector>

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	class ScratchImage;

	/// <summary>
	/// 補助名前空間
	/// </summary>
	namespace Helper {

		class TextureLoadHelper final
		{
		public:

			using ScratchImage = ScratchImage;

			[[nodiscard]] static std::optional<ScratchImage> load_texture(
				const std::wstring& path
			);

			[[nodiscard]] static D3D12_RESOURCE_DESC create_texture2D_desc(
				const ScratchImage& image
			);

			[[nodiscard]] static std::vector<D3D12_SUBRESOURCE_DATA> prepare_upload(
				ID3D12Device* device_,
				const ScratchImage& image
			);

		private:

			TextureLoadHelper() = default;
			~TextureLoadHelper() = default;
		};
	}
}