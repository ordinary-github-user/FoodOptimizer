#pragma once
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
	STATIC_ASSERT(__is_empty(CliConsole));
}