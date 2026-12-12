#pragma once

#include"System.h"

#include<functional>

/// <summary>
/// HINSTANCE用前方宣言
/// </summary>
struct HINSTANCE__;
using HINSTANCE = HINSTANCE__*;

/// <summary>
/// HWND用前方宣言
/// </summary>
struct HWND__;
using HWND = HWND__*;

namespace App
{

	/// <summary>
	/// ウィンドウサイズ構造体
	/// </summary>
	struct WindowSize {

		/* ========== メンバー変数 ========== */

		/// <summary>
		/// 横幅
		/// </summary>
		std::uint32_t width_{};

		/// <summary>
		/// 縦幅
		/// </summary>
		std::uint32_t height_{};

		/* ========== メンバー関数 ========== */

		/// <summary>
		/// コンストラクタ
		/// </summary>
		WindowSize() = default;

		/// <summary>
		/// 幅指定コンストラクタ
		/// </summary>
		/// <param name="w">横幅</param>
		/// <param name="h">縦幅</param>
		WindowSize(
			std::uint32_t w,
			std::uint32_t h
		) :
			width_{ w },
			height_{ h } {}

		/// <summary>
		/// 演算子オーバーロード
		/// </summary>
		/// <returns>[ 横幅 ][ 縦幅 ] の構造化束縛</returns>
		operator std::pair<std::uint32_t, std::uint32_t>() const {
			return { width_, height_ };
		}
	};


	/*
		WINAPIを扱うシステム
	*/
	class WindowsSystem final : public ISystem
	{
	public:

		using SystemProc = std::function<void(unsigned int, uintptr_t, intptr_t)>;

		explicit WindowsSystem(
			const WindowSize& size
		) :
			size_{ size } 
		{
			ISystem::name_ = "WindowsSystem";
		}

		bool init_system(SystemManager& manager) override;

		void update_system() override {}

		void shutdown_system() override;

		void pull_window_event();

		void process_messages(
			unsigned int msg,
			uintptr_t wParam,
			intptr_t lParam
		);

		void on_destroy_window();

		void set_window_text(const wchar_t* text);

		template<typename System>
		void add_system_proc(const SystemProc& func)
		{
			const auto id = get_system_id<System>();

			system_procs.emplace(id, func);
		}

		template<typename System>
		void remove_system_proc()
		{
			const auto id = get_system_id<System>();

			system_procs.erase(id);
		}

		HWND get_hwnd() const noexcept
		{
			return hwnd_;
		}

		WindowSize get_window_size() const noexcept
		{
			return size_;
		}

		bool get_window_focus() const noexcept
		{
			return is_focus;
		}

		bool get_window_moving() const noexcept
		{
			return is_moving;
		}

		bool is_window_closed() const noexcept
		{
			return is_closed;
		}

	private:

		std::unordered_map<SystemID, SystemProc> system_procs{};

		WindowSize size_{};

		/// <summary>
		/// ウィンドウインスタンス
		/// </summary>
		HINSTANCE hInstance_{};

		/// <summary>
		/// ウィンドウハンドル
		/// </summary>
		HWND hwnd_{};

		/// <summary>
		/// ウィンドウフォーカスフラグ
		/// </summary>
		bool is_focus = true;

		bool is_moving = false;

		/// <summary>
		/// ウィンドウ破棄フラグ
		/// </summary>
		bool is_closed = false;

		/// <summary>
		/// ウィンドウ破棄完了フラグ
		/// </summary>
		bool complete_destroy = false;

	};
}