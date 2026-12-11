#pragma once

/* ========== Includeファイル ========== */

#include"../ClassObject/ShaderCompiler.h"

#include<vector>

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// リソース名前空間
	/// </summary>
	namespace Resource {

		/// <summary>
		/// シェーダー名前空間
		/// </summary>
		namespace Shaders {

			using UsingShader = std::pair<
				std::string,
				ClassObject::desc::ShaderDesc
			>;

			const UsingShader DefaultVertex{
				"DefaultVertex",
				{
					L"../DirectX/Resource/HLSL/DefaultVertex.hlsl",
					"main",
					"vs_5_0"
				}
			};

			const UsingShader DefaultPixel{
				"DefaultPixel",
				{
					L"../DirectX/Resource/HLSL/DefaultPixel.hlsl",
					"main",
					"ps_5_0"
				}
			};

			const UsingShader ColorVertex{
				"ColorVertex",
				{
					L"../DirectX/Resource/HLSL/ColorVertex.hlsl",
					"main",
					"vs_5_0"
				}
			};

			const UsingShader ColorPixel{
				"ColorPixel",
				{
					L"../DirectX/Resource/HLSL/ColorPixel.hlsl",
					"main",
					"ps_5_0"
				}
			};

			const UsingShader ConstantVertex{
				"ConstantVertex",
				{
					L"../DirectX/Resource/HLSL/ConstantVertex.hlsl",
					"main",
					"vs_5_0"
				}
			};

			const UsingShader ConstantPixel{
				"ConstantPixel",
				{
					L"../DirectX/Resource/HLSL/ConstantPixel.hlsl",
					"main",
					"ps_5_0"
				}
			};

			const UsingShader UIVertex{
				"UIVertex",
				{
					L"../DirectX/Resource/HLSL/UIVertex.hlsl",
					"main",
					"vs_5_0"
				}
			};

			const UsingShader NormalVertex{
				"NormalVertex",
				{
					L"../DirectX/Resource/HLSL/NormalVertex.hlsl",
					"main",
					"vs_5_0"
				}
			};

			const UsingShader NormalPixel{
				"NormalPixel",
				{
					L"../DirectX/Resource/HLSL/NormalPixel.hlsl",
					"main",
					"ps_5_0"
				}
			};

		}
	}


	/// <summary>
	/// シェーダー設定構造体作成補助関数
	/// </summary>
	/// <param name="name">シェーダー名称</param>
	/// <param name="desc">HLSLシェーダー設定構造体</param>
	/// <returns>作成したシェーダー設定構造体の要素</returns>
	[[nodiscard]] inline std::pair<
		std::string,
		ClassObject::desc::ShaderDesc
	> make_shader_desc(
		std::string name,
		const ClassObject::desc::ShaderDesc& desc
	) {

		return { name,desc };
	}

	/// <summary>
	/// シェーダー設定構造体作成補助関数オーバーロード
	/// </summary>
	/// <param name="desc_">上部名前空間等で事前作成した要素</param>
	/// <returns>作成したシェーダー設定構造体の要素</returns>
	[[nodiscard]] inline std::pair<
		std::string,
		ClassObject::desc::ShaderDesc
	> make_shader_desc(
		const Resource::Shaders::UsingShader& desc_
	) {

		return { desc_ };
	}
}