#pragma once

/* ========== Includeファイル ========== */

//	HandyItems
#include"Container/UniqueptrKeyMap.h"

//	DirectX
#include"../ClassObject/GPUResource/StaticResourceBase.h"

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/// <summary>
	/// コンテナ名前空間
	/// </summary>
	namespace Container {

		struct StaticResourceKey : public HandyItems::container::handle::LogicalKey {

			StaticResourceKey() = default;

			explicit StaticResourceKey(const char* key_name) :

				HandyItems::container::handle::LogicalKey{
				static_cast<std::uint32_t>(
					HandyItems::id::get_id::get_name_id<StaticResourceKey>(key_name)
					)
			} {}
		};

		struct StaticResourceEncodeKey : public HandyItems::container::handle::EncodedKey {};

		class StaticResourceContainer : HandyItems::container::UniqueptrKeyMap
			<
			StaticResourceKey,
			StaticResourceEncodeKey,
			ClassObject::StaticResourceBase
			>
		{
		public:

			[[nodiscard]] bool add_static_resource(
				const StaticResourceKey& key,
				std::unique_ptr<ClassObject::StaticResourceBase>&& resource
			) {

				return add_value(key, std::move(resource));
			}

			/* ===== 取得関数 ===== */

			[[nodiscard]] ClassObject::StaticResourceBase* get_static_resource(
				const StaticResourceKey& key
			) const noexcept {

				return get_unique(key);
			}
		};
	}
}