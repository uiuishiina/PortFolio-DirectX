#pragma once

/* ========== Includeファイル ========== */

//	DirectX
#include"../ClassObject/RootSignature.h"

//	その他
#include<span>

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// 補助名前空間
	/// </summary>
	namespace Helper {

		/// <summary>
		/// ルートシグネチャー設定構造体補助クラス
		/// </summary>
		class RootSignatureHelper 
		{
		public:
			/* ========== Publicメンバー関数 ========== */

			/* ===== 取得関数 ===== */

			/// <summary>
			/// ディスクリプタテーブル追加関数
			/// </summary>
			/// <param name="range">追加するテーブル</param>
			/// <param name="visibility">シェーダー可視フラグ</param>
			/// <returns>追加するルートパラメーター</returns>
			[[nodiscard]] static D3D12_ROOT_PARAMETER add_table(
				const D3D12_DESCRIPTOR_RANGE& range,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL
			) {

				auto root = base_parameter(
					D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE, 
					visibility
				);

				root.DescriptorTable.NumDescriptorRanges = UINT{ 1 };
				root.DescriptorTable.pDescriptorRanges = &range;

				return root;
			}

			/// <summary>
			/// コンスタント追加関数
			/// </summary>
			/// <param name="shader_register">シェーダー登録番号</param>
			/// <param name="num_values">コンスタントに入れる値</param>
			/// <param name="register_space">レジスタースペース</param>
			/// <param name="visibility">シェーダー可視フラグ</param>
			/// <returns>追加するルートパラメーター</returns>
			[[nodiscard]] static D3D12_ROOT_PARAMETER add_constant(
				UINT shader_register,
				UINT num_values,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL
			) {

				auto root = base_parameter(
					D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS, 
					visibility
				);

				root.Constants.ShaderRegister = shader_register;
				root.Constants.RegisterSpace = register_space;
				root.Constants.Num32BitValues = num_values;

				return root;
			}

			/// <summary>
			/// ディスクリプター追加関数
			/// </summary>
			/// <param name="type">ディスクリプタータイプ</param>
			/// <param name="shader_register">シェーダー登録番号</param>
			/// <param name="register_space">レジスタースペース</param>
			/// <param name="visibility">シェーダー可視フラグ</param>
			/// <returns>追加するルートパラメーター</returns>
			[[nodiscard]] static D3D12_ROOT_PARAMETER add_descriptor(
				D3D12_ROOT_PARAMETER_TYPE type,
				UINT shader_register,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL
			) {

				auto root = base_parameter(type, visibility);

				root.Descriptor.ShaderRegister = shader_register;
				root.Descriptor.RegisterSpace = register_space;

				return root;
			}

			[[nodiscard]] static D3D12_STATIC_SAMPLER_DESC add_liner_sampler(
				UINT shader_register,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL,
				D3D12_TEXTURE_ADDRESS_MODE mode = D3D12_TEXTURE_ADDRESS_MODE_WRAP
			)
			{
				auto desc = base_sampler(
					shader_register,
					register_space,
					visibility,
					mode
				);

				desc.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;

				return desc;
			}

			[[nodiscard]] static D3D12_STATIC_SAMPLER_DESC add_point_sampler(
				UINT shader_register,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL,
				D3D12_TEXTURE_ADDRESS_MODE mode = D3D12_TEXTURE_ADDRESS_MODE_WRAP
			)
			{
				auto desc = base_sampler(
					shader_register,
					register_space,
					visibility,
					mode
				);

				desc.Filter = D3D12_FILTER_MIN_MAG_MIP_POINT;

				return desc;
			}

			[[nodiscard]] static D3D12_STATIC_SAMPLER_DESC add_anisotropic_sampler(
				UINT shader_register,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL,
				D3D12_TEXTURE_ADDRESS_MODE mode = D3D12_TEXTURE_ADDRESS_MODE_WRAP
			)
			{
				auto desc = base_sampler(
					shader_register,
					register_space,
					visibility,
					mode
				);

				desc.Filter = D3D12_FILTER_ANISOTROPIC;

				return desc;
			}

			[[nodiscard]] static D3D12_STATIC_SAMPLER_DESC add_anisotropic_sampler(
				UINT shader_register,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL
			)
			{
				auto desc = base_sampler(
					shader_register,
					register_space,
					visibility,
					D3D12_TEXTURE_ADDRESS_MODE_WRAP
				);

				desc.MaxAnisotropy = 16;
				desc.Filter = D3D12_FILTER_ANISOTROPIC;

				return desc;
			}

			[[nodiscard]] static D3D12_STATIC_SAMPLER_DESC add_shadow_sampler(
				UINT shader_register,
				UINT register_space = 0,
				D3D12_SHADER_VISIBILITY visibility = D3D12_SHADER_VISIBILITY_ALL
			)
			{
				auto desc = base_sampler(
					shader_register,
					register_space,
					visibility,
					D3D12_TEXTURE_ADDRESS_MODE_BORDER
				);

				desc.ComparisonFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;
				desc.Filter = D3D12_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
				desc.BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_WHITE;

				return desc;
			}

		private:
			/* ========== Privateメンバー関数 ========== */

			/// <summary>
			/// コンストラクタ
			/// </summary>
			RootSignatureHelper() = default;

			/* ===== 初期化関数 ===== */

			/// <summary>
			/// ルートパラメーター初期化関数
			/// </summary>
			/// <param name="type">ルートパラメータータイプ</param>
			/// <param name="visibility">シェーダー可視フラグ</param>
			/// <returns>初期化したルートパラメーター</returns>
			[[nodiscard]] static D3D12_ROOT_PARAMETER base_parameter(
				D3D12_ROOT_PARAMETER_TYPE type,
				D3D12_SHADER_VISIBILITY visibility
			) {

				D3D12_ROOT_PARAMETER root{};
				root.ParameterType = type;
				root.ShaderVisibility = visibility;

				return root;
			}

			[[nodiscard]] static D3D12_STATIC_SAMPLER_DESC base_sampler(
				UINT shader_register,
				UINT register_space,
				D3D12_SHADER_VISIBILITY visibility,
				D3D12_TEXTURE_ADDRESS_MODE mode
			)
			{
				D3D12_STATIC_SAMPLER_DESC desc{};

				desc.AddressU = mode;
				desc.AddressV = mode;
				desc.AddressW = mode;

				desc.MipLODBias = 0.0f;
				desc.MaxAnisotropy = 1;

				desc.ComparisonFunc = D3D12_COMPARISON_FUNC_ALWAYS;

				desc.BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_BLACK;

				desc.MinLOD = 0.0f;
				desc.MaxLOD = D3D12_FLOAT32_MAX;

				desc.ShaderRegister = shader_register;
				desc.RegisterSpace = register_space;
				desc.ShaderVisibility = visibility;

				return desc;
			}

		};
	}
}