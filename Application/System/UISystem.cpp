#include "UISystem.h"

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include<Windows.h>
#include<Windowsx.h>


namespace App
{
	WindowsSystem::SystemProc App::UISystem::ui_proc()
	{
		return [&](unsigned int msg, uintptr_t wParam, intptr_t lParam) {

			switch (msg)
			{
				case WM_LBUTTONDOWN:
				{
					// クリック座標を取得
					int x = GET_X_LPARAM(lParam);
					int y = GET_Y_LPARAM(lParam);

					// 押されているキーを取得
					bool shift = (wParam & MK_SHIFT) != 0;
					bool ctrl = (wParam & MK_CONTROL) != 0;

					auto halfsize = RectVector2{ (int)(size_.width_ * 0.5f),(int)(size_.height_ * 0.5f) };

					//	反転
					click_pos = { x - halfsize.x_, halfsize.y_ - y };
					
					for (auto& obj : ui_obj_chasu)
					{
						if (obj->in_valid_range(click_pos))
						{
							obj->on_mouse_down(click_pos);
							break;
						}
					}

					break;
				}
				case WM_RBUTTONDOWN:
				{
					int x = GET_X_LPARAM(lParam);
					int y = GET_Y_LPARAM(lParam);

					break;
				}
				case WM_MOUSEMOVE:
				{
					int x = GET_X_LPARAM(lParam);
					int y = GET_Y_LPARAM(lParam);

					mouse_pos = { x,y };

					break;
				}
			}
		};
	}
}