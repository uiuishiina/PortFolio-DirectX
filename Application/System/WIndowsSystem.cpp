#include "WindowsSystem.h"

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include<Windows.h>

#include"./Debug/DebugLogSystem.h"

using namespace HandyItems;

/* ========== 無名空間 ========== */

namespace {

    unsigned long style_ = WS_OVERLAPPEDWINDOW;

    const wchar_t* class_name = L"main_window";
    const wchar_t* window_name = L"MainWindow";

    /// <summary>
    /// ウィンドウプロシージャ関数
    /// </summary>
    /// <param name="hwnd">ウィンドウハンドル</param>
    /// <param name="msg">ウィンドウメッセージ</param>
    /// <param name="wParam">wParam</param>
    /// <param name="lParam">lParam</param>
    static LRESULT CALLBACK static_window_proc(
        HWND hwnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    ) {

        /* ===== 初期化時 ===== */
        if (msg == WM_NCCREATE) {

            auto cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            auto pWnd = reinterpret_cast<App::WindowsSystem*>(cs->lpCreateParams);

            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));

            return true;
        }

        /* ===== 実行時 ===== */
        if (auto pWnd = reinterpret_cast<App::WindowsSystem*>(GetWindowLongPtr(hwnd, GWLP_USERDATA)); pWnd) {
            switch (msg)
            {
                //  破棄呼び出し時
            case WM_CLOSE: {

                pWnd->shutdown_system();
                return {};
            }
                         //  最終破棄時
            case WM_NCDESTROY: {

                SetWindowLongPtr(hwnd, GWLP_USERDATA, 0);
                pWnd->on_destroy_window();
                break;
            }
                             //  クラス関数
            default:
                pWnd->process_messages(msg, wParam, lParam);
            }
        }

        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    /// <summary>
    /// ウィンドウサイズ補正補助関数
    /// </summary>
    /// <details>
    /// ウィンドウバーがある場合にバーのサイズを除き、描画できる範囲を出してくれる
    /// </details>
    /// <param name="new_size">補正するウィンドウサイズ構造体</param>
    /// <param name="style">補正するウィンドウスタイル設定</param>
    /// <returns>補正したウィンドウサイズ構造体</returns>
    static App::WindowSize adjust_window_size(
        App::WindowSize new_size,
        unsigned long style
    ) {

        RECT rc{
            0,
            0,
            static_cast<long>(new_size.width_),
            static_cast<long>(new_size.height_)
        };
        AdjustWindowRect(&rc, style, FALSE);

        return App::WindowSize(
            rc.right - rc.left,
            rc.bottom - rc.top
        );
    }
}

namespace App
{
    WindowsSystem::WindowsSystem(
        const WindowSize& size, 
        HINSTANCE hinstance
    ) : size_{ size }
    {
        ISystem::name_ = "WindowsSystem";

        if (hinstance)
        {
            hInstance_ = hinstance;
        }
        else
        {
            hInstance_ = GetModuleHandle(nullptr);
        }
    }

    bool WindowsSystem::init_system(SystemManager& manager)
    {
        if (
            is_init ||
            !hInstance_
            )
        {
            return false;
        }

        //  補助関数経由で画面サイズ取得
        auto adjust = adjust_window_size(size_, style_);

        //  ウィンドウクラス登録
        WNDCLASS wc{};
        wc.lpfnWndProc = static_window_proc;
        wc.lpszClassName = class_name;
        wc.hInstance = hInstance_;
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

        //  登録失敗なら失敗を返す
        //  二重登録でもfalseだが今回は失敗とする
        if (!RegisterClass(&wc)) {
            return false;
        }

        auto style = style_ & ~WS_THICKFRAME;
        style &= ~WS_MAXIMIZEBOX;

        //  ウィンドウ作成
        hwnd_ = CreateWindow(
            wc.lpszClassName,
            window_name,
            style,
            CW_USEDEFAULT, CW_USEDEFAULT,
            adjust.width_,
            adjust.height_,
            nullptr, nullptr,
            hInstance_,
            this
        );

        //  ウィンドウが作成できたか
        if (!hwnd_) {
            return false;
        }

        //  ウィンドウ表示
        ShowWindow(hwnd_, SW_SHOW);

        //  ウィンドウ開始
        UpdateWindow(hwnd_);

        //  ウィンドウフォーカス
        SetForegroundWindow(hwnd_);
        SetFocus(hwnd_);

        size_ = adjust;
        is_init = true;

        return true;
    }

    void WindowsSystem::pull_window_event()
    {
        //  メッセージループ処理開始
        MSG msg{};
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {

            if (msg.message == WM_QUIT) {
                //PostQuitMessage()されたならここに
                return;
            }

            //  static_window_procに送る
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    void WindowsSystem::shutdown_system()
    {
        if (
            !is_init || 
            is_closed
            )
        {
            return;
        }

        is_closed = true;
        DestroyWindow(hwnd_);
    }

    void WindowsSystem::on_destroy_window()
    {
        complete_destroy = true;
        PostQuitMessage(0);
    }

    void WindowsSystem::set_window_text(const wchar_t* text)
    {
        SetWindowTextW(hwnd_, text);
    }

    void WindowsSystem::process_messages(
        unsigned int msg,
        uintptr_t wParam,
        intptr_t lParam
    )
    {
        switch (msg)
        {
            /* ========== ウィンドウフォーカス取得 ========== */
        case WM_SETFOCUS: {
            is_focus = true;
            break;
        }
        case WM_KILLFOCUS: {
            is_focus = false;
            break;
        }
        case WM_ENTERSIZEMOVE: {
            is_moving = true;
            break;
        }
        case WM_EXITSIZEMOVE: {
            is_moving = false;
            break;
        }
        default:
            break;
        }

        for (auto& [id, func] : system_procs)
        {
            func(msg, wParam, lParam);
        }
    }

}
