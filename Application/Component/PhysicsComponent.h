#pragma once

#include"RendererComponent/TransformComponent.h"
#include"../System/ClockSystem.h"

namespace App
{
	class PhysicsComponent final : public IComponent
	{
	public:
		using Vector3 = HandyItems::Math::Float3;
		using Transform = HandyItems::Math::Transform;
		using Quaternion = HandyItems::Math::Quaternion;

		explicit PhysicsComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformComponent* component
		) :
			component_{ component },
			IComponent{ id,func }
		{}

		void update(const ClockSystem::Milliseconds& delta_)
		{
			if (is_kinematic_)
			{
				return;
			}

			const auto delta_time = ClockSystem::cast_Milliseconds(delta_);

			if (use_gravity)
			{
				force_.y_ -= gravity_ * mass_;
			}

			linear_velocity += force_ * inverse_mass() * delta_time;
			angular_velocity += torque_ * inverse_mass() * delta_time;

			auto drag = HandyItems::Math::MathF::max_value(0.0f, 1.0f - drag_ * delta_time);

			linear_velocity *= drag;
			angular_velocity*= drag;

			const auto angular_speed = angular_velocity.length();

			auto& transform = component_->get_transform();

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
			if (is_kinematic_)
			{
				return;
			}

			force_ += force;
		}

		void add_impulse(const Vector3& impulse)
		{
			if (is_kinematic_)
			{
				return;
			}

			linear_velocity += impulse * inverse_mass();
		}

		void add_torque(const Vector3& torque)
		{
			if (is_kinematic_)
			{
				return;
			}
			torque_ += torque;
		}

		void add_angular_impulse(const Vector3& impulse)
		{
			if (is_kinematic_)
			{
				return;
			}

			angular_velocity += impulse * inverse_mass();
		}

		void add_force_at_position(
			const Vector3& force,
			const Vector3& position
		)
		{
			if (is_kinematic_)
			{
				return;
			}

			force_ += force;

			const auto& transform = component_->get_transform();

			const auto center = transform.translation_;

			const auto r = position - center;

			torque_ += HandyItems::Math::MathF::cross(r, force);

		}

		bool use_gravity = true;
		bool is_kinematic_ = false;

		float mass_ = 1.0f;
		Vector3 inertia_ = { 1.0f,1.0f,1.0f };

		float drag_ = 0.01f;

		float restitution_{};
		float friction_{};

	private:

		TransformComponent* component_{};

		Vector3 linear_velocity{};
		Vector3 angular_velocity{};

		Vector3 force_{};
		Vector3 torque_{};

		static constexpr float gravity_ = 9.8f;

		float inverse_mass() const 
		{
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

	};
}