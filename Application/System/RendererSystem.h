#pragma once

#include"System.h"
#include"DebugSystem.h"
#include"WindowsSystem.h"
#include"ThreadSystem.h"
#include"../Component/ComponentManager.h"
#include"RendererPipeline/IRendererPipeline.h"
#include"../Component/RendererComponent/MeshComponent.h"
#include"../Component/RendererComponent/CameraComponent.h"
#include"../Component/RendererComponent/TransformItem.h"
#include"../Component/RendererComponent/LightComponent.h"
#include"../Component/RendererComponent/LightAffectedComponent.h"

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/* ========== 前方宣言 ========== */

	struct CoreContext;
	struct ContainerContext;

	namespace ClassModule
	{
		class StaticTextureResource;
	}
}

namespace App
{

	enum PipelineFlag
	{
		None,
		UI,
		UnLit,
		Lit
	};

	struct RendererData final
	{
		using Float4 = HandyItems::Math::Float4;

		Float4 color_ = { 1,1,1,1 };

	};

	struct TextureData
	{
		DirectX::ClassModule::StaticTextureResource* color_texture{};
	};

	class RendererComponent final : public IComponent
	{
	public:
		using RendererBuffer = DirectX::ClassModule::DescriptorGroup::ConstantBufferGroup<RendererData>;

		explicit RendererComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			Entity* entity,
			ITransformItem* item,
			RendererBuffer* data,
			PipelineFlag flag = {}
		) :
			entity_{ entity },
			item_{ item },
			buffer_{ data },
			flag_{ flag },
			IComponent{ id,func }
		{}

		Entity* get_target_entity() const noexcept
		{
			return entity_;
		}

		ITransformItem* get_transform_item() const noexcept
		{
			return item_;
		}

		RendererBuffer* get_buffer() const noexcept
		{
			return buffer_;
		}

		RendererData& get_renderer_data()
		{
			return renderer_data;
		}

		const RendererData& get_renderer_data() const
		{
			return renderer_data;
		}

		TextureData& get_texture_data()
		{
			return texture_data;
		}

		const TextureData& get_texture_data() const
		{
			return texture_data;
		}

		void set_flag(PipelineFlag flag)
		{
			flag_ = flag;
		}

		PipelineFlag get_flag()const
		{
			return flag_;
		}

		void update();



	private:

		PipelineFlag flag_{};
		RendererData renderer_data{};
		TextureData texture_data{};

