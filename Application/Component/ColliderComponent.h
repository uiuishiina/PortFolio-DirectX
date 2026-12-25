#pragma once

#include"Component.h"
#include<functional>
#include<variant>
#include"../System/TransformSystem.h"

#include"Bit/BitFlag.h"

namespace App
{
	/* === 前方宣言 === */

	class IColliderConponent;
	class SphereCollider;
	class BoxCollider;

	class Entity;

	template<typename ColliderConponent>
	struct ColliderInfo;

	template<>
	struct ColliderInfo<SphereCollider>
	{
		TransformComponent::Transform transform_{};
		float radius_{};
	};

	template<>
	struct ColliderInfo<BoxCollider>
	{
		TransformComponent::Transform transform_{};
		TransformComponent::Vector3 half_size{};
	};

	using ColliderVariant = std::variant<
		ColliderInfo<SphereCollider>,
		ColliderInfo<BoxCollider>
	>;


	enum class ColliderFlags
	{
		Player,
		Floor,
		Enemy,

		Count
	};


	using ColliderLayer = HandyItems::bit::BitEnumFlag<ColliderFlags>;

	using ColliderMask = HandyItems::bit::BitEnumFlag<ColliderFlags>;


	enum class CollisionState
	{
		Enter,
		Stay,
		Exit
	};

	struct CollisionInfo
	{
		IColliderConponent* self_{};
		IColliderConponent* other_{};

		TransformComponent::Vector3 normal_{};
		TransformComponent::Vector3 contact_point{};

		float penetration_depth{};
	};

	class IColliderConponent : public IComponent
	{
	public:
		
		explicit IColliderConponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformComponent* transform,
			Entity* entity
		) :
			transform_{ transform },
			entity_{ entity },
			IComponent{ id,func }
		{
		}

		void update()
		{
			if (!previous_.empty())
			{
				CollisionInfo info{};

				info.self_ = this;

				for (auto& pre : previous_)
				{
					info.other_ = pre;

					call_back(info, CollisionState::Exit);
				}
			}
			previous_ = current_;
			current_ = {};
		}

		virtual ColliderVariant get_collider_info() const = 0;

		void on_collision(const CollisionInfo& info)
		{
			CollisionState state{};

			//	対して増えない見積もりのため線形
			for (size_t i = 0; i < previous_.size(); ++i)
			{
				if (previous_[i] == info.other_)
				{
					state = CollisionState::Stay;

					std::swap(previous_[i], previous_.back());
					previous_.pop_back();

					break;
				}
			}
			call_back(info, state);

			current_.push_back(info.other_);
		}

		float bound_size = 1.0f;
		bool is_triger = false;

		float static_friction_ = 0.6f;
		float dynamic_friction_ = 0.4f;

		ColliderLayer layer_{};
		ColliderMask mask_{};

		std::function<void(const CollisionInfo&)> on_collition_enter{};
		std::function<void(const CollisionInfo&)> on_trigger_enter{};

		std::function<void(const CollisionInfo&)> on_collition_stay{};
		std::function<void(const CollisionInfo&)> on_trigger_stay{};

		std::function<void(const CollisionInfo&)> on_collition_exit{};
		std::function<void(const CollisionInfo&)> on_trigger_exit{};

		std::vector<IColliderConponent*> current_{};
		std::vector<IColliderConponent*> previous_{};

		Entity* get_entity() const
		{
			return entity_;
		}

	protected:

		void call_back(const CollisionInfo& info,CollisionState state)
		{
			auto func = [&](
				const std::function<void(const CollisionInfo&)>& func, 
				const CollisionInfo& info
				) {
					if (func)
					{
						func(info);
					}
			};

			if (state == App::CollisionState::Exit)
			{
				if (is_triger)
				{
					func(on_trigger_exit, info);
				}
				else
				{
					func(on_collition_exit, info);
				}
				return;
			}

			if (is_triger || info.other_->is_triger)
			{
				switch (state)
				{
				case App::CollisionState::Enter:
					func(on_trigger_enter, info);
					break;
				case App::CollisionState::Stay:
					func(on_trigger_stay, info);
					break;
				default:
					break;
				}
			}
			else
			{
				switch (state)
				{
				case App::CollisionState::Enter:
					func(on_collition_enter, info);
					break;
				case App::CollisionState::Stay:
					func(on_collition_stay, info);
					break;
				default:
					break;
				}
			}
		}

		TransformComponent* transform_{};
		Entity* entity_{};

	};

	class SphereCollider final : public IColliderConponent
	{
	public:

		explicit SphereCollider(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformComponent* transform,
			Entity* entity,
			float radius = 1.0f
		) :
			radius_{ radius },
			IColliderConponent{ id,func,transform,entity }
		{
		}

		ColliderVariant get_collider_info() const override
		{

			auto& transform = transform_->get_transform();
			return ColliderInfo<SphereCollider>{
				transform,
				radius_ * HandyItems::Math::MathF::max_value(
					transform.scale_.x_, 
					transform.scale_.y_, 
					transform.scale_.z_
				)
			};
		}

		float radius_{};

	};

	class BoxCollider final : public IColliderConponent
	{
	public:

		explicit BoxCollider(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformComponent* transform,
			Entity* entity
		) :
			IColliderConponent{ id,func,transform,entity }
		{
		}

		ColliderVariant get_collider_info() const override
		{

			auto& transform = transform_->get_transform();
			return ColliderInfo<BoxCollider>{
				transform,
				size_ * transform.scale_
			};
		}

		TransformComponent::Vector3 size_{ 1,1,1 };

	};

}