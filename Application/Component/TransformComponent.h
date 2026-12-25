#pragma once

#include"Component.h"
#include"Math/BaseStruct/Transform.h"
#include"Math/BaseStruct/UFloat.h"

namespace App
{

	class TransformComponent final : public IComponent
	{
	public:
		using Transform = HandyItems::Math::Transform;
		using Vector3 = HandyItems::Math::Float3;
		using Quaternion = HandyItems::Math::Quaternion;
		using Matrix = HandyItems::Math::Matrix;

		explicit TransformComponent(
			const ComponentUniqueID& id,
			RemoveFunc func
		) :
			IComponent{ id,func }
		{};

		Transform& get_transform() noexcept
		{
			return transform_;
		}

		const Transform& get_transform() const noexcept
		{
			return transform_;
		}

	private:

		using IComponent::get_active;
		using IComponent::set_active;

		Transform transform_;
	};

	struct RectVector2
	{
		int x_{};
		int y_{};

		bool operator == (const RectVector2& other) const = default;

		RectVector2 operator - () const {

			return {
				-x_,
				-y_
			};
		}

		[[nodiscard]] RectVector2 operator + (
			const RectVector2& right
			) const {

			return {
				x_ + right.x_,
				y_ + right.y_
			};
		}
		[[nodiscard]] RectVector2 operator - (
			const RectVector2& right
			) const {

			return {
				x_ - right.x_,
				y_ - right.y_
			};
		}

		[[nodiscard]] RectVector2 operator * (
			const RectVector2& right
			) const {

			return {
				x_ * right.x_,
				y_ * right.y_
			};
		}

		[[nodiscard]] HandyItems::Math::Float2 operator + (
			const HandyItems::Math::Float2& right
			) const {

			return {
				(float)x_ + right.x_,
				(float)y_ + right.y_
			};
		}
		[[nodiscard]] HandyItems::Math::Float2 operator - (
			const HandyItems::Math::Float2& right
			) const {

			return {
				(float)x_ - right.x_,
				(float)y_ - right.y_
			};
		}
	};

	struct RectTransform
	{
		using UFloat = HandyItems::Math::UFloat;
		using Vector2 = HandyItems::Math::Float2;

		RectVector2 position_{};
		RectVector2 size_{};
		RectVector2 pivot_{};
		float rotation_{};

		UFloat z_order{};

		bool operator == (const RectTransform& other) const = default;

	};

	class RectTransformComponent final : public IComponent
	{
	public:

		explicit RectTransformComponent(
			const ComponentUniqueID& id,
			RemoveFunc func
		) :
			IComponent{ id,func }
		{};

		RectTransform& get_transform() noexcept
		{
			return transform_;
		}

		const RectTransform& get_transform() const noexcept
		{
			return transform_;
		}

	private:

		using IComponent::get_active;
		using IComponent::set_active;

		RectTransform transform_{};

	};
}