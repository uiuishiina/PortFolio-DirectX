#pragma once
#include"SystemComfig.h"
#include"Player.h"
#include"System/CreateResourceFunc/CompileShaderFunc.h"
#include"System/CreateResourceFunc/CreateMeshFunc.h"
#include"System/CreateResourceFunc/CreateCameraFunc.h"
#include"System/CreateResourceFunc/CreateTextureFunc.h"

namespace App
{
    struct DefaultVector {
        float pos[3] = {};
    };

    struct NormalVector {
        float pos[3] = {};
        float normal[3] = {};
    };

    CreateMeshFunc::MeshDesc<DefaultVector> CreateSphere(float radius, int slices, int stacks)
    {
        CreateMeshFunc::MeshDesc<DefaultVector> mesh{};

        const float PI = HandyItems::Math::MathF::PI;

        // 頂点生成
        for (int i = 0; i <= stacks; ++i)
        {
            float phi = PI * i / stacks;

            for (int j = 0; j <= slices; ++j)
            {
                float theta = 2.0f * PI * j / slices;

                mesh.vertex_.push_back({
                    radius * sinf(phi) * cosf(theta),
                    radius * cosf(phi),
                    radius * sinf(phi) * sinf(theta)
                    });
            }
        }

        // インデックス生成
        for (int i = 0; i < stacks; ++i)
        {
            for (int j = 0; j < slices; ++j)
            {
                unsigned int a = i * (slices + 1) + j;
                unsigned int b = a + slices + 1;

                mesh.index_.push_back(a);
                mesh.index_.push_back(b);
                mesh.index_.push_back(a + 1);

                mesh.index_.push_back(a + 1);
                mesh.index_.push_back(b);
                mesh.index_.push_back(b + 1);
            }
        }

        return mesh;
    }

	class GameScene : public IScene
	{
	public:

		explicit GameScene()
			:
			IScene{ "GameScene" }
		{
		}

