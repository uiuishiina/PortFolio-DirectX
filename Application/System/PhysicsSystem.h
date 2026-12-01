#pragma once
#include"System.h"
#include"DebugSystem.h"
#include"ClockSystem.h"
#include"RendererSystem.h"
#include"../Component/ComponentManager.h"
#include"../Component/ColliderComponent.h"
#include"../Component/PhysicsComponent.h"

namespace App
{
	struct CollisionPhysicsInfo
	{
		PhysicsComponent* a_physics{};
		PhysicsComponent* b_physics{};

		CollisionInfo info{};
	};

	class PhysicsSystem final : public ISystem
	{
	public:

		explicit PhysicsSystem()
		{
			name_ = "PhysicsSystem";
		}

		bool init_system(SystemManager& manager) override
		{
			auto* entity = manager.get_system<EntityManager>();
			auto* debug = manager.get_system<DebugSystem>();
			auto* clock = manager.get_system<ClockSystem>();
			auto* renderer = manager.get_system<RendererSystem>();

			if (!entity ||!debug || !clock || !renderer)
			{
				return false;
			}
			
			entity_ = entity;
			debug_ = debug;
			clock_ = clock;
			renderer_ = renderer;

			is_init = true;
			return true;
		}

		void update_system() override
		{
			auto components = physics_components.get_components();
			if (!components.empty())
			{
				auto delta_time = clock_->get_delta_time();
				for (auto& component : components)
				{
					component->update(delta_time);
				}
			}

			if (infos_.empty())
			{
				return;
			}
			for (auto& info : infos_)
			{
				const float invA = info.a_physics
					? info.a_physics->inverse_mass() : 0.0f;

				const float invB = info.b_physics
					? info.b_physics->inverse_mass() : 0.0f;

				auto total_mass = invA + invB;
				if (total_mass <= 0.0f)
				{
					continue;
				}

				const auto c = info.info.penetration_depth / total_mass;

				const auto velocityA = info.a_physics
					? info.a_physics->get_linear_velocity()
					: TransformItem::Vector3{};

				const auto velocityB = info.b_physics
					? info.b_physics->get_linear_velocity()
					: TransformItem::Vector3{};

				// 相対速度
				const auto relative_velocity = velocityB - velocityA;

				const float velocity_normal = HandyItems::Math::MathF::dot(
					relative_velocity, info.info.normal_
				);

				// 近づいている場合だけ衝突応答
				if (velocity_normal < 0.0f)
				{
					const float restitution = 0.0f;

					const float impulse_magnitude =
						-(1.0f + restitution) * velocity_normal
						/ total_mass;

					const auto impulse = info.info.normal_ * impulse_magnitude;

					if (info.a_physics)
					{
						info.a_physics->add_impulse(-impulse);
					}

					if (info.b_physics)
					{
						info.b_physics->add_impulse(impulse);
					}

					// =================================
					// 摩擦インパルス
					// =================================

					// 接線方向の速度
					auto tangent = relative_velocity - info.info.normal_ * velocity_normal;

					const float tangent_length = tangent.length();

					if (tangent_length > 0.0001f)
					{
						tangent /= tangent_length;

						float jt =
							-HandyItems::Math::MathF::dot(
								relative_velocity, tangent
							) / total_mass;

						// 摩擦係数の合成
						const float staticA = info.info.self_
							? info.info.self_->static_friction_ : 0.6f;

						const float staticB = info.info.other_
							? info.info.other_->static_friction_ : 0.6f;

						const float dynamicA = info.info.self_
							? info.info.self_->dynamic_friction_ : 0.4f;

						const float dynamicB = info.info.other_
							? info.info.other_->dynamic_friction_ : 0.4f;

						const float static_friction =
							HandyItems::Math::MathF::sqrt(
								staticA * staticB
							);

						const float dynamic_friction =
							HandyItems::Math::MathF::sqrt(
								dynamicA * dynamicB
							);

						TransformItem::Vector3 friction_impulse{};

						// 静止摩擦 or 動摩擦
						if (HandyItems::Math::MathF::abs(jt)
							<= impulse_magnitude * static_friction)
						{
							friction_impulse = tangent * jt;
						}
						else
						{
							const float magnitude =
								impulse_magnitude * dynamic_friction;

							friction_impulse =
								tangent * -magnitude;
						}

						if (info.a_physics)
						{
							info.a_physics->add_impulse(
								-friction_impulse
							);
						}

						if (info.b_physics)
						{
							info.b_physics->add_impulse(
								friction_impulse
							);
						}
					}
				}

				if (info.a_physics)
				{
					info.a_physics->resolve_position(-info.info.normal_, c * invA);
				}
				if (info.b_physics)
				{
					info.b_physics->resolve_position(info.info.normal_, c * invB);
				}
			}

			infos_.clear();

		}

		void shutdown_system() override
		{

			if (entity_ && is_init)
			{
				if (entity_->has_entitys())
				{
					entity_->remove_component_to_all<PhysicsComponent>();
				}
			}
			is_init = false;
		}

		template<typename Component>
		std::unique_ptr<Component> create_component(
			Entity* entity
		)
		{
			if constexpr (std::is_same_v<Component, PhysicsComponent>)
			{
				auto* transform = entity->get_component<TransformComponent>();
				if (!transform)
				{
					return nullptr;
				}
				return physics_components.create_component(transform);
			}
			else
			{
				return nullptr;
			}
		}

		void unlink_component(ComponentUniqueID id)
		{
			physics_components.unlink_component(id);
		}

		void add_collision_info(const CollisionInfo& info)
		{
			if (
				info.self_->is_triger ||
				info.other_->is_triger
				)
			{
				return;
			}

			auto* entityA = info.self_->get_entity();
			auto* entityB = info.other_->get_entity();

			if (!entityA || !entityB)
			{
				return;
			}

			auto* physicsA = entityA->get_component<PhysicsComponent>();

			auto* physicsB = entityB->get_component<PhysicsComponent>();

			if (!physicsA && !physicsB)
			{
				return;
			}

			infos_.push_back({
				physicsA,
				physicsB,
				info
				});
		}

	private:

		EntityManager* entity_{};
		DebugSystem* debug_{};
		ClockSystem* clock_{};
		RendererSystem* renderer_{};

		ComponentManager<PhysicsComponent> physics_components{};
		std::vector<CollisionPhysicsInfo> infos_{};
	};

	template<>
	struct ComponentTraits<PhysicsComponent>
	{
		using System = PhysicsSystem;
	};
}