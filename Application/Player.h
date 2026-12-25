#pragma once
#include"System/Entity.h"
#include"System/InputSystem.h"
#include"System/RendererSystem.h"
#include"System/PhysicsSystem.h"
#include"System/ColliderSystem.h"

namespace App
{
	class Player final : public Entity
	{
		using Vector3 = HandyItems::Math::Float3;
	public:
		using Entity::Entity;

		void start() override
		{
			if (
				auto* p = get_component<InputComponent>();
				p
				)
			{
				input_ = p;
			}
			if (
				auto* p = get_component<TransformComponent>();
				p
				)
			{
				transform_ = p;
			}
			if (
				auto* p = get_component<PhysicsComponent>();
				p
				)
			{
				physics_ = p;
				physics_->mass_ = 3.0f;
			}
			if (
				auto* p = get_component<SphereCollider>();
				p
				)
			{
				collider_ = p;
				collider_->on_collition_enter = [&](const CollisionInfo& info) {

					if (info.other_->get_entity()->get_name() == "Floar")
					{
						is_jump = false;
					}
				};

				collider_->on_trigger_enter = [&](const CollisionInfo& info) {

					if (info.other_->get_entity()->get_name() == "Floar")
					{
						//if (transform_)
						//{
						//	transform_->get_transform().translation_ = {
						//		0,5,0
						//	};
						//}
						//if (physics_)
						//{
						//	physics_->set_linear_velocity({
						//		0,0,0
						//	});
						//}


					}
				};
			}
		}

		void update() override
		{
			if (!transform_)
			{
				return;
			}
			if (input_)
			{
				Vector3 move{};

				if (input_->get_action_state(
					InputAction::MoveRight
				) == ActionState::Hold)
				{
					move.x_ = speed_;
				}
				else if (input_->get_action_state(
					InputAction::MoveLeft
				) == ActionState::Hold)
				{
					move.x_ = -speed_;
				}

				if (input_->get_action_state(
					InputAction::MoveUp
				) == ActionState::Hold)
				{
					move.z_ = speed_;
				}
				else if (input_->get_action_state(
					InputAction::MoveDown
				) == ActionState::Hold)
				{
					move.z_ = -speed_;
				}
				
				if (input_->get_action_state(
					InputAction::keyP
				) == ActionState::Hold)
				{
					transform_->get_transform().rotate_local(
						{ 0,0.01f,0,1 }
					);
				}

				transform_->get_transform().translate_world(
					move
				);

				if (input_->get_action_state(
					InputAction::Jump
				) == ActionState::Down)
				{
					if(physics_ && !is_jump)
					{
						physics_->add_impulse({ 0,14.0f,0 });
						is_jump = true;
					}
				}


				if (input_->get_action_state(
					InputAction::keyO
				) == ActionState::Down)
				{
					if (collider_)
					{
						collider_->is_triger = !collider_->is_triger;
					}
				}

			}
		}

		void ondestroy() override
		{

		}

	private:

		bool is_jump = false;
		float speed_ = 0.05f;

		InputComponent*		input_{};
		TransformComponent* transform_{};
		PhysicsComponent*	physics_{};
		IColliderConponent*	collider_{};

	};
}