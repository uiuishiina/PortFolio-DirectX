
/* ========== Includeファイル ========== */

#include"Application.h"
#include"Debug/DebugLogSystem.h"
#include"SystemComfig.h"
#include"System/RendererPipeline/MeshPipeline.h"
#include"System/CreateResourceFunc/CompileShaderFunc.h"
#include"System/CreateResourceFunc/CreateMeshFunc.h"
#include"System/CreateResourceFunc/CreateCameraFunc.h"

#include"Player.h"

using namespace App;

/* ========== Publicメンバー関数 ========== */

/// <summary>
/// コンストラクタ
/// </summary>
Application::Application() {

    const std::uint32_t FPS = 60;    //  ミリ秒換算
    const std::uint32_t width = 1280;
    const std::uint32_t height = 720;


    system_.register_systems<EntityManager, InputSystem, DebugSystem>();
    system_.register_system<ClockSystem>(FPS);
    system_.register_system<WindowsSystem>(Windows::WindowSize{ width,height });
    system_.register_system<RendererSystem>();
    system_.register_system<PhysicsSystem>();
    system_.register_system<ColliderSystem>();

    auto* renderer = system_.get_system<RendererSystem>();
    //renderer->add_pipeline<NormalMeshPipeline>();
    renderer->add_pipeline<TransformMeshPipeline>();

    D3D12_VIEWPORT viewport{};
    viewport.TopLeftX = 0;
    viewport.TopLeftY = 0;
    viewport.Width = width;
    viewport.Height = height;
    viewport.MinDepth = 0;
    viewport.MaxDepth = 1;

    D3D12_RECT scissorRect{};
    scissorRect.left = 0;
    scissorRect.top = 0;
    scissorRect.right = width;
    scissorRect.bottom = height;

    renderer->add_resource_func(
        CreateCameraFunc::create_camera_func(
            "MainCamera",
            viewport,
            scissorRect
        )
    );

    struct NormalVector {
        float pos[3] = {};
        float color[4] = { 0.8f,  0.8f,  0.8f,  1.0f };
    };

    renderer->add_resource_func(
        CreateMeshFunc::create_mesh_func(
            "PlayerMesh",
            CreateMeshFunc::MeshDesc<NormalVector>
            {
                .vertex_ = {
                    {{	-1.0f,	-1.0f,	1.0f},{ 1,  0,  0,  1}},
                    {{		0,	 1.0f,	1.0f},{ 0,  1,  0,  1}},
                    {{	 1.0f,	-1.0f,	1.0f},{ 0,  0,  1,  1}}
                },
                .index_ = {
                            0,1,2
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
                    {{	-1.0f,	-1.0f,	-1.0f}},
                    {{	-1.0f,	 1.0f,	-1.0f}},
                    {{	 1.0f,	 1.0f,	-1.0f}},
                    {{	 1.0f,	-1.0f,	-1.0f}},

                    {{	-1.0f,	-1.0f,	 1.0f}},
                    {{	-1.0f,	 1.0f,	 1.0f}},

                    {{	 1.0f,	-1.0f,	 1.0f}},
                    {{	 1.0f,	 1.0f,	 1.0f}}
                },
                .index_ = {
                        0,1,2,0,2,3,	//正面
                        4,5,1,4,1,0,	//左面
                        6,7,5,6,5,4,	//後面
                        3,2,7,3,7,6,	//右面
                        1,5,7,1,7,2,	//上面
                        3,6,4,3,4,0,	//下面
                }
            }
        )
    );

}

/// <summary>
/// デストラクタ
/// </summary>
Application::~Application() {

}

/* ===== 初期化関数 ===== */

/// <summary>
/// アプリケーション開始関数
/// </summary>
/// <returns>開始したなら [ true ]</returns>
[[nodiscard]] bool Application::start_app() {

    if (!initialize_app()) {
        return false;
    }

    run_app();

    end_app();

    return true;
}

/* ========== Privateメンバー関数 ========== */

/* ===== 初期化関数 ===== */

