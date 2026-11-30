#pragma once

#include"Component.h"
#include<functional>
#include<variant>
#include"RendererComponent/TransformComponent.h"

namespace App
{
	/* === 前方宣言 === */

	class SphereCollider;


	template<typename ColliderConponent>
	struct ColliderInfo;

	template<>
	struct ColliderInfo<SphereCollider>
	{
		TransformItem::Transform transform_{};
		float radius_{};
	};

	using ColliderVariant = std::variant<
		ColliderInfo<SphereCollider>
	>;

	class IColliderConponent : public IComponent
	{
	public:
		
		explicit IColliderConponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformComponent* transform
		) :
			transform_{ transform },
			IComponent{ id,func }
		{
		}

		virtual ColliderVariant get_collider_info() const = 0;

		float bound_size = 1.0f;
		bool is_triger = false;

	protected:

		TransformComponent* transform_{};

	};

	class SphereCollider final : public IColliderConponent
	{
	public:

		explicit SphereCollider(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformComponent* transform,
			float radius = 1.0f
		) :
			radius_{ radius },
			IColliderConponent{ id,func,transform }
		{
		}

		ColliderVariant get_collider_info() const override
		{
			return ColliderInfo<SphereCollider>{
				transform_->get_transform(),
				radius_
			};
		}

		float radius_{};

	};

}