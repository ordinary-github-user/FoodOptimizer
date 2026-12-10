#pragma once
#include "../../Math/Color.h"
#include "../../Math/Tensor/Tensor.h"
#include "../../Util/Concepts/CArray.h"
#include "../../Util/Concepts/LinearContainer.h"
#include "../../Util/Concepts/Sig.h"
#include "../../Util/Concepts/String.h"
#include "../../Util/DataStructures/DynamicArray.h"
#include "../../Util/DataStructures/TString.h"
#include "../../Util/Inline.h"
#include "../../Util/IterationControl.h"
#include "../../Util/Macro/Concat.h"
#include "../../Util/Macro/MovForward.h"
#include "../ExePath.h"
#include "../Input/Keycode.h"
#include "../Structs/ConsoleStructs.h"
#include "../WinAPI/Kernel32.h"
#include "../WinAPI/NTDLL.h"
#include "../WinAPI/Win32u.h"
#include "ConsoleChar2Color.h"
#include "ConsoleSequence.h"
namespace Windows
{
	struct ConsoleConfig
	{
		// bool stdout_redirectable{};
		bool append_terminal_reset{};
	};

	struct ConsoleBufferCtrl
	{
	private:
		NtConsoleBufferInfoData::Info m_info;
		NtConsoleBufferInfoData m_data;

	public:
		INLINE ConsoleBufferCtrl(HANDLE hOutput)noexcept:m_info{ NtGetConsoleBufferInfoDataIndex,{} },m_data{ hOutput, m_info}{}

		INLINE bool init(HANDLE hConsole)noexcept
		{
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(hConsole, nullptr, nullptr, nullptr, &statusBlock, 0x500016, &m_data, sizeof(m_data), nullptr, 0));
		}

