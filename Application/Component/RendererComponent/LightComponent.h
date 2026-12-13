
#pragma once

#include"../Component.h"
#include"../TransformComponent.h"
#include"Math/BaseStruct/Float4.h"

#include<memory>

/// <summary>
/// DirectXñºëOãÛä‘
/// </summary>
namespace DirectX {

	/* ========== ëOï˚êÈåæ ========== */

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
	struct DirectionalLight
	{
		using Vector3 = TransformComponent::Vector3;
		using Vector4 = HandyItems::Math::Float4;

		Vector3 light_vec{};
		Vector4 light_color{};
	};

	class LightComponent final : public IComponent
	{
	public:
		
		using light_buffer = DirectX::ClassModule::DescriptorGroup::ConstantBufferGroup<DirectionalLight>;

		explicit LightComponent(
			const ComponentUniqueID& id,
			RemoveFunc func
		);

		bool create_buffer(
			DirectX::CoreContext*,
			DirectX::ContainerContext*
		);

		light_buffer* get_buffer() const noexcept
		{
			return buffer_.get();
		}

		DirectionalLight& get_data()
		{
			return data_;
		}

		const DirectionalLight& get_data() const
		{
			return data_;
		}

		void update_buffer();

	private:

		DirectionalLight data_{};

		std::unique_ptr<light_buffer> buffer_{};

	};
}