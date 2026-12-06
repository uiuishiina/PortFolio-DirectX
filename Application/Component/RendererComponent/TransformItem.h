#pragma once

#include"../../System/TransformSystem.h"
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

	class ITransformItem
	{
	public:

		virtual ~ITransformItem() = default;

		virtual void update_buffer() = 0;

	protected:

		uint32_t index_size{};
		uint32_t dirty_size{};

	};

	class TransformItem : public ITransformItem
	{
	public:
		using transform_buffer = DirectX::ClassModule::DescriptorGroup::ConstantBufferGroup<TransformComponent::Matrix>;

		TransformItem(
			TransformComponent* component
		);

		~TransformItem();

		bool create_item(
			DirectX::CoreContext*,
			DirectX::ContainerContext*
		);

		transform_buffer* get_buffer() const noexcept
		{
			return buffer_.get();
		}

		void update_buffer() override;

	private:

		TransformComponent* component_{};
		std::unique_ptr<transform_buffer> buffer_{};

		TransformComponent::Transform previous_transform{};

	};

	class RectTransformItem : public ITransformItem
	{
	public:
		using rect_buffer = DirectX::ClassModule::DescriptorGroup::ConstantBufferGroup<RectTransform>;

		RectTransformItem(
			RectTransformComponent* component
		);

		~RectTransformItem();

		bool create_item(
			DirectX::CoreContext*,
			DirectX::ContainerContext*
		);

		rect_buffer* get_buffer() const noexcept
		{
			return buffer_.get();
		}

		void update_buffer() override;

	private:

		RectTransformComponent* component_{};
		std::unique_ptr<rect_buffer> buffer_{};

		RectTransform previous_transform{};
	};

}