		template<class Self>Like<Self, Math::Vector2<i16>> cursorPos(this Self&& self)noexcept { return self.m_info.data.dwCursorPosition; }
		template<class Self>Like<Self, Math::Vector2<i16>> size(this Self&& self)noexcept { return self.m_info.data.dwSize; }
		template<class Self>Like<Self, u32> colorBackground(this Self&& self)noexcept { return self.m_info.data.colorTable[0]; }
		template<class Self>Like<Self, u32> colorText(this Self&& self)noexcept { return self.m_info.data.colorTable[7]; }
		template<class Self>Like<Self, std::array<u32, 16>> colorTable(this Self&& self)noexcept { return self.m_info.data.colorTable; }
		template<class Self>Like<Self, Math::Vector2<u16>> windowMetrics(this Self&& self)noexcept { return self.m_info.data.windowSize; }
		template<class Self>Like<Self, Math::Vector2<u16>> windowMetricsMax(this Self&& self)noexcept { return self.m_info.data.dwMaximumWindowSize; }
		template<class Self>Like<Self, u16> attribute(this Self&& self)noexcept { return self.m_info.data.wAttributes; }
		template<class Self>Like<Self, u16> popupAttributes(this Self&& self)noexcept { return self.m_info.data.wPopupAttributes; }
		INLINE bool write(HANDLE hConsole, HANDLE hOutput)const noexcept
		{
			NtConsoleBufferInfoData::Info info{ NtSetConsoleBufferInfoDataIndex,m_info.data };
			NtConsoleBufferInfoData data{ hOutput,info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(hConsole, nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0));
		}
	};
	template<ConsoleConfig cfg = {}>
	struct ConsoleImpl
	{
		INLINE static void alloc()noexcept { Kernel32::AllocConsole(); }
		INLINE static void free()noexcept { Kernel32::FreeConsole(); }
		INLINE static HANDLE handle()noexcept { return thisPeb().pProcessParameters->ConsoleHandle; }
		INLINE static HANDLE outputHandle()noexcept { return thisPeb().pProcessParameters->StandardOutput; }
		INLINE static HANDLE inputHandle()noexcept { return thisPeb().pProcessParameters->StandardInput; }
		INLINE static HANDLE errorHandle()noexcept { return thisPeb().pProcessParameters->StandardError; }

		INLINE static HWND window()noexcept
		{
			//return Kernel32::GetConsoleWindow();
			ConsoleGetWindowHandleData::Info getConsoleHandleInfo{ {} };
			ConsoleGetWindowHandleData getConsoleHandleData{ 0, getConsoleHandleInfo };
			IO_STATUS_BLOCK statusBlock;
			NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &getConsoleHandleData, sizeof(getConsoleHandleData), nullptr, 0);
			return getConsoleHandleInfo.data.window;
		}

		INLINE static bool setPosition(HWND wnd, const Math::Vector2<i32>& position, const Math::Vector2<i32>& size)noexcept
		{
			return Win32u::NtUserSetWindowPos(wnd, 0, position[0], position[1], size[0], size[1], SWP_NOZORDER);
		}

		INLINE static void setTitle($StringOfCharSizeAny<1, 2> auto&& title)noexcept
		{
			//Kernel32::SetConsoleTitleW(title.data());
			using Char = ElementOf<decltype(title)>;
			typename ConsoleSetTitleData<Char>::IsWideInfo isWideInfo{};
			ConsoleSetTitleData<Char> data{ title,isWideInfo };
			IO_STATUS_BLOCK statusBlock;
			NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0);
		}

		INLINE static bool setFont($StringOfCharSize<2> auto&& fontName, const Math::Vector2<u16>& size, u32 nFont = {}, u32 nFamily = {}, u32 nWeight = {})noexcept
		{
			if (fontName.size() >= 32)return false;
			NtConsoleSetFontInfoData::Info info{ {
				{},			//u32 garbage;
				nFont,		//u32 nFont;
				size,		//COORD fontSize;
				nFamily,	//u32 fontFamily;
				nWeight,	//u32 fontWeight;
				{}			//std::array<c16, 32> fontName;
			} };
			Algo::copy_assign(fontName, info.data.fontName.data());
			NtConsoleSetFontInfoData data{ outputHandle(), info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0));
		}

		INLINE static Opt<NtConsoleFontInfo> getFont()noexcept
		{
			NtConsoleGetFontInfoData::Info info{ {} };
			NtConsoleGetFontInfoData data{ outputHandle(), info };
			IO_STATUS_BLOCK statusBlock;
			if (NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0)))
				return info.data;
			else
				return {};
		}

		INLINE static bool setConsoleBufferCtrl($Sig<void(ConsoleBufferCtrl&)> auto&& action)noexcept
		{
			ConsoleBufferCtrl ctrl{ outputHandle() };
			if (!ctrl.init(handle()))
				return {};
			action(ctrl);
			return ctrl.write(handle(), outputHandle());
		}

		INLINE static bool setConsoleBufferSize(const Math::Vector2<i16>& size)noexcept
		{
			return setConsoleBufferCtrl([&](ConsoleBufferCtrl& ctrl)LAMBDA_INLINE {ctrl.size() = size; });
		}

		INLINE static bool setBackgroundColorRgb(u8 r, u8 g, u8 b)noexcept
		{
			return setConsoleBufferCtrl([color = RGB(r, g, b)](ConsoleBufferCtrl& ctrl)LAMBDA_INLINE{ ctrl.colorBackground() = color; });
		}

		INLINE static bool setBackgroundColorRgb(const Rgb<f32>& color)noexcept
		{
			return setBackgroundColorRgb(static_cast<u8>(color.r * 0xff), static_cast<u8>(color.g * 0xff), static_cast<u8>(color.b * 0xff));//todo round
		}

		INLINE static bool setTextColorRgb(u32 color)noexcept
		{
			return setConsoleBufferCtrl([&](ConsoleBufferCtrl& ctrl)LAMBDA_INLINE{ ctrl.colorText() = color; });
		}

		INLINE static bool setTextColorRgb(u8 r, u8 g, u8 b)noexcept{return setTextColorRgb(RGB(r, g, b));}

		INLINE static bool setCursorPos(Math::Vector2<u16> pos = {})noexcept
		{
			//return Kernel32::SetConsoleCursorPosition(outputHandle(), reinterpret_cast<const COORD&>(pos));
			ConsoleSetCoordData::Info info{ std::bit_cast<COORD>(pos) };
			ConsoleSetCoordData data{ outputHandle(), info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0));
		}

		INLINE static bool setCodePage(CodePageID codePageID = CodePageID::utf8)noexcept
		{
			ConsoleSetCpData::Info info{ {codePageID} };
			ConsoleSetCpData data{ {}, info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0));
		}

		INLINE static bool setTextColor(ConsoleTextColor color)noexcept
		{
			//return Kernel32::SetConsoleTextAttribute(outputHandle(), UNDERLYING(color)) != 0;
			ConsoleSetColorData::Info info{ color };
			ConsoleSetColorData data{ outputHandle(), info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0));
		}

		template<$AnyOf<ConsoleInputMode, ConsoleOutputMode> Mode>
		INLINE static Opt<Mode> getModeImpl(HANDLE h)noexcept
		{
			ConsoleGetModeData::Info info{{}};
			ConsoleGetModeData data{h,info};
			IO_STATUS_BLOCK statusBlock;
			if (!NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0)))
				return {};
			return static_cast<Mode>(info.data);
		}

		INLINE static Opt<ConsoleInputMode> getInputMode()noexcept { return getModeImpl<ConsoleInputMode>(inputHandle()); }
		INLINE static Opt<ConsoleOutputMode> getOutputMode()noexcept { return getModeImpl<ConsoleOutputMode>(outputHandle()); }

		INLINE static bool setMode(HANDLE h, $AnyOf<ConsoleInputMode, ConsoleOutputMode> auto mode)noexcept
		{
			ConsoleSetModeData::Info info{ UNDERLYING(mode) };
			ConsoleSetModeData data{ h,info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0));
		}
		INLINE static bool setInputMode(ConsoleInputMode mode)noexcept { return setMode(inputHandle(), mode); }
		INLINE static bool setOutputMode(ConsoleOutputMode mode)noexcept { return setMode(outputHandle(), mode); }

		template<KeyId...vkeys>
		INLINE static Opt<KeyId> waitForKeyDown()noexcept
		{
			STATIC_ASSERT(sizeof...(vkeys) > 0);
			INPUT_RECORD record;
			for (;;)
			{
				ReadConsoleInputWData::Info info{};
				ReadConsoleInputWData data{ info, record };
				IO_STATUS_BLOCK statusBlock;
				//if (!Kernel32::ReadConsoleInputW(inputHandle(), &record, 1, &count))
				//	return {};
				if (!NT_SUCCESS(NTDLL::NtDeviceIoControlFile(inputHandle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0)))
					return {};
				if (record.EventType == KEY_EVENT && record.Event.KeyEvent.bKeyDown)
				{
					const Opt<KeyId> vk{ translate(static_cast<ScanCode>(record.Event.KeyEvent.wVirtualScanCode), record.Event.KeyEvent.dwControlKeyState & ENHANCED_KEY, static_cast<Vkey>(record.Event.KeyEvent.wVirtualKeyCode)) };
					if (vk && ((*vk == vkeys) || ...))
						return *vk;
				}
			}
		}

		INLINE static bool clear()noexcept
		{
			//DWORD count;
			//if (!Kernel32::FillConsoleOutputCharacterW(
			//	outputHandle(),
			//	L' ',
			//	cellCount,
			//	{ 0,0 },
			//	&count))
			//	return false;

			ConsoleBufferCtrl ctrl{ outputHandle() };
			if (!ctrl.init(handle()))
				return {};
			const u32 cellCount{ static_cast<u32>(ctrl.size()[0] * ctrl.size()[1]) };
			ConsoleFillCharData::Info info{ { {0,0},2,' ',cellCount } };
			ConsoleFillCharData data{ outputHandle(), info };
			IO_STATUS_BLOCK statusBlock;
			return NT_SUCCESS(NTDLL::NtDeviceIoControlFile(handle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0)) && setCursorPos({ 0,0 });
		}

	protected:

		static void writeStr($StringOfCharSizeAny<1,2> auto&& input)noexcept
		{
			//Kernel32::WriteConsoleW(outputHandle(), input.data(), static_cast<u32>(input.size()), nullptr, nullptr);
			using Char = ElementOf<decltype(input)>;
			typename ConsoleWriteData<Char>::IsWideInfo isWideInfo{};
			ConsoleWriteData<Char> data{ input,isWideInfo };
			IO_STATUS_BLOCK statusBlock;
		#if 1
			NTDLL::NtDeviceIoControlFile(outputHandle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0);
		#else
			NTDLL::NtWriteFile(outputHandle(), nullptr, nullptr, nullptr, &statusBlock, input.data(), input.size() * sizeof(Char), nullptr, nullptr);//support c8, not c16
		#endif
		}
	public:

		static void write(auto&& arg)noexcept
		{
			using type = std::remove_cvref_t<decltype(arg)>;
			/* */if constexpr ($CharOfSizeAny<type, 1, 2>)								writeStr(StringView{ &arg, 1 });
			else if constexpr ($ConsoleSequence<type>)									writeStr(OString{ tstring<type::chars> });
			else if constexpr ($TString<type>)											writeStr(OString{ type{} });
			else if constexpr ($CArray<type> && $CharOfSizeAny<ElementOf<type>, 1, 2>)	writeStr(StringView{ FWD(arg) });
			else if constexpr ($StringOfCharSizeAny<type, 1, 2>)						writeStr(FWD(arg));
			else if constexpr (requires{ StringView8{ FWD(arg) }; })					writeStr(StringView8{ FWD(arg) });
			else if constexpr (requires{ StringView16{ FWD(arg) }; })					writeStr(StringView16{ FWD(arg) });
			else																		writeStr(StringBuilder8{ FWD(arg) }.str());//todo
		}

		static void write(auto&&...args)noexcept
		{
			/* */if constexpr(0 == sizeof...(args)){}
			else if constexpr(requires{StringBuilder8 { FWD(args)... };})writeStr(StringBuilder8 { FWD(args)... }.str());
			else if constexpr(requires{StringBuilder16{ FWD(args)... };})writeStr(StringBuilder16{ FWD(args)... }.str());
			else static_assert(0);
		}
		static void writeln(auto&&...args)noexcept { write(FWD(args)..., '\n'); }

		template<class Char, Char...Cs>
		static void writeln(TString<Char, Cs...>)noexcept { write(TString<Char, Cs..., Char{ '\n' }>{}); }

	private:
		template<Hsl<f32> color, f32 rotate>
		static usize rgbSize($StringOfCharSizeAny<1, 2> auto&& str)noexcept
		{
			using Char2RgbConverter = decltype(makeConsoleChar2RgbConverter<color, rotate>);
			using Color = Char2RgbConverter::Color;
			using Char = ElementOf<decltype(str)>;
			ASSERT(!str.empty());
			const auto pEnd  { str.end() };
			/*  */auto pInput{ str.begin() };
			Color currentColor{ Color::invisible };
			usize result{};
			while (pInput != pEnd)
			{
				const Char c{ *pInput };
				if (const Color nextColor{ Char2RgbConverter::operator()(c) }; nextColor != currentColor && nextColor != Color::invisible)
				{
					result += Char2RgbConverter::sequenceSize(nextColor);
					currentColor = nextColor;
				}
				if (c != '\x18')++result;
				++pInput;
			}
			if constexpr(cfg.append_terminal_reset)result += ConsoleSequence::terminalResetSequence.size();
			return result;
		}

		template<Hsl<f32> color, f32 rotate>
		static void rgbImpl($StringOfCharSizeAny<1, 2> auto&& str, auto* p)noexcept
		requires($Same<ElementOf<decltype(str)>, std::remove_pointer_t<decltype(p)>>)
		{
			using Char2RgbConverter = decltype(makeConsoleChar2RgbConverter<color, rotate>);
			using Color = Char2RgbConverter::Color;
			using Char = ElementOf<decltype(str)>;
			ASSERT(!str.empty());
			const auto pEnd  { str.end() };
			/*  */auto pInput{ str.begin() };
			Color currentColor{ Color::invisible };
			while (pInput != pEnd)
			{
				const Char c{ *pInput };
				if (const Color nextColor{ Char2RgbConverter::operator()(c) }; nextColor != currentColor && nextColor != Color::invisible)
				{
					p = Char2RgbConverter::appendSequence(p, nextColor);
					currentColor = nextColor;
				}
				if (c != '\x18')*p++ = c;
				++pInput;
			}
			if constexpr(cfg.append_terminal_reset)[p]<usize...I>(std::index_sequence<I...>)
			{
				(..., (p[I] = constant<ConsoleSequence::terminalResetSequence[I]>));
			}(std::make_index_sequence<ConsoleSequence::terminalResetSequence.size()>{});
		}

		template<Hsl<f32> color, f32 rotate>
		static void rgbNoSeq($StringOfCharSizeAny<1, 2> auto&& str)noexcept
		{
			if (!str.empty())
			{
				DynamicArray<ElementOf<decltype(str)>> result{ uninitialized, rgbSize<color, rotate>(str) };
				rgbImpl<color, rotate>(FWD(str), result.data());
				writeStr(result);
			}
		}

		template<Hsl<f32> color, f32 rotate, $Char Char>
		static void rgbYesSeq($ConsoleSequence auto seq, auto&&...args)noexcept
		requires((...&&!$ConsoleSequence<decltype(args)>) && sizeof...(args) != 0)
		{
			using Seq = std::remove_cvref_t<decltype(seq)>;
			StringBuilderImpl<BasicString<Char>> sb{ FWD(args)... };
			if (sb.str().empty())[[unlikely]]write(seq);
			else[[likely]]
			{
				DynamicArray<Char> result{ uninitialized, rgbSize<color, rotate>(sb.str()) + Seq::size() };
				[]<usize...J>(std::index_sequence<J...>)static consteval
				{
					return [](auto* p)static{ (..., (p[J] = constant<Seq::chars[J]>)); };
				}(std::make_index_sequence<Seq::size()>{})(result.data());
				rgbImpl<color, rotate>(MOV(sb.str()), result.data() + Seq::size());
				writeStr(result);
			}
		}
		template<Hsl<f32> color, f32 rotate, $Char Char>
		static void rgbYesSeq(auto&&...)noexcept
		{
			static_assert(0, "not implemented");
		}

		template<Hsl<f32> color, f32 rotate, $Char Char, Char...c>
		static consteval auto rgbStrTString(TString<Char, c...>)noexcept
		{
			using Char2RgbConverter = decltype(makeConsoleChar2RgbConverter<color, rotate>);
			using Color = Char2RgbConverter::Color;
			static constexpr StaticString output{ [] static
			{
				StaticString<Char, sizeof...(c) * (1 + Char2RgbConverter::maxSequenceLength) + compact<cfg.append_terminal_reset ? ConsoleSequence::terminalResetSequence.size() : 0>> result;
				if constexpr(sizeof...(c))
				{
					Char* p{ result.data() };
					Color currentColor{ Color::invisible };
					(..., [&]
					{
						if (const Color nextColor{ Char2RgbConverter::operator()(c) }; nextColor != currentColor && nextColor != Color::invisible)
						{
							p = Char2RgbConverter::appendSequence(p, nextColor);
							currentColor = nextColor;
						}
						if (c != '\x18')*p++ = c;
					}());
					result.modify_size(static_cast<IndexOf<decltype(result)>>(p - result.data()));
					if constexpr(cfg.append_terminal_reset)result.append(encode<ConsoleSequence::terminalResetSequence.chars, Char>);
				}
				return result;
			}() };
			return[]<usize...I>(std::index_sequence<I...>)static consteval
			{
				return TString<Char, output[I]...>{};
			}(std::make_index_sequence<output.size()>{});
		}

	public:

		template<Hsl<f32> color, f32 rotate>
		static void rgb(auto&& arg)noexcept
		{
			using type = std::remove_cvref_t<decltype(arg)>;
			/* */if constexpr ($CharOfSizeAny<type, 1, 2>)								rgbNoSeq<color, rotate>(StringView{ &arg,1 });
			else if constexpr ($ConsoleSequence<type>)									write(type{});
			else if constexpr ($TString<type>)											write(rgbStrTString<color, rotate>(type{}));
			else if constexpr ($CArray<type> && $CharOfSizeAny<ElementOf<type>, 1, 2>)	rgbNoSeq<color, rotate>(StringView{ FWD(arg) });
			else if constexpr ($StringOfCharSizeAny<type, 1, 2>)						rgbNoSeq<color, rotate>(FWD(arg));
			else if constexpr (requires{StringView8{ FWD(arg) };})						rgbNoSeq<color, rotate>(StringView8{ FWD(arg) });
			else if constexpr (requires{StringView16{ FWD(arg) };})						rgbNoSeq<color, rotate>(StringView16{ FWD(arg) });
			else																		rgbNoSeq<color, rotate>(StringBuilder8{ FWD(arg) }.str());//todo
		}

		template<Hsl<f32> color, f32 rotate>static void rgb(auto&&...args)noexcept
		{
			/* */if constexpr(0 == sizeof...(args)){}
			else if constexpr((...&&!$ConsoleSequence<decltype(args)>))
			{
				/* */if constexpr(requires{StringBuilder8 { FWD(args)... };})rgbNoSeq<color, rotate>(StringBuilder8 { FWD(args)... }.str());
				else if constexpr(requires{StringBuilder16{ FWD(args)... };})rgbNoSeq<color, rotate>(StringBuilder16{ FWD(args)... }.str());
				else static_assert(0);
			}
			else if constexpr(requires{StringBuilder8 { FWD(args)... };})rgbYesSeq<color, rotate, c8 >(FWD(args)...);
			else if constexpr(requires{StringBuilder16{ FWD(args)... };})rgbYesSeq<color, rotate, c16>(FWD(args)...);
			else static_assert(0);
		}
		template<Hsl<f32> color, f32 rotate>static void rgbln(auto&&...args)noexcept { rgb<color, rotate>(FWD(args)..., '\n'); }
		template<Hsl<f32> color, f32 rotate, class Char, Char...Cs>static void rgbln(TString<Char, Cs...>)noexcept { rgb<color, rotate>(TString<Char, Cs..., Char{ '\n' }>{}); }

		template<Hsl<f32> color, f32 rotate>
		static bool yesOrNo(auto&&...args)noexcept
		{
			rgb<color, rotate>(FWD(args)...);
			if (const Opt<KeyId> key{ waitForKeyDown<KeyId::y, KeyId::n>() }; key && *key == KeyId::y)
			{
				rgb<color, rotate>(TS("Y\n"));
				return true;
			}
			else
			{
				rgb<color, rotate>(TS("N\n"));
				return false;
			}
		}
