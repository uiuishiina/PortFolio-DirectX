#pragma once
#include"System.h"
#include"DebugSystem.h"
#include"InputSystem.h"
#include"WindowsSystem.h"
#include"ColliderSystem.h"
#include"PhysicsSystem.h"
#include"RendererSystem.h"

namespace App
{
	using SceneID = std::uint64_t;

	class IScene
	{
	public:
		using SceneName = std::string;

		explicit IScene(
			const SceneName& name
		)
			:scene_name{ name }
		{
		}

		virtual ~IScene() = default;

		virtual void create_resource(SystemManager* system) {};

		virtual bool init_scene(SystemManager* system, EntityManager* entity)
		{
			if (!init_resource(system, entity))
			{
				return false;
			}

			if (!init_entity(system, entity))
			{
				return false;
			}

			return true;
		}

		virtual void delete_scene(EntityManager* entity)
		{
			if (!entity)
			{
				return;
			}
			for (auto& obj : objects_)
			{
				entity->delete_entity(obj->get_id());
			}
		}

		SceneName get_scene_name() const
		{
			return scene_name;
		}

	protected:

		virtual bool init_resource(SystemManager* system, EntityManager* entity) = 0;
		virtual bool init_entity(SystemManager* system, EntityManager* entity) = 0;

		SceneName scene_name{};

		std::vector<Entity*> objects_{};
	};


	class SceneManager final : public ISystem
	{
	public:

		explicit SceneManager()
		{
			name_ = "SceneManager";
		}

		template<typename... Scenes>
		void register_scenes()
		{
			(register_scene<Scenes>(), ...);
		}

		template<typename Scene,typename... Args>
		void register_scene(
			Args&&... args
		)
		{
			auto scene = std::make_unique<Scene>(std::forward<Args>(args)...);

			if (scene->get_scene_name().empty())
			{
				return;
			}

			const auto scene_id = ++next_id;
			const auto name = scene->get_scene_name();

			if (
				auto result = scenes_.try_emplace(
					scene_id,
					std::move(scene)
				);
				result.second
				)
			{
				scene_names.emplace(
					name,
					scene_id
				);
			}
		}

		bool init_system(SystemManager& manager) override
		{
			manager_ = &manager;
			if (!manager_)
			{
				return false;
			}

			auto entity = manager_->get_system<EntityManager>();
			if (!entity)
			{
				return false;
			}

			for (auto& [id, scene] : scenes_)
			{
				scene->create_resource(manager_);
			}

			entity_ = entity;
			is_init = true;

			return true;
		}

		void register_load_scene(const SceneID& id)
		{
			const auto it = scenes_.find(id);
			if (it != scenes_.end())
			{
				if (now_scene)
				{
					now_scene->delete_scene(entity_);
				}

				load_scene_func = [&, it]()
					{
						it->second->init_scene(manager_, entity_);
					};

				now_scene = it->second.get();
			}
		}

		void register_load_scene(const IScene::SceneName& name)
		{
			const auto it = scene_names.find(name);
			if (it != scene_names.end())
			{
				register_load_scene(it->second);
			}
		}

		void update_system() override 
		{
			if (load_scene_func)
			{
				load_scene_func();
				load_scene_func = nullptr;
			}
		}

		void shutdown_system() override
		{
			is_init = false;
		}

	private:

		SystemManager* manager_{};
		EntityManager* entity_{};

		std::function<void()> load_scene_func{};

		IScene* now_scene{};

		SceneID next_id{};

		std::unordered_map<SceneID, std::unique_ptr<IScene>> scenes_{};
		std::unordered_map<IScene::SceneName, SceneID> scene_names{};

	};

}