		Entity* entity_{};
		ITransformItem* item_{};
		RendererBuffer* buffer_{};
	};
	
	/*
		DirectXをラッパして描画、および描画リソースを作成する
	*/

	class RendererSystem final : public ISystem
	{
	public:
		using CreateResourceFunc = std::function<void(
			DirectX::CoreContext*,
			DirectX::ContainerContext*,
			DebugSystem*
			)>;

		using CreateResourceCallBackFunc = std::function<void()>;

		RendererSystem();
		~RendererSystem();

		template<typename pipeline,typename... Args>
		void add_pipeline(
			Args&&... args
		)
		{
			pipelines_.push_back(
				std::make_unique<pipeline>(std::forward<Args>(args)...)
			);
		}

		bool init_system(SystemManager& manager) override;

		void update_system() override;

		void shutdown_system() override;

		template<typename Component,typename... Args>
		SharedPtr<Component> create_component(
			Args&&... args
		)
		{
			if constexpr (std::is_same_v<Component, RendererComponent>)
			{
				return create_renderer_component(std::forward<Args>(args)...);
			}
			else if constexpr (std::is_same_v<Component, MeshComponent>)
			{
				return create_mesh_component(std::forward<Args>(args)...);
			}
			else if constexpr (std::is_same_v<Component, CameraComponent>)
			{
				return create_camera_component(std::forward<Args>(args)...);
			}
			else if constexpr (std::is_same_v<Component, LightComponent>)
			{
				return create_light_component();
			}
			else if constexpr (std::is_same_v<Component, LightAffectedComponent>)
			{
				return affected_components.create_component(std::forward<Args>(args)...);
			}
			else
			{
				return nullptr;
			}
		}

		void add_resource_func(
			const CreateResourceFunc& func,
			const CreateResourceCallBackFunc& callback = {}
		)
		{
			create_resource_func.push_back(func);
			if (callback)
			{
				callback_func.push_back(callback);
			}
		}

		void set_main_camera(CameraComponent::Camera* camera)
		{
			main_camera = camera;
		}

	private:

		template<typename... Args>
		SharedPtr<RendererComponent> create_renderer_component(
			Entity* entity,
			Args&&... args
		)
		{
			if (
				auto* transform = entity->get_component<TransformComponent>();
				transform
				)
			{
				auto item = std::make_unique<TransformItem>(transform);
				if (!item->create_item(
					core_context.get(),
					container_context.get()
				))
				{
					return nullptr;
				}

				auto data = create_data();
				if (!data)
				{
					return nullptr;
				}

				auto* pItem = item.get();
				auto* pData = data.get();

				auto component = target_components.create_component(
					entity,
					pItem,
					pData,
					std::forward<Args>(args)...

				);
				if (component)
				{
					transforms_.emplace(
						component->get_unique_id(),
						std::move(item)
					);
					datas_.emplace(
						component->get_unique_id(),
						std::move(data)
					);
				}

				target_chasu = get_target_entitys();
				return component;
			}
			else if (
				auto* rect = entity->get_component<RectTransformComponent>();
				rect
				)
			{
				auto item = std::make_unique<RectTransformItem>(rect);
				if (!item->create_item(
					core_context.get(),
					container_context.get()
				))
				{
					return nullptr;
				}

				auto data = create_data();
				if (!data)
				{
					return nullptr;
				}

				auto* pItem = item.get();
				auto* pData = data.get();

				auto component = target_components.create_component(
					entity,
					pItem,
					pData,
					std::forward<Args>(args)...
				);
				if (component)
				{
					transforms_.emplace(
						component->get_unique_id(),
						std::move(item)
					);
					datas_.emplace(
						component->get_unique_id(),
						std::move(data)
					);
				}

				target_chasu = get_target_entitys();
				return component;
			}
			else
			{
				return nullptr;
			}
		}


		template<typename Component>
		void unlink_component(ComponentUniqueID id)
		{
			if constexpr (std::is_same_v<Component, RendererComponent>)
			{
				target_chasu = get_target_entitys();
			}
			else if constexpr (std::is_same_v<Component, TransformComponent>)
			{
				if (transforms_.contains(id))
				{
					transforms_.erase(id);
				}
			}
			else if constexpr (std::is_same_v<Component, MeshComponent>)
			{
				
			}
			else if constexpr (std::is_same_v<Component, CameraComponent>)
			{
				
			}
			else if constexpr (std::is_same_v<Component, LightComponent>)
			{
				
			}
			else if constexpr (std::is_same_v<Component, LightAffectedComponent>)
			{
				
			}
		}

		SharedPtr<MeshComponent> create_mesh_component(const std::string& mesh_name);
		SharedPtr<CameraComponent> create_camera_component(const std::string& camera_name);
		SharedPtr<LightComponent> create_light_component();

		std::vector<Entity*> get_target_entitys()
		{
			std::vector<Entity*> vec{};

			for (auto& component : target_components.get_components())
			{
				vec.push_back(component->get_target_entity());
			}
			return vec;
		}

		std::unique_ptr<RendererComponent::RendererBuffer> create_data();

		EntityManager* entity_{};
		WindowsSystem* main_window{};
		DebugSystem* debug_{};
		ThreadSystem* thread_{};

		CameraComponent::Camera* main_camera{};

		std::unique_ptr<DirectX::ContainerContext> container_context{};
		std::unique_ptr<DirectX::CoreContext> core_context{};

		std::vector<std::unique_ptr<IRendererPipeline>> pipelines_{};

		std::vector<Entity*> target_chasu{};
		ComponentManager<RendererComponent> target_components{ 
			[this](const ComponentUniqueID& id)
			{
				unlink_component<RendererComponent>(id);
				if (transforms_.contains(id))
				{
					transforms_.erase(id);
				}
				if (datas_.contains(id))
				{
					datas_.erase(id);
				}
			}
		};

		std::unordered_map<ComponentUniqueID, std::unique_ptr<ITransformItem>> transforms_{};
		std::unordered_map<ComponentUniqueID, std::unique_ptr<RendererComponent::RendererBuffer>> datas_{};
		
		ComponentManager<MeshComponent> mesh_components{};
		ComponentManager<CameraComponent> camera_components{};
		ComponentManager<LightComponent> light_components{};
		ComponentManager<LightAffectedComponent> affected_components{};

		std::vector<CreateResourceFunc> create_resource_func{};
		std::vector<CreateResourceCallBackFunc> callback_func{};

	};

	template<>
	struct ComponentTraits<RendererComponent>
	{
		using System = RendererSystem;
	};

	template<>
	struct ComponentTraits<MeshComponent>
	{
		using System = RendererSystem;
	};

	template<>
	struct ComponentTraits<CameraComponent>
	{
		using System = RendererSystem;
	};

	template<>
	struct ComponentTraits<LightComponent>
	{
		using System = RendererSystem;
	};

	template<>
	struct ComponentTraits<LightAffectedComponent>
	{
		using System = RendererSystem;
	};
}