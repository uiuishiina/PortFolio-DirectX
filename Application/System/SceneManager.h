#pragma once
#include"System.h"
#include"DebugSystem.h"
#include"InputSystem.h"
#include"WindowsSystem.h"
#include"ColliderSystem.h"
#include"PhysicsSystem.h"
#include"RendererSystem.h"

#include<unordered_set>

namespace App
{
	using SceneID = std::uint64_t;

	/*
		GameのベースとなるScene
	*/

	class IScene
	{
	public:
		using SceneName = std::string;

		explicit IScene(
			const SceneName& name
		)
			:scene_name{ name }
		{}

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
			for (auto& id : erase_objects)
			{
				entity->delete_entity(id);
			}
		}

		SceneName get_scene_name() const
		{
			return scene_name;
		}

		void add_erase_entity(const EntityID& id)
		{
			erase_objects.emplace(id);
		}

		void add_erase_entity(Entity* entity)
		{
			if (!entity)
			{
				return;
			}
			const auto id = entity->get_id();

			add_erase_entity(id);
		}

		void remove_erase_entity(const EntityID& id)
		{
			erase_objects.erase(id);
		}

		void remove_erase_entity(Entity* entity)
		{
			if (!entity)
			{
				return;
			}
			const auto id = entity->get_id();

			remove_erase_entity(id);
		}

	protected:

		virtual bool init_resource(SystemManager* system, EntityManager* entity) = 0;
		virtual bool init_entity(SystemManager* system, EntityManager* entity) = 0;

		SceneName scene_name{};

		std::unordered_set<EntityID> erase_objects{};
	};

	/*
		Sceneを管理するManager
	*/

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

		void add_dont_destroy(const EntityID& id)
		{
			dont_destroys.emplace(id);
			if (now_scene)
			{
				now_scene->remove_erase_entity(id);
			}
		}

		void add_dont_destroy(Entity* entity)
		{
			if (!entity)
			{
				return;
			}

			const auto id = entity->get_id();
			add_dont_destroy(id);
		}

		void add_dont_destroy(const EntityName& name)
		{
			if (
				auto* entity = entity_->get_entity(name);
				entity
				)
			{
				add_dont_destroy(entity);
			}
		}

		void remove_dont_destroy(const EntityID& id)
		{
			dont_destroys.erase(id);
			if (now_scene)
			{
				now_scene->add_erase_entity(id);
			}
		}

		void remove_dont_destroy(Entity* entity)
		{
			if (!entity)
			{
				return;
			}

			const auto id = entity->get_id();
			remove_dont_destroy(id);
		}

		void remove_dont_destroy(const EntityName& name)
		{
			if (
				auto* entity = entity_->get_entity(name);
				entity
				)
			{
				remove_dont_destroy(entity);
			}
		}

	private:

		SystemManager* manager_{};
		EntityManager* entity_{};

		std::function<void()> load_scene_func{};

		IScene* now_scene{};

		SceneID next_id{};

		std::unordered_map<SceneID, std::unique_ptr<IScene>> scenes_{};
		std::unordered_map<IScene::SceneName, SceneID> scene_names{};

		std::unordered_set<EntityID> dont_destroys{};

	};

}