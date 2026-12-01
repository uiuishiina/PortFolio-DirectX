#pragma once

#include"../Component.h"
#include"Math/BaseStruct/Transform.h"
#include<memory>

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/* ========== 前方宣言 ========== */

	struct CoreContext;
	struct ContainerContext;

	namespace ClassModule
	{
		namespace DescriptorGroup
		{
			template<typename T>
			class ConstantBufferGroup;
		}
	}
}

namespace App
{

	class TransformItem
	{
	public:
		using Transform = HandyItems::Math::Transform;
		using Vector3 = HandyItems::Math::Float3;
		using Quaternion = HandyItems::Math::Quaternion;
		using transform_buffer = DirectX::ClassModule::DescriptorGroup::ConstantBufferGroup<HandyItems::Math::Matrix>;

		TransformItem();
		~TransformItem();

		bool create_transform_item(
			DirectX::CoreContext*,
			DirectX::ContainerContext*
		);

		Transform& get_transform() noexcept
		{
			return transform_;
		}

		transform_buffer* get_buffer() const noexcept;

		void update_buffer();

	private:

		Transform transform_{};
		Transform previous_transform{};
		std::unique_ptr<transform_buffer> buffer_;

		uint32_t index_size{};
		uint32_t dirty_size{};
	};

	class TransformComponent final : public IComponent
	{
	public:

		explicit TransformComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			TransformItem* transform
		) :
			transform_{ transform },
			IComponent{ id,func }
		{};

		TransformItem::Transform& get_transform() noexcept
		{
			return transform_->get_transform();
		}

		TransformItem::Transform& operator -> () noexcept
		{
			return transform_->get_transform();
		}

		TransformItem* get_transform_item() noexcept
		{
			return transform_;
		}

	private:

		using IComponent::get_active;
		using IComponent::set_active;

		TransformItem* transform_;
	};
}