        void create_resource(SystemManager* system) override 
        {
            auto* window = system->get_system<WindowsSystem>();
            auto* renderer = system->get_system<RendererSystem>();

            if (
                !window ||
                !renderer
                )
            {
                return ;
            }

            const auto& [width, height] = window->get_window_size();

            D3D12_VIEWPORT viewport{};
            viewport.TopLeftX = 0;
            viewport.TopLeftY = 0;
            viewport.Width = (float)width;
            viewport.Height = (float)height;
            viewport.MinDepth = 0;
            viewport.MaxDepth = 1;

            D3D12_RECT scissorRect{};
            scissorRect.left = 0;
            scissorRect.top = 0;
            scissorRect.right = (long)width;
            scissorRect.bottom = (long)height;

            renderer->add_resource_func(
                CreateCameraFunc::create_camera_func(
                    "MainCamera",
                    viewport,
                    scissorRect
                )
            );

            renderer->add_resource_func(
                CreateMeshFunc::create_mesh_func(
                    "PlayerMesh",
                    CreateMeshFunc::MeshDesc<DefaultVector>
                {
                    .vertex_ = {
                        {   -1.0f,	-1.0f,	-1.0f },
                        {       0,	 1.0f,	0.0f },
                        {    1.0f,	-1.0f,  -1.0f },
                        {   -1.0f,	-1.0f,	1.0f },
                        {    1.0f,	-1.0f,  1.0f }
                    },
                    .index_ = {
                        0,1,2,
                        3,1,0,
                        4,1,3,
                        2,1,4,
                        2,4,0,
                        0,4,3
                    }
                }
                )
            );
            renderer->add_resource_func(
                CreateMeshFunc::create_mesh_func(
                    "PlayerNormalMesh",
                    CreateMeshFunc::MeshDesc<NormalVector>
                {
                    .vertex_ = {
                    // 底面
                    {{-1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f}},
                    {{ 1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f}},
                    {{ 1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f}},
                    {{-1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f}},

                    // 前面
                    {{-1.0f, -1.0f, -1.0f}, { 0.0f,  0.4472f, -0.8944f}},
                    {{ 0.0f,  1.0f,  0.0f}, { 0.0f,  0.4472f, -0.8944f}},
                    {{ 1.0f, -1.0f, -1.0f}, { 0.0f,  0.4472f, -0.8944f}},

                    // 左面
                    {{-1.0f, -1.0f,  1.0f}, {-0.8944f, 0.4472f, 0.0f}},
                    {{ 0.0f,  1.0f,  0.0f}, {-0.8944f, 0.4472f, 0.0f}},
                    {{-1.0f, -1.0f, -1.0f}, {-0.8944f, 0.4472f, 0.0f}},

                    // 右面
                    {{ 1.0f, -1.0f, -1.0f}, { 0.8944f, 0.4472f, 0.0f}},
                    {{ 0.0f,  1.0f,  0.0f}, { 0.8944f, 0.4472f, 0.0f}},
                    {{ 1.0f, -1.0f,  1.0f}, { 0.8944f, 0.4472f, 0.0f}},

                    // 後面
                    {{ 1.0f, -1.0f,  1.0f}, { 0.0f,  0.4472f, 0.8944f}},
                    {{ 0.0f,  1.0f,  0.0f}, { 0.0f,  0.4472f, 0.8944f}},
                    {{-1.0f, -1.0f,  1.0f}, { 0.0f,  0.4472f, 0.8944f}},
                    },
                    .index_ = {
                        // 底面
                        0, 2, 1,
                        0, 3, 2,

                        // 前面
                        4, 5, 6,

                        // 左面
                        7, 8, 9,

                        // 右面
                        10, 11, 12,

                        // 後面
                        13, 14, 15
                    }
                    }
                )
            );

            renderer->add_resource_func(
                CreateMeshFunc::create_mesh_func(
                    "FloarMesh",
                    CreateMeshFunc::MeshDesc<NormalVector>
            {
                    .vertex_ = {
                    // 正面 (-Z)
                    { {-1.0f, -1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
                    { {-1.0f,  1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
                    { { 1.0f,  1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
                    { { 1.0f, -1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },

                    // 左面 (-X)
                    { {-1.0f, -1.0f, -1.0f}, {-1.0f,  0.0f,  0.0f} },
                    { {-1.0f,  1.0f, -1.0f}, {-1.0f,  0.0f,  0.0f} },
                    { {-1.0f,  1.0f,  1.0f}, {-1.0f,  0.0f,  0.0f} },
                    { {-1.0f, -1.0f,  1.0f}, {-1.0f,  0.0f,  0.0f} },

                    // 後面 (+Z)
                    { { 1.0f, -1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
                    { { 1.0f,  1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
                    { {-1.0f,  1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
                    { {-1.0f, -1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },

                    // 右面 (+X)
                    { { 1.0f, -1.0f, -1.0f}, { 1.0f,  0.0f,  0.0f} },
                    { { 1.0f,  1.0f, -1.0f}, { 1.0f,  0.0f,  0.0f} },
                    { { 1.0f,  1.0f,  1.0f}, { 1.0f,  0.0f,  0.0f} },
                    { { 1.0f, -1.0f,  1.0f}, { 1.0f,  0.0f,  0.0f} },

                    // 上面 (+Y)
                    { {-1.0f,  1.0f, -1.0f}, { 0.0f,  1.0f,  0.0f} },
                    { {-1.0f,  1.0f,  1.0f}, { 0.0f,  1.0f,  0.0f} },
                    { { 1.0f,  1.0f,  1.0f}, { 0.0f,  1.0f,  0.0f} },
                    { { 1.0f,  1.0f, -1.0f}, { 0.0f,  1.0f,  0.0f} },

                    // 下面 (-Y)
                    { { 1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f} },
                    { { 1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f} },
                    { {-1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f} },
                    { {-1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f} },
                },
                .index_ = {
                        0, 1, 2, 0, 2, 3,       // 正面
                        4, 5, 6, 4, 6, 7,       // 左面
                        8, 9, 10, 8, 10, 11,    // 後面
                        12, 13, 14, 12, 14, 15,// 右面
                        16, 17, 18, 16, 18, 19,// 上面
                        20, 21, 22, 20, 22, 23 // 下面
                    }
            }
                )
            );

            renderer->add_resource_func(
                CreateMeshFunc::create_mesh_func(
                    "UISquare",
                    CreateMeshFunc::MeshDesc<DefaultVector>
                {
                    .vertex_ = {
                        {   -1.0f,	-1.0f,	0.0f },
                        {   -1.0f,	 1.0f,	0.0f },
                        {    1.0f,	 1.0f,	0.0f },
                        {    1.0f,	-1.0f,	0.0f }
                    },
                    .index_ = {
                        0,1,2,
                        0,2,3
                    }
                }
                )
            );


            renderer->add_resource_func(
                CreateMeshFunc::create_mesh_func(
                    "SkyMesh",
                    CreateSphere(10, 16, 16)
                )
            );


        };

    protected:

        bool init_resource(SystemManager* system, EntityManager* entity) override
        {
            return true;
        }

        bool init_entity(SystemManager* system, EntityManager* entity) override
        {
            auto* player = entity->create_entity<Player>("Player");
            auto* box = entity->create_entity("Box");
            auto* directionallight = entity->create_entity("Light");
            auto* sky = entity->create_entity("Sky");
            auto* camera = entity->create_entity("Camera");
            auto* floar = entity->create_entity("Floar");
            auto* hpbar = entity->create_ui_entity("HPBar");
            auto* menu = entity->create_ui_entity("Menu");

            if (
                !player ||
                !box    ||
                !directionallight ||
                !sky    ||
                !camera ||
                !floar  ||
                !hpbar  ||
                !menu
                )
            {
                return false;
            }

            add_erase_entity(player);
            add_erase_entity(box);
            add_erase_entity(directionallight);
            add_erase_entity(sky);
            add_erase_entity(camera);
            add_erase_entity(floar);
            add_erase_entity(hpbar);
            add_erase_entity(menu);

            if (auto* light = directionallight->add_component(
                system->create_component<LightComponent>()
            ))
            {
                light->get_data().light_vec = { -1,-1,0 };
                light->get_data().light_color = { 1,1,0,1 };
            }

            if (auto* renderer = player->add_component(
                system->create_component<RendererComponent>(player, PipelineFlag::Lit)
            ))
            {
                player->add_component(
                    system->create_component<MeshComponent>("PlayerNormalMesh")
                );
                player->add_component(
                    system->create_component<InputComponent>()
                );
                player->add_component(
                    system->create_component<PhysicsComponent>(player)
                );
                auto* sphere = player->add_component(
                    system->create_component<SphereCollider>(player)
                );

                player->add_component(
                    system->create_component<LightAffectedComponent>(
                        directionallight->get_weak_component<LightComponent>()
                    )
                );

                renderer->get_renderer_data().color_ = { 1,0,0,1 };

                auto* transform = player->get_component<TransformComponent>();
                transform->get_transform().translate_world(
                    { 0,0,5 }
                );
                transform->get_transform().scale_ *= 0.5f;

                sphere->layer_.set(ColliderFlags::Player);
                sphere->mask_.set(ColliderFlags::Floor);
                sphere->mask_.set(ColliderFlags::Enemy);

            }

            if (auto* renderer = box->add_component(
                system->create_component<RendererComponent>(box, PipelineFlag::UnLit)
            ))
            {
                box->add_component(
                    system->create_component<MeshComponent>("PlayerMesh")
                );
                box->add_component(
                    system->create_component<PhysicsComponent>(box)
                );
                box->add_component(
                    system->create_component<SphereCollider>(box)
                );
                //box->add_component(
                //    system->create_component<LightAffectedComponent>(
                //        directionallight->get_weak_component<LightComponent>()
                //    )
                //);

                renderer->get_renderer_data().color_ = { 1,1,1,1 };

                auto* transform = box->get_component<TransformComponent>();
                transform->get_transform().translate_world(
                    { 5,2,5 }
                );
                transform->get_transform().scale_ *= 0.5f;

                auto* collider = box->get_component<SphereCollider>();
                collider->layer_.set(ColliderFlags::Enemy);
                collider->mask_.set(ColliderFlags::Floor);
                collider->mask_.set(ColliderFlags::Player);


            }

            if (camera->add_component(
                system->create_component<CameraComponent>("MainCamera")
            ))
            {
                auto* camera_component = camera->get_component<CameraComponent>();

                auto* renderer = system->get_system<RendererSystem>();
                renderer->set_main_camera(
                    camera_component->get_camera()
                );

                auto& transform = camera_component->get_camera()->get_camera_transform();

                auto look = HandyItems::Math::MathF::look_at({ 0,6,-10 }, { 0,0,5 }, { 0,1,0 });

                camera_component->get_camera()->set_view_matrix(look);

                //transform.set_parent(player->get_component<TransformComponent>()->get_transform());

            }

            if (floar->add_component(
                system->create_component<RendererComponent>(floar, PipelineFlag::Lit)
            ))
            {
                floar->add_component(
                    system->create_component<MeshComponent>("FloarMesh")
                );
                floar->add_component(
                    system->create_component<BoxCollider>(floar)
                );
                floar->add_component(
                    system->create_component<LightAffectedComponent>(
                        directionallight->get_weak_component<LightComponent>()
                    )
                );

                auto* renderer = floar->get_component<RendererComponent>();
                renderer->get_renderer_data().color_ = { 0,0.9f,0.3f,1 };

                auto* transform = floar->get_component<TransformComponent>();
                transform->get_transform().translate_world(
                    { 0,-1,5 }
                );
                transform->get_transform().scale_ = {
                    100,1,100
                };

                auto* sphere = floar->get_component<BoxCollider>();
                sphere->layer_.set(ColliderFlags::Floor);
                sphere->mask_.set(ColliderFlags::Player);
                sphere->mask_.set(ColliderFlags::Enemy);

                sphere->on_trigger_enter = [&, floar, system](const CollisionInfo& info) {

                    if (info.other_->get_entity()->get_name() == "Player")
                    {
                        system->get_system<EntityManager>()->delete_entity(floar->get_id());
                        system->get_system<SceneManager>()->register_load_scene("Game2Scene");
                    }
                    else if (info.other_->get_entity()->get_name() == "Box")
                    {
                        system->get_system<DebugSystem>()->debug_log("Collition Box");
                    }
                };

            }

            if (sky->add_component(
                system->create_component<RendererComponent>(sky, PipelineFlag::UnLit)
            ))
            {
                sky->add_component(
                    system->create_component<MeshComponent>("SkyMesh")
                );

                auto* renderer = sky->get_component<RendererComponent>();
                renderer->get_renderer_data().color_ = { 0,0.0f,0.3f,1 };
                //renderer->set_active(false);

                auto* transform = sky->get_component<TransformComponent>();
                transform->get_transform().translate_world(
                    { 0,0,0 }
                );

                transform->get_transform().set_parent(
                    camera->get_component<CameraComponent>()->get_camera()->get_camera_transform()
                );

                transform->get_transform().scale_ = {
                    100,100,100
                };

            }

            if (hpbar->add_component(
                system->create_component<RendererComponent>(hpbar, PipelineFlag::UI)
            ))
            {
                hpbar->add_component(
                    system->create_component<MeshComponent>("UISquare")
                );

                auto* renderer = hpbar->get_component<RendererComponent>();
                renderer->get_renderer_data().color_ = { 0.5f,0.5f,1.0f,1 };

                auto* rect = hpbar->get_component<RectTransformComponent>();
                rect->get_transform().size_ = {
                    200,50
                };
                rect->get_transform().position_ = {
                    -400,300
                };
            }

            if (menu->add_component(
                system->create_component<RendererComponent>(menu, PipelineFlag::UI)
            ))
            {
                menu->add_component(
                    system->create_component<MeshComponent>("UISquare")
                );
                auto* button = menu->add_component(
                    system->create_component<UIButton>(menu)
                );

                auto* renderer = menu->get_component<RendererComponent>();
                renderer->get_renderer_data().color_ = { 0.8f,0.2f,0.8f,1 };

                auto* rect = menu->get_component<RectTransformComponent>();
                rect->get_transform().size_ = {
                    50,50
                };
                rect->get_transform().pivot_ = {
                    0,0
                };
                rect->get_transform().position_ = {
                    -600,200
                };
                rect->get_transform().z_order = 0.1f;
                rect->get_transform().rotation_ = HandyItems::Math::MathF::deg_to_rad(90);

                button->onclick = [&, rect]() {
                    rect->get_transform().position_.x_ += 10;
                   // system->get_system<DebugSystem>()->debug_log("OnClick");
                    };
            }

            system->get_system<SceneManager>()->add_dont_destroy(
                camera
            );
            system->get_system<SceneManager>()->add_dont_destroy(
                sky
            );

            return true;
        }
	};


    class Game2Scene : public IScene
    {
    public:

        explicit Game2Scene()
            :
            IScene{ "Game2Scene" }
        {}

    protected:

        bool init_resource(SystemManager* system, EntityManager* entity) override
        {
            return true;
        }

        bool init_entity(SystemManager* system, EntityManager* entity) override
        {

            auto* player = entity->create_entity<Player>("Player");
            
            if (
                !player
                )
            {
                return false;
            }

            add_erase_entity(player);

            auto* camera = entity->get_entity("MainCamera");

            if (player->add_component(
                system->create_component<RendererComponent>(player)
            ))
            {
                player->add_component(
                    system->create_component<MeshComponent>("PlayerMesh")
                );
                player->add_component(
                    system->create_component<InputComponent>()
                );
                player->add_component(
                    system->create_component<TransformComponent>()
                );
                auto* transform = player->get_component<TransformComponent>();
                transform->get_transform().translate_world(
                    { 0,0,5 }
                );
                transform->get_transform().scale_ *= 0.5f;

                if (camera)
                {
                    camera->get_component<CameraComponent>()->get_camera()->
                        get_camera_transform().set_parent(transform->get_transform());
                }

            }

            return true;
        }

    };
}