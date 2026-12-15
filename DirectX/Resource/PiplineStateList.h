#pragma once

/* ========== Includeファイル ========== */

#include"../ClassObject/RootSignature.h"
#include"../ClassObject/PiplineState.h"

#include"../Helpers/RootSignatureHelper.h"
#include"../Helpers/PiplineStateHelper.h"

#include"../Helpers/PiplineStateReference.h"

#include<vector>
#include<tuple>

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// リソース名前空間
	/// </summary>
	namespace Resource {

		/// <summary>
		/// ルートシグネチャー名前空間
		/// </summary>
		namespace RootSignatures {

			using UsingRootSignature = std::pair<
				std::string, 
				ClassObject::desc::RootSignatureDesc
			>;

			const D3D12_DESCRIPTOR_RANGE B0{
				D3D12_DESCRIPTOR_RANGE_TYPE_CBV ,1,0,0,D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND
			};

			const D3D12_DESCRIPTOR_RANGE B1{
				D3D12_DESCRIPTOR_RANGE_TYPE_CBV ,1,1,0,D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND
			};

			const D3D12_DESCRIPTOR_RANGE B2{
				D3D12_DESCRIPTOR_RANGE_TYPE_CBV ,1,2,0,D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND
			};

			const D3D12_DESCRIPTOR_RANGE B3{
				D3D12_DESCRIPTOR_RANGE_TYPE_CBV ,1,3,0,D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND
			};

			const D3D12_DESCRIPTOR_RANGE B4{
				D3D12_DESCRIPTOR_RANGE_TYPE_CBV ,1,4,0,D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND
			};

			const D3D12_DESCRIPTOR_RANGE B5{
				D3D12_DESCRIPTOR_RANGE_TYPE_CBV ,1,5,0,D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND
			};

			const UsingRootSignature Default{
				"Default",
				{
					.flags_ = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
				}
			};

			const UsingRootSignature Color{
				"Color",
				{
					.flags_ = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
				}
			};

			const UsingRootSignature Constant{
				"Constant",
				{
					.parameters_ = {
						{
							Helper::RootSignatureHelper::add_table(
								B0,
								D3D12_SHADER_VISIBILITY_VERTEX
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B1,
								D3D12_SHADER_VISIBILITY_VERTEX
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B2,
								D3D12_SHADER_VISIBILITY_PIXEL
							)
						}
					},
					.flags_ = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
				}
			};

			const UsingRootSignature UI{
				"UI",
				{
					.parameters_ = {
						{
							Helper::RootSignatureHelper::add_table(
								B2,
								D3D12_SHADER_VISIBILITY_PIXEL
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B3,
								D3D12_SHADER_VISIBILITY_VERTEX
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B4,
								D3D12_SHADER_VISIBILITY_VERTEX
							)
						}
					},
					.flags_ = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
				}
			};


			const UsingRootSignature Normal{
				"Normal",
				{
					.parameters_ = {
						{
							Helper::RootSignatureHelper::add_table(
								B0,
								D3D12_SHADER_VISIBILITY_VERTEX
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B1,
								D3D12_SHADER_VISIBILITY_VERTEX
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B2,
								D3D12_SHADER_VISIBILITY_PIXEL
							)
						},{
							Helper::RootSignatureHelper::add_table(
								B5,
								D3D12_SHADER_VISIBILITY_PIXEL
							)
						}
					},
					.samplers_ = {
						Helper::RootSignatureHelper::add_liner_sampler(
							0,
							1
						)
					},
					.flags_ = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
				}
			};

		}
		
		/// <summary>
		/// パイプラインステート名前空間
		/// </summary>
		namespace PiplineStates {

			using UsingPiplineState = std::tuple<
				std::string,
				ClassObject::desc::PiplineStateReferenceName,
				ClassObject::desc::PipelineStateDesc
			>;

			/// <summary>
			/// 設定上書き関数
			/// </summary>
			/// <typeparam name="T">上書きする設定</typeparam>
			/// <typeparam name="Func">適用する関数</typeparam>
			/// <param name="value">上書きする設定</param>
			/// <param name="func">適用する関数</param>
			/// <returns>上書き下設定</returns>
			template<typename T, typename Func>
			T Override(T value, Func&& func) {

				func(value);
				return value;
			}

			const UsingPiplineState Default{
				"Default",
				{
					.root_name = "Default",
					.vs_name = "DefaultVertex",
					.ps_name = "DefaultPixel"
				},
				{
					//	シェーダ入力設定
					.input_elements = {
						{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
					},

					//	ラスタライザ設定
					.rasterizer_desc = Override(
						Helper::PiplineStateHelper::default_rasterizer(),
						[](auto& desc) {
							desc.FillMode = static_cast<D3D12_FILL_MODE>(3);
						}),

					//	ブレンド設定
					.blend_desc = Helper::PiplineStateHelper::default_blend(),

					//	デプス設定
					.depth_stencil_desc = Helper::PiplineStateHelper::enable_depth(),
					.dsv_format = DXGI_FORMAT_D32_FLOAT
				}
			};

			const UsingPiplineState Color{
				"Color",
				{
					.root_name = "Color",
					.vs_name = "ColorVertex",
					.ps_name = "ColorPixel"
				},
				{
					//	シェーダ入力設定
					.input_elements = {
						{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
						{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
					},

					//	ラスタライザ設定
					.rasterizer_desc = Override(
						Helper::PiplineStateHelper::default_rasterizer(),
						[](auto& desc) {
							desc.FillMode = static_cast<D3D12_FILL_MODE>(3);
						}),

					//	ブレンド設定
					.blend_desc = Helper::PiplineStateHelper::enable_blend(),

					//	デプス設定
					.depth_stencil_desc = Helper::PiplineStateHelper::enable_depth(),
					.dsv_format = DXGI_FORMAT_D32_FLOAT
				}
			};

			const UsingPiplineState Constant{
				"Constant",
				{
					.root_name = "Constant",
					.vs_name = "ConstantVertex",
					.ps_name = "ConstantPixel"
				},
				{
					//	シェーダ入力設定
					.input_elements = {
						{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
					},

				//	ラスタライザ設定
				.rasterizer_desc = Override(
					Helper::PiplineStateHelper::default_rasterizer(),
					[](auto& desc) {
						desc.FillMode = static_cast<D3D12_FILL_MODE>(3);
					}),

				//	ブレンド設定
				.blend_desc = Helper::PiplineStateHelper::default_blend(),

				//	デプス設定
				.depth_stencil_desc = Helper::PiplineStateHelper::enable_depth(),
				.dsv_format = DXGI_FORMAT_D32_FLOAT
			}
			};


			const UsingPiplineState UI{
				"UI",
				{
					.root_name = "UI",
					.vs_name = "UIVertex",
					.ps_name = "ConstantPixel"
				},
				{
					//	シェーダ入力設定
					.input_elements = {
						{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
					},

				//	ラスタライザ設定
				.rasterizer_desc = Override(
					Helper::PiplineStateHelper::default_rasterizer(),
					[](auto& desc) {
						desc.FillMode = static_cast<D3D12_FILL_MODE>(3);
					}),

				//	ブレンド設定
				.blend_desc = Helper::PiplineStateHelper::default_blend(),

				//	デプス設定
				.depth_stencil_desc = Helper::PiplineStateHelper::enable_depth(),
				.dsv_format = DXGI_FORMAT_D32_FLOAT
			}
			};

			const UsingPiplineState Normal{
				"Normal",
				{
					.root_name = "Normal",
					.vs_name = "NormalVertex",
					.ps_name = "NormalPixel"
				},
				{
					//	シェーダ入力設定
					.input_elements = {
						{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
						{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
					},

				//	ラスタライザ設定
				.rasterizer_desc = Override(
					Helper::PiplineStateHelper::default_rasterizer(),
					[](auto& desc) {
						desc.FillMode = static_cast<D3D12_FILL_MODE>(3);
					}),

				//	ブレンド設定
				.blend_desc = Helper::PiplineStateHelper::default_blend(),

				//	デプス設定
				.depth_stencil_desc = Helper::PiplineStateHelper::enable_depth(),
				.dsv_format = DXGI_FORMAT_D32_FLOAT
			}
			};
		}
	}


	/// <summary>
	/// ルートシグネチャー作成構造体補助関数
	/// </summary>
	/// <param name="name">ルートシグネチャー名称</param>
	/// <param name="desc">ルートシグネチャー設定構造体</param>
	/// <returns>作成したルートシグネチャー作成構造体の要素</returns>
	[[nodiscard]] inline std::pair<
		std::string,
		ClassObject::desc::RootSignatureDesc
	> make_root_desc(
		std::string name,
		const ClassObject::desc::RootSignatureDesc& desc
	) {

		return { name,desc };
	}

	/// <summary>
	/// ルートシグネチャー作成構造体補助関数オーバーロード
	/// </summary>
	/// <param name="desc_">上部名前空間等で事前作成した要素</param>
	/// <returns>作成したルートシグネチャー作成構造体の要素</returns>
	[[nodiscard]] inline std::pair<
		std::string,
		ClassObject::desc::RootSignatureDesc
	> make_root_desc(
		const Resource::RootSignatures::UsingRootSignature& desc_
	) {

		return { desc_ };
	}

	/// <summary>
	/// パイプラインステート作成構造体補助関数
	/// </summary>
	/// <param name="name">パイプラインステート名称</param>
	/// <param name="ref">パイプラインステート外部参照補助構造体</param>
	/// <param name="desc">パイプラインステート設定構造体</param>
	/// <returns>作成したパイプラインステート作成構造体の要素</returns>
	[[nodiscard]] inline std::tuple<
		std::string,
		ClassObject::desc::PiplineStateReferenceName,
		ClassObject::desc::PipelineStateDesc
	> make_pipline_desc(
		std::string name,
		ClassObject::desc::PiplineStateReferenceName ref,
		ClassObject::desc::PipelineStateDesc desc
	) {

		return { name,ref,desc };
	}

	/// <summary>
	/// パイプラインステート作成構造体補助関数オーバーロード
	/// </summary>
	/// <param name="desc_">上部名前空間等で事前作成した要素</param>
	/// <returns>作成したパイプラインステート作成構造体の要素</returns>
	[[nodiscard]] inline std::tuple<
		std::string,
		ClassObject::desc::PiplineStateReferenceName,
		ClassObject::desc::PipelineStateDesc
	> make_pipline_desc(
		const Resource::PiplineStates::UsingPiplineState& desc_
	) {

		return { desc_ };
	}
}