#define CONSOLE_RGB_PRINT(name, ...)\
		INLINE static auto     name         (auto&&...args)noexcept{ return rgb     <__VA_ARGS__>(FWD(args)...); }\
		INLINE static auto CAT(name,ln)     (auto&&...args)noexcept{ return rgbln   <__VA_ARGS__>(FWD(args)...); }\
		INLINE static auto CAT(name,YesOrNo)(auto&&...args)noexcept{ return yesOrNo <__VA_ARGS__>(FWD(args)...); }
		CONSOLE_RGB_PRINT(red   , { -0.01f, 1.f, 0.82f }, 0.06f)
		CONSOLE_RGB_PRINT(yellow, {  0.12f, 1.f, 0.82f }, 0.06f)
		CONSOLE_RGB_PRINT(green , {  0.27f, 1.f, 0.82f }, 0.06f)
		CONSOLE_RGB_PRINT(cyan  , {  0.37f, 1.f, 0.82f }, 0.06f)
		CONSOLE_RGB_PRINT(blue  , {  0.49f, 1.f, 0.82f }, 0.06f)
		CONSOLE_RGB_PRINT(indigo, {  0.61f, 1.f, 0.82f }, 0.06f)
		CONSOLE_RGB_PRINT(violet, {  0.72f, 1.f, 0.82f }, 0.06f)
