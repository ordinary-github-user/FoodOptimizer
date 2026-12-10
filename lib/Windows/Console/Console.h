#pragma once
#include "../../Util/Macro/MovForward.h"
#include "../ScreenDim.h"
#include "../Window.h"
#include "ConsoleImpl.h"
namespace Windows
{
	struct CliConsole :public ConsoleImpl<ConsoleConfig{ .append_terminal_reset{1} }>
	{
		INLINE CliConsole()noexcept
		{
			static constexpr ConsoleOutputMode outputMode{ ConsoleOutputMode::enable_virtual_terminal_processing | ConsoleOutputMode::enable_processed_output | ConsoleOutputMode::enable_wrap_at_eol_output };
			ConsoleImpl::setOutputMode(outputMode);
			ConsoleImpl::setCodePage();
		}
	};
	struct WndConsole :public ConsoleImpl<ConsoleConfig{ .append_terminal_reset{} }>
	{
		INLINE static bool setAlpha(Window wnd, f32 alpha)noexcept//0.f-1.f
		{
			return wnd.setStyleEx(wnd.styleEx() | WindowStyleEx::layered) && wnd.setAlpha(alpha);
		}

		INLINE WndConsole(
			$LinearContainerAnyOf<c8, c16> auto&& title,
			const Rgba<f32>& backgroundColor = { 0.16f,0.16f,0.16f,0.85f },
			const Math::Vector2<i32>& position = getFirstScreenSize() / 8,
			const Math::Vector2<i32>& size = getFirstScreenSize() * 3 / 4,
			bool hideCursor = true)noexcept
		{
			static constexpr ConsoleOutputMode outputMode{ ConsoleOutputMode::enable_virtual_terminal_processing | ConsoleOutputMode::enable_processed_output | ConsoleOutputMode::enable_wrap_at_eol_output };
			ConsoleImpl::alloc();
			const HWND wnd{ ConsoleImpl::window() };
			ConsoleImpl::setTitle(FWD(title));
			ConsoleImpl::setBackgroundColorRgb(backgroundColor);
			setAlpha(wnd, backgroundColor.a);
			ConsoleImpl::setPosition(wnd, position, size);
			ConsoleImpl::setOutputMode(outputMode);
			ConsoleImpl::setCodePage();
			//ConsoleImpl::setConsoleBufferSize();
			//ConsoleImpl::setConsoleBufferCtrl([&](ConsoleBufferCtrl& ctrl)LAMBDA_INLINE
			//{
			//	ctrl.colorBackground() = RGB(static_cast<u8>(backgroundColor.r * 0xff),static_cast<u8>(backgroundColor.r * 0xff),static_cast<u8>(backgroundColor.r * 0xff));
			//	ctrl.size() = { 9999,9999 };
			//});
			//ConsoleImpl::setFont(OS(L"Cascadia Code"), {8,18});
			if (hideCursor)
				ConsoleImpl::write(ConsoleSequence::hideCursor);
		}
	};
	STATIC_ASSERT(__is_empty(CliConsole));
	STATIC_ASSERT(__is_empty(WndConsole));
}