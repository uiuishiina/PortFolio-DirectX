#pragma once
#include"../Function/MathF.h"
#include<cfloat>
#include<cassert>

/// <summary>
/// 便利アイテム名前空間
/// </summary>
namespace HandyItems {

	/// <summary>
	/// 数学名前空間
	/// </summary>
	namespace Math {

		/// <summary>
		/// 符号なし小数点構造体
		/// </summary>
		struct UFloat {

			/* ========== メンバー変数 ========== */

			float value_{};

		public:

			/* ========== メンバー関数 ========== */

			/* -- 設定 -- */

			/// <summary>
			/// コンストラクタ
			/// </summary>
			UFloat() = default;

			/// <summary>
			/// 引数付きコンストラクタ
			/// </summary>
			/// <param name="x">[ X ] の値</param>
			/// <param name="y">[ Y ] の値</param>
			UFloat(
				float value
			) :
				value_{value}
			{
				clamp_value();
			}

		private:

			void clamp_value()
			{
				value_ = MathF::clamp(value_, 0.0f, FLT_MAX);
			}

		public:

			/* ========== 演算子オーバーロード ========== */

			/* ===== アクセス ===== */

			/* ===== 加算 ===== */

			[[nodiscard]] operator float()
			{
				return value_;
			}

			[[nodiscard]] UFloat operator + (
				const float& right
				) const {

				return {
					value_ + right
				};
			}

			UFloat& operator += (
				const float& right
				) {

				*this = *this + right;
				clamp_value();

				return *this;
			}


			/* ===== 減算 ===== */

			[[nodiscard]] UFloat operator - (
				const float& right
				) const {

				return {
					value_ - right
				};
			}

			UFloat& operator -= (
				const float& right
				) {

				*this = *this - right;
				clamp_value();

				return *this;
			}


			/* ===== 乗算 ===== */

			[[nodiscard]] UFloat operator * (
				const float& right
				) const {

				return {
					value_ * right
				};
			}

			UFloat& operator *= (
				const float& right
				) {

				*this = *this * right;
				clamp_value();

				return *this;
			}

			/* ===== 除算 ===== */

			[[nodiscard]] UFloat operator / (
				float right
				) const {

				return {
					value_ / right
				};
			}

			UFloat& operator /= (
				float right
				) {

				*this = *this / right;
				clamp_value();

				return *this;
			}


			/* ===== 比較 ===== */

			bool operator == (const UFloat&) const = default;

		};
	}
}