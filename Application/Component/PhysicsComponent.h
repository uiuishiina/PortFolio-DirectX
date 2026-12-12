#pragma once

#include"../System/TransformSystem.h"
#include"../System/ClockSystem.h"

namespace App
{
	class PhysicsComponent final : public IComponent
	{
	public:
		using Vector3 = TransformComponent::Vector3;
		using Transform = TransformComponent::Transform;
		using Quaternion = TransformComponent::Quaternion;

		explicit PhysicsComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			WeakPtr<TransformComponent> component
		) :
			component_{ component },
			IComponent{ id,func }
		{}

		void update(const ClockSystem::Milliseconds& delta_)
		{
			auto transform_component = component_.lock();
			if (!transform_component)
			{
				set_active(false);
				return;
			}
			if (is_kinematic_ || !get_active())
			{
				return;
			}

			const auto delta_time = ClockSystem::cast_Milliseconds(delta_);

			if (use_gravity)
			{
				force_.y_ -= gravity_ * mass_;
			}

			linear_velocity += force_ * inverse_mass() * delta_time;
			angular_velocity += torque_ * inverse_inertia() * delta_time;

			auto drag = HandyItems::Math::MathF::max_value(0.0f, 1.0f - drag_ * delta_time);

			linear_velocity *= drag;
			angular_velocity*= drag;

			const auto angular_speed = angular_velocity.length();

			auto& transform = transform_component->get_transform();

			if (!HandyItems::Math::MathF::approximately(angular_speed, 0.0f, 0.001f))
			{
				const Vector3 axis = angular_velocity / angular_speed;

				const float angle = angular_speed * delta_time;

				const Quaternion rotation = HandyItems::Math::MathF::from_axis_angle(axis, angle);

				transform.rotate_world(
					rotation
				);
			}

			transform.translate_world(
				linear_velocity * delta_time
			);

			force_ = {};
			torque_ = {};
		}

		void add_force(const Vector3& force)
		{
			if (is_kinematic_ || !get_active())
			{
				return;
			}

			force_ += force;
		}

		void add_impulse(const Vector3& impulse)
		{
			if (is_kinematic_ || !get_active())
			{
				return;
			}

			linear_velocity += impulse * inverse_mass();
		}

		void add_torque(const Vector3& torque)
		{
			if (is_kinematic_ || !get_active())
			{
				return;
			}
			torque_ += torque;
		}

		void add_angular_impulse(const Vector3& impulse)
		{
			if (is_kinematic_ || !get_active())
			{
				return;
			}

			angular_velocity += impulse * inverse_inertia();
		}

		void add_force_at_position(
			const Vector3& force,
			const Vector3& position
		)
		{
			if (is_kinematic_ || !get_active())
			{
				return;
			}

			force_ += force;
			
			auto transform_component = component_.lock();
			if (!transform_component)
			{
				return;
			}
			const auto& transform = transform_component->get_transform();

			const auto center = transform.translation_;

			const auto r = position - center;

			torque_ += HandyItems::Math::MathF::cross(r, force);

		}

		void resolve_position(
			const Vector3& normal,
			float penetration
		)
		{
			if (is_kinematic_ || !get_active())
			{
				return;
			}

			auto transform_component = component_.lock();
			if (!transform_component)
			{
				return;
			}
			transform_component->get_transform().translate_world(
				normal * penetration
			);
		}

		float inverse_mass() const 
		{
			if (is_kinematic_ || !get_active())
			{
				return 0;
			}
			return mass_ > 0.0f ? 1.0f / mass_ : 0.0f;
		}

		Vector3 inverse_inertia() const
		{
			return {
				inertia_.x_ > 0.0f ? 1.0f / inertia_.x_ : 0.0f,
				inertia_.y_ > 0.0f ? 1.0f / inertia_.y_ : 0.0f,
				inertia_.z_ > 0.0f ? 1.0f / inertia_.z_ : 0.0f
			};
		}

		void set_linear_velocity(const Vector3& vec)
		{
			linear_velocity = vec;
		}

		void set_angular_velocity(const Vector3& vec)
		{
			angular_velocity = vec;
		}

		Vector3 get_linear_velocity() const noexcept
		{
			return linear_velocity;
		}
		Vector3 get_angular_velocity() const noexcept
		{
			return angular_velocity;
		}

		bool use_gravity = true;
		bool is_kinematic_ = false;

		float mass_ = 1.0f;
		Vector3 inertia_ = { 1.0f,1.0f,1.0f };

		float drag_ = 0.01f;

		float restitution_{};
		float friction_{};

	private:

		WeakPtr<TransformComponent> component_{};

		Vector3 linear_velocity{};
		Vector3 angular_velocity{};

		Vector3 force_{};
		Vector3 torque_{};

		static constexpr float gravity_ = 9.8f;

	};
}