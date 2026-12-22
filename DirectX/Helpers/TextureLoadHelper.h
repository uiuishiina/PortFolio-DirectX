#pragma once

#include<optional>
#include<string>
#include<d3d12.h>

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
			[[nodiscard]] static std::optional<ScratchImage> load_texture(
				const std::wstring& path
			);

			[[nodiscard]] static D3D12_RESOURCE_DESC create_texture2D_desc(
				const ScratchImage& image
			);

		private:

			TextureLoadHelper() = default;
			~TextureLoadHelper() = default;
		};
	}
}