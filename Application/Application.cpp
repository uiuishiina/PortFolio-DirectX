
/* ========== Includeファイル ========== */

#include"Application.h"
#include"Debug/DebugLogSystem.h"
#include"SystemComfig.h"
#include"System/RendererPipeline/MeshPipeline.h"

#include"GameScene.h"

using namespace App;

/* ========== Publicメンバー関数 ========== */

/// <summary>
/// コンストラクタ
/// </summary>
Application::Application(HINSTANCE hinstance) {

    const std::uint32_t FPS = 100;    //  ミリ秒換算
    const std::uint32_t width = 1280;
    const std::uint32_t height = 720;

    const auto size = WindowSize{ width,height };

    system_.register_systems<EntityManager, InputSystem, DebugSystem, SceneManager, TransformSystem>();
    system_.register_system<ClockSystem>(FPS);
    system_.register_system<WindowsSystem>(size, hinstance);
    system_.register_system<RendererSystem>();
    system_.register_system<PhysicsSystem>();
    system_.register_system<ColliderSystem>();
    system_.register_system<ThreadSystem>(3,2);
    system_.register_system<UISystem>();

    auto* renderer = system_.get_system<RendererSystem>();

    renderer->add_pipeline<RectTransformMeshPipeline>(RectTransformMeshPipeline::ScreenData{});
    renderer->add_pipeline<TransformMeshPipeline>();
    renderer->add_pipeline<NormalLithingPipeline>();

    auto* scene = system_.get_system<SceneManager>();
    scene->register_scene<GameScene>();
    scene->register_scene<Game2Scene>();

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

    if (
        auto* scene = system_.get_system<SceneManager>();
        scene
        )
    {
        scene->register_load_scene("GameScene");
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