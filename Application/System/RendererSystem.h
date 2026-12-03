#pragma once

#include"System.h"
#include"DebugSystem.h"
#include"WindowsSystem.h"
#include"../Component/ComponentManager.h"
#include"RendererPipeline/IRendererPipeline.h"
#include"../Component/RendererComponent/MeshComponent.h"
#include"../Component/RendererComponent/CameraComponent.h"
#include"../Component/RendererComponent/TransformComponent.h"

/// <summary>
/// DirectX名前空間
/// </summary>
namespace DirectX {

	/* ========== 前方宣言 ========== */

	struct CoreContext;
	struct ContainerContext;

}

namespace App
{
	class RendererComponent final : public IComponent
	{
	public:

		explicit RendererComponent(
			const ComponentUniqueID& id,
			RemoveFunc func,
			Entity* entity
		) :
			entity_{ entity },
			IComponent{ id,func }
		{}

		Entity* get_target_entity() const noexcept
		{
			return entity_;
		}

	private:
		Entity* entity_{};

	};

	class RendererSystem final : public ISystem
	{
	public:
		using CreateResourceFunc = std::function<void(
			DirectX::CoreContext*,
			DirectX::ContainerContext*,
			DebugSystem*
			)>;

		RendererSystem();
		~RendererSystem();

		template<typename pipeline>
		void add_pipeline()
		{
			pipelines_.push_back(
				std::make_unique<pipeline>()
			);
		}

		bool init_system(SystemManager& manager) override;

		void update_system() override;

		void shutdown_system() override;

		template<typename Component,typename... Args>
		std::unique_ptr<Component> create_component(
			Args&&... args
		)
		{
			if constexpr (std::is_same_v<Component, RendererComponent>)
			{
				auto component = target_components.create_component(std::forward<Args>(args)...);
				target_chasu = get_target_entitys();
				return component;
			}
			else if constexpr (std::is_same_v<Component, TransformComponent>)
			{
				auto transform = std::make_unique<TransformItem>();
				if (!transform->create_transform_item(
					core_context.get(),
					container_context.get()
				))
				{
					return nullptr;
				}

				auto component = transform_components.create_component(transform.get());
				if (component)
				{
					transforms_.emplace(
						component->get_unique_id(),
						std::move(transform)
					);
				}

				return component;
			}
			else if constexpr (std::is_same_v<Component, MeshComponent>)
			{
				return create_mesh_component(std::forward<Args>(args)...);
			}
			else if constexpr (std::is_same_v<Component, CameraComponent>)
			{
				return create_camera_component(std::forward<Args>(args)...);
			}
			else
			{
				return nullptr;
			}
		}
		void add_resource_func(
			const CreateResourceFunc& func
		)
		{
			create_resource_func.push_back(func);
		}

		void set_main_camera(CameraComponent::Camera* camera)
		{
			main_camera = camera;
		}

	private:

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
		}

		std::unique_ptr<MeshComponent> create_mesh_component(const std::string& mesh_name);

		std::unique_ptr<CameraComponent> create_camera_component(const std::string& camera_name);

		std::vector<Entity*> get_target_entitys()
		{
			std::vector<Entity*> vec{};

			for (auto& component : target_components.get_components())
			{
				vec.push_back(component->get_target_entity());
			}
			return vec;
		}

		EntityManager* entity_{};
		WindowsSystem* main_window{};
		DebugSystem* debug_{};

		CameraComponent::Camera* main_camera{};

		std::unique_ptr<DirectX::ContainerContext> container_context{};
		std::unique_ptr<DirectX::CoreContext> core_context{};

		std::vector<std::unique_ptr<IRendererPipeline>> pipelines_{};

		std::vector<Entity*> target_chasu{};
		ComponentManager<RendererComponent> target_components{ 
			[this](const ComponentUniqueID& id)
			{
				unlink_component<RendererComponent>(id);
			}
		};

		std::unordered_map<ComponentUniqueID, std::unique_ptr<TransformItem>> transforms_{};
		ComponentManager<TransformComponent> transform_components{
			[this](const ComponentUniqueID& id)
			{
				unlink_component<TransformComponent>(id);
			}
		};

		ComponentManager<MeshComponent> mesh_components{};

		ComponentManager<CameraComponent> camera_components{};

		std::vector<CreateResourceFunc> create_resource_func{};
	};

	template<>
	struct ComponentTraits<TransformComponent>
	{
		using System = RendererSystem;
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
}