#undef CONSOLE_RGB_PRINT

		template<c8 delimiter = '\n', $CharOfSizeAny<1, 2> Char, usize N>
		requires(delimiter >= 0 && delimiter < 32)
		INLINE static bool read(std::array<Char, N>& output, u32& charsRead)noexcept
		{
			constexpr u32 delimiterMask{ u32{1} << delimiter };
			STATIC_ASSERT(delimiterMask != 0);
		#if 0
			CONSOLE_READCONSOLE_CONTROL cReadControl{
				sizeof(CONSOLE_READCONSOLE_CONTROL),	//u32 nLength;
				0,										//u32 nInitialChars;
				delimiterMask,							//u32 dwCtrlWakeupMask;
				0,										//u32 dwControlKeyState;
			};
			/* */if constexpr (sizeof(Char) == 1)return ReadConsoleA(inputHandle(), output.data(), N, reinterpret_cast<DWORD*>(&charsRead), &cReadControl);
			else if constexpr (sizeof(Char) == 2)return ReadConsoleW(inputHandle(), output.data(), N, reinterpret_cast<DWORD*>(&charsRead), &cReadControl);
		#else
			typename ReadConsoleData<Char>::Info info{ N * sizeof(Char), delimiterMask };
			ReadConsoleData<Char> data{ info,output.data(), N, exePath().filename() };
			IO_STATUS_BLOCK statusBlock;
			const bool result{ NT_SUCCESS(NTDLL::NtDeviceIoControlFile(inputHandle(), nullptr, nullptr, nullptr, &statusBlock, 0x500016, &data, sizeof(data), nullptr, 0)) };
			charsRead = info.m_data.m_bufferSizeBytes / sizeof(Char);
			return result;
		#endif
		}

		template<$CharOfSizeAny<1, 2> Char, c8 delimiter = '\n', bool removeCarriageReturn = true>
		static void readString($SigAnyOf<IterationControl(const Char), void(const Char)> auto&& action)noexcept
		{
			//constexpr u32 delimiterMask{ u32{1} << delimiter };
			//STATIC_ASSERT(delimiterMask != 0);
			//CONSOLE_READCONSOLE_CONTROL cReadControl{
			//	sizeof(CONSOLE_READCONSOLE_CONTROL),	//u32 nLength;
			//	0,										//u32 nInitialChars;
			//	delimiterMask,							//u32 dwCtrlWakeupMask;
			//	0,										//u32 dwControlKeyState;
			//};
			for(;;)
			{
				std::array<Char, 1> output;
				u32 charsRead;
				//if (!Kernel32::ReadConsoleW(inputHandle(), &c, 1, &charsRead, &cReadControl))break;
				if (!read<delimiter>(output, charsRead))break;
				if (0 == charsRead)break;
				if (output[0] == delimiter)break;
				const bool shouldTakeAction{ !removeCarriageReturn || (output[0] != '\r') };
				if (shouldTakeAction)
				{
					if constexpr ($Sig<decltype(action), void(const Char)>)action(output[0]);
					else if (action(output[0]) == IterationControl::stop)break;
				}
			}
		}

		template<c8 delimiter = '\n', bool removeCarriageReturn = true>
		static String16 readString16()noexcept
		{
			String16 result;
			readString<c16, delimiter, removeCarriageReturn>([&](c16 c)LAMBDA_INLINE {result.push_back(c); });
			return result;
		}

		template<c8 delimiter = '\n', bool removeCarriageReturn = true>
		static String8 readString8()noexcept
		{
			String8 result;
			readString<c8, delimiter, removeCarriageReturn>([&](c8 c)LAMBDA_INLINE {result.push_back(c); });
			return result;
		}
	};
	STATIC_ASSERT(__is_empty(ConsoleImpl<>));
}