/// <summary>
/// アプリケーション初期化関数
/// </summary>
/// <returns>初期化の成否</returns>
[[nodiscard]] bool Application::initialize_app() {

    if (!system_.init_systems())
    {
        return false;
    }

    if (
        auto* debug = system_.get_system<DebugSystem>();
        debug
        )
    {
        debug->debug_log(
            HandyItems::Debug::const_str::LineBreak,
            "========== initialize_app =========="
        );
    }

    auto* entity = system_.get_system<EntityManager>();
    auto* player = entity->create_entity<Player>("Player");
    auto* camera = entity->create_entity("Camera");

    auto* floar = entity->create_entity("Floar");
    
    if (player->add_component(
        system_.create_component<RendererComponent>(player)
    ))
    {
        player->add_component(
            system_.create_component<MeshComponent>("PlayerMesh")
        );
        player->add_component(
            system_.create_component<InputComponent>()
        );
        player->add_component(
            system_.create_component<TransformComponent>()
        );
        player->add_component(
            system_.create_component<PhysicsComponent>(player)
        );
        player->add_component(
            system_.create_component<SphereCollider>(player)
        );
        auto* transform = player->get_component<TransformComponent>();
        transform->get_transform().translate_world(
            { 0,0,5 }
        );
        transform->get_transform().scale_ *= 0.5f;

        auto* physics = player->get_component<PhysicsComponent>();
        physics->mass_ = 0.01f;

        auto* sphere = player->get_component<SphereCollider>();
        sphere->layer_.set(ColliderFlags::Player);
        sphere->mask_.set(ColliderFlags::Floor);

    }

    if (camera->add_component(
        system_.create_component<CameraComponent>("MainCamera")
    ))
    {
        auto* camera_component = camera->get_component<CameraComponent>();

        auto* renderer = system_.get_system<RendererSystem>();
        renderer->set_main_camera(
            camera_component->get_camera()
        );

        auto& transform = camera_component->get_camera()->get_camera_transform();

        auto look = HandyItems::Math::MathF::look_at({ 0,3,-5 }, { 0,0,5 }, { 0,1,0 });

        camera_component->get_camera()->set_view_matrix(look);

    }

    if (floar->add_component(
        system_.create_component<RendererComponent>(floar)
    ))
    {
        floar->add_component(
            system_.create_component<MeshComponent>("FloarMesh")
        );
        floar->add_component(
            system_.create_component<TransformComponent>()
        );
        floar->add_component(
            system_.create_component<BoxCollider>(floar)
        );

        auto* transform = floar->get_component<TransformComponent>();
        transform->get_transform().translate_world(
            { 0,-1,5 }
        );
        transform->get_transform().scale_ = {
            10,1,10
        };

        auto* sphere = floar->get_component<BoxCollider>();
        sphere->layer_.set(ColliderFlags::Floor);
        sphere->mask_.set(ColliderFlags::Player);

    }

    auto* input = system_.get_system<InputSystem>();
    input->get_action_manager().add_action_bind(
        InputAction::MoveUp,
        InputKeyBoard::UpArrow
    );
    input->get_action_manager().add_action_bind(
        InputAction::MoveLeft,
        InputKeyBoard::LeftArrow
    );
    input->get_action_manager().add_action_bind(
        InputAction::MoveDown,
        InputKeyBoard::DownArrow
    );
    input->get_action_manager().add_action_bind(
        InputAction::MoveRight,
        InputKeyBoard::RightArrow
    );
    input->get_action_manager().add_action_bind(
        InputAction::keyO,
        InputKeyBoard::O
    );
    input->get_action_manager().add_action_bind(
        InputAction::keyP,
        InputKeyBoard::P
    );
    input->get_action_manager().add_action_bind(
        InputAction::Jump,
        InputKeyBoard::Space
    );

    return true;
}

/* ===== 実行関数 ===== */

/// <summary>
/// アプリケーション実行関数
/// </summary>
void Application::run_app() {

    if (
        auto* debug = system_.get_system<DebugSystem>();
        debug
        )
    {
        debug->debug_log(
            HandyItems::Debug::const_str::LineBreak,
            "========== run_app =========="
        );
    }

    loop_.run();
}

/* ===== 終了時関数 ===== */

/// <summary>
/// アプリケーション終了処理関数
/// </summary>
void Application::end_app() {

    if (
        auto* debug = system_.get_system<DebugSystem>();
        debug
        )
    {
        debug->debug_log(
            HandyItems::Debug::const_str::LineBreak,
            "========== end_app =========="
        );
    }
}