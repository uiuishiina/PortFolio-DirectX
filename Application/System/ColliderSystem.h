#pragma once
#include"System.h"
#include"DebugSystem.h"
#include"PhysicsSystem.h"
#include"ThreadSystem.h"
#include"../Component/ColliderComponent.h"
#include"../Component/ComponentManager.h"

#include<concepts>

namespace App
{


	struct CollitionAlgorithmInfo
	{
		bool is_collition = false;

		IColliderConponent* a_collider{};
		IColliderConponent* b_collider{};

		CollisionInfo info_{};
	};

	template<typename T,typename U>
	class CollitionAlgorithm final
	{
	public:

		static CollitionAlgorithmInfo check(const T& t, const U& u) { return {}; }
	};


	template<>
	class CollitionAlgorithm<ColliderInfo<SphereCollider>, ColliderInfo<SphereCollider>> final
	{
		using Sphere = ColliderInfo<SphereCollider>;
	public:

		static CollitionAlgorithmInfo check(const Sphere& t, const Sphere& u)
		{
			const auto length_vec = u.transform_.translation_ - t.transform_.translation_;
			const auto length = length_vec.length_squared();
			const auto radius_ = HandyItems::Math::MathF::squared(t.radius_ + u.radius_);
			if (length >= radius_)
			{
				return {};
			}

			const auto distance = HandyItems::Math::MathF::sqrt(length);

			CollitionAlgorithmInfo info{};

			info.is_collition = true;
			info.info_.penetration_depth = HandyItems::Math::MathF::sqrt(radius_ - length);
			info.info_.normal_ = distance > 0.0f
				? length_vec / distance : TransformComponent::Vector3{ 1.0f, 0.0f, 0.0f };


			return info;
		}
	};

	class OBB final
	{
		using Vector3 = TransformComponent::Vector3;
	public:
		struct OBBData
		{
			Vector3 center_{};

			Vector3 axis_[3]{};

			Vector3 half_size_{};

			OBBData(
				const ColliderInfo<BoxCollider>& box
			)
			{
				center_ = box.transform_.translation_;

				half_size_ = box.half_size;

				// Transformの回転からローカル軸を取得
				axis_[0] = HandyItems::Math::MathF::rotate(
					box.transform_.rotation_, Vector3{ 1.0f, 0.0f, 0.0f }
				);
				axis_[1] = HandyItems::Math::MathF::rotate(
					box.transform_.rotation_, Vector3{ 0.0f, 1.0f, 0.0f }
				);
				axis_[2] = HandyItems::Math::MathF::rotate(
					box.transform_.rotation_, Vector3{ 0.0f, 0.0f, 1.0f }
				);
			}
		};

		static bool test_axis(
			const OBBData& A,
			const OBBData& B,
			const Vector3& delta,
			const Vector3& axis,
			float& min_overlap,
			Vector3& best_axis)
		{
			const auto distance = HandyItems::Math::MathF::abs(
				HandyItems::Math::MathF::dot(
					delta, axis
				)
			);

			auto radiusA = 0.0f;
			auto radiusB = 0.0f;

			for (int i = 0; i < 3; ++i)
			{
				radiusA += A.half_size_[i] *
					HandyItems::Math::MathF::abs(
						HandyItems::Math::MathF::dot(
							A.axis_[i], axis
						)
					);


				radiusB += B.half_size_[i] *
					HandyItems::Math::MathF::abs(
						HandyItems::Math::MathF::dot(
							B.axis_[i], axis
						)
					);
			}

			const auto overlap = radiusA + radiusB - distance;

			if (overlap < 0.0f)
			{
				return false;
			}

			if (overlap < min_overlap)
			{
				min_overlap = overlap;

				best_axis = axis;

				if (HandyItems::Math::MathF::dot(delta, best_axis) < 0.0f)
				{
					best_axis = -best_axis;
				}
			}

			return true;
		}
	};

	template<>
	class CollitionAlgorithm<ColliderInfo<SphereCollider>, ColliderInfo<BoxCollider>> final
	{
		using Sphere = ColliderInfo<SphereCollider>;
		using Box = ColliderInfo<BoxCollider>;
		using Vector3 = TransformComponent::Vector3;
	public:

		static CollitionAlgorithmInfo check(
			const Sphere& sphere,
			const Box& box
		)
		{
			CollitionAlgorithmInfo result{};

			const OBB::OBBData obb{ box };

			const auto center = sphere.transform_.translation_;

			const auto diff = center - obb.center_;

			auto closest = obb.center_;

			// Sphere中心に最も近いOBB上の点を求める
			for (int i = 0; i < 3; ++i)
			{
				float distance = HandyItems::Math::MathF::dot(diff, obb.axis_[i]);

				distance = std::clamp(
					distance,
					-obb.half_size_[i],
					obb.half_size_[i]
				);

				closest += obb.axis_[i] * distance;
			}

			const Vector3 delta = closest - center;

			const float distance_sq = HandyItems::Math::MathF::dot(delta, delta);

			const float radius_sq = sphere.radius_ * sphere.radius_;

			if (distance_sq > radius_sq)
			{
				return result;
			}

			result.is_collition = true;

			const float distance = HandyItems::Math::MathF::sqrt(distance_sq);

			if (distance > 0.0001f)
			{
				result.info_.normal_ = delta / distance;
				result.info_.penetration_depth = sphere.radius_ - distance;
			}
			else
			{
				// Sphere中心がOBB内部にある場合
				// 最も近い面の法線を選択する
				float min_distance = std::numeric_limits<float>::max();

				Vector3 normal{};

				for (int i = 0; i < 3; ++i)
				{
					const float d = obb.half_size_[i] -
						HandyItems::Math::MathF::abs(
							HandyItems::Math::MathF::dot(diff, obb.axis_[i])
						);

					if (d < min_distance)
					{
						min_distance = d;

						const float sign =
							HandyItems::Math::MathF::dot(diff, obb.axis_[i]) >= 0.0f
							? 1.0f : -1.0f;

						normal = obb.axis_[i] * sign;
					}
				}

				// 法線はSphereからOBBに向ける
				result.info_.normal_ = -normal;

				result.info_.penetration_depth = sphere.radius_ + min_distance;
			}

			result.info_.contact_point = closest;

			return result;
		}
	};

	template<>
	class CollitionAlgorithm<ColliderInfo<BoxCollider>, ColliderInfo<SphereCollider>> final
	{
		using Sphere = ColliderInfo<SphereCollider>;
		using Box = ColliderInfo<BoxCollider>;
	public:

		static CollitionAlgorithmInfo check(
			const Box& box,
			const Sphere& sphere
		) {
			auto result = CollitionAlgorithm<ColliderInfo<SphereCollider>, ColliderInfo<BoxCollider>>::check(
				sphere, box
			);

			result.info_.normal_ = -result.info_.normal_;
			return result;
		}
	};


	enum class CollisionFilterMode
	{
		Both,	// 双方が許可
		Either	// 片方が許可
	};

	class ColliderSystem final : public ISystem
	{
	public:

		explicit ColliderSystem()
		{
			name_ = "ColliderSystem";
		}

		bool init_system(SystemManager& manager) override
		{
			auto* entity = manager.get_system<EntityManager>();
			auto* debug = manager.get_system<DebugSystem>();
			auto* physics = manager.get_system<PhysicsSystem>();
			auto* thread = manager.get_system<ThreadSystem>();

			if (!debug || !entity || !physics || !thread)
			{
				return false;
			}

			entity_ = entity;
			debug_ = debug;
			physics_ = physics;
			thread_ = thread;

			is_init = true;

			return true;
		}

		void update_system() override
		{

			for (auto& collider : collider_chasu)
			{
				collider->update();
			}
			
			using CollisionTask = WorkerManager::WorkResult<std::function<CollitionAlgorithmInfo()>>;

			std::vector<CollitionAlgorithmInfo> algorithm_infos{};
			std::vector<CollisionTask> collitiojn_{};

			//	数が多くない読みで簡易
			for (int i = 0; i < collider_chasu.size(); i++)
			{
				for (int j = i + 1; j < collider_chasu.size(); j++)
				{
					auto* a = collider_chasu[i];
					auto* b = collider_chasu[j];
					
					if (collision_enable(a, b))
					{

						auto infoA = a->get_collider_info();
						auto infoB = b->get_collider_info();

						auto task = thread_->submit([a, b, infoA, infoB]()
							{
								auto result = std::visit(
									[](const auto& lhs, const auto& rhs)
									{
										using T = std::decay_t<decltype(lhs)>;
										using U = std::decay_t<decltype(rhs)>;

										return CollitionAlgorithm<T, U>::check(lhs, rhs);
									},
									infoA,
									infoB
								);

								if (result.is_collition)
								{
									result.a_collider = a;
									result.b_collider = b;
								}

								return result;
							});

						if (task.has_value())
						{
							collitiojn_.push_back(std::move(task.value()));
						}
					}
				}
			}

			for (auto& future : collitiojn_)
			{
				auto result = future.get();
				if (result.is_collition)
				{
					algorithm_infos.push_back(std::move(result));
				}
			}

			if (algorithm_infos.empty())
			{
				return;
			}

			for (auto& algorithm_info : algorithm_infos)
			{

				auto info = algorithm_info.info_;

				info.self_ = algorithm_info.a_collider;
				info.other_ = algorithm_info.b_collider;

				algorithm_info.a_collider->on_collision(info);

				info.self_ = algorithm_info.b_collider;
				info.other_ = algorithm_info.a_collider;

				info.normal_ = -info.normal_;

				algorithm_info.b_collider->on_collision(info);

				physics_->add_collision_info(info);
			}

		}

		void shutdown_system() override
		{
			if (entity_ && is_init)
			{
				if (entity_->has_entitys())
				{
					entity_->remove_component_to_all<IColliderConponent>();
				}
			}
			is_init = false;
		}

		template<typename Component,typename... Args>
		requires std::derived_from<Component,IColliderConponent>
		SharedPtr<Component> create_component(
			Entity* entity,
			Args&&... args
		)
		{
			auto* transform = entity->get_component<TransformComponent>();
			if (!transform)
			{
				return nullptr;
			}
			auto component = collider_components.create_component<Component>(
				transform,
				entity,
				std::forward<Args>(args)...
			);
			if (component)
			{
				collider_chasu = collider_components.get_components();
			}
			return component;
		}

	private:

		void unlink_component(const ComponentUniqueID& id)
		{
			collider_chasu = collider_components.get_components();
		}

		bool collision_enable(IColliderConponent* a, IColliderConponent* b) const
		{
			if (filter_mode == CollisionFilterMode::Both)
			{
				if (
					a->layer_.any(b->mask_) &&
					b->layer_.any(a->mask_)
					)
				{
					return true;
				}
				return false;
			}
			else
			{
				if (
					a->layer_.any(b->mask_) ||
					b->layer_.any(a->mask_)
					)
				{
					return true;
				}
				return false;
			}
		}

		EntityManager* entity_{};
		DebugSystem* debug_{};
		PhysicsSystem* physics_{};
		ThreadSystem* thread_{};

		CollisionFilterMode filter_mode{};

		std::vector<IColliderConponent*> collider_chasu{};
		ComponentManager<IColliderConponent> collider_components{ 
			[this](const ComponentUniqueID& id) 
			{
				unlink_component(id);
			}
		};

	};

	template<>
	struct ComponentTraits<SphereCollider>
	{
		using System = ColliderSystem;
	};

	template<>
	struct ComponentTraits<BoxCollider>
	{
		using System = ColliderSystem;
	};
}