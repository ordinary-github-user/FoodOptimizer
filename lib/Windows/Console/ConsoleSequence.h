#pragma once
#include "../../Math/Color.h"
#include "../../Math/Numeric/Clamp.h"
#include "../../Util/Concepts/Floating.h"
#include "../../Util/DataStructures/TString.h"
#include "../../Util/StaticAssert.h"
#include "../../Util/StringFormat/StringBuilder.h"
#include "../../Util/StringFormat/ToTString.h"
namespace ConsoleSequence
{
	template<c8...c>
	struct String
	{
		using Index = Compact<sizeof...(c)>;
		static constexpr FixedString<c8, sizeof...(c)> chars{ c... };
		static consteval Index size()noexcept{ return compact<sizeof...(c)>; }
		static constexpr c8 operator[](Index index)noexcept{ return chars[index]; }
	};
	template<c8...l, c8...r>consteval String<l..., r...> operator+(String<l...>, String<r...>)noexcept { return{}; }
	template<FixedString s>
	requires($Same<c8, ElementOf<decltype(s)>>)
	constexpr auto string{ [] <class T, T...I>(std::integer_sequence<T, I...>)static->String<s[I]...>
	{
		return {};
	}(std::make_integer_sequence<Compact<s.size()>, s.size()>{})};

	template<class Stream, c8...Cs>
	INLINE constexpr Stream& operator<<(Stream& os, String<Cs...>)noexcept
	requires requires{ os << TString<c8, Cs...>{}; }
	{
		os << TString<c8, Cs...>{};
		return os;
	}

	namespace details
	{
		consteval u8                        toU8   ($Floating auto x)noexcept { return static_cast<u8>(Math::clamp(x * 255., 0., 255.) + 0.5); }
		consteval Hex<u8, true, '0', false> toHexU8($Floating auto x)noexcept { return { toU8(x) }; }
	}
	template<u16 row, u16 col>requires(row <= 32767 && col <= 32767)constexpr String setCursorPosH{ string<toFString8<TS("\x1b["), row, ';', col, 'H'>> };
	template<u16 row, u16 col>requires(row <= 32767 && col <= 32767)constexpr String setCursorPosF{ string<toFString8<TS("\x1b["), row, ';', col, 'f'>> };
	template<Rgb<f32> c, u8 index>constexpr String palette_rgb           { string<toFString8<TS("\x1b]4;"), index, TS(";rgb:"),      details::toHexU8(c.r), '/', details::toHexU8(c.g), '/', details::toHexU8(c.b), '\x07'>> };//win11
	template<Rgb<f32> c>          constexpr String rgb                   { string<toFString8<TS("\x1b[38;2;"),                       details::toU8   (c.r), ';', details::toU8   (c.g), ';', details::toU8   (c.b), 'm'   >> };
	template<Rgb<f32> c>          constexpr String background_rgb        { string<toFString8<TS("\x1b]11;rgb:"),                     details::toHexU8(c.r), '/', details::toHexU8(c.g), '/', details::toHexU8(c.b), '\x07'>> };
	template<Rgb<f32> c>          constexpr String background_rgb_palette{ palette_rgb<c, 0> + string<toFString8<TS("\x1b]11;rgb:"), details::toHexU8(c.r), '/', details::toHexU8(c.g), '/', details::toHexU8(c.b), '\x07'>> };
	template<Hsl<f32> c, u8 index>constexpr String palette_hsl           { palette_rgb<c, index> };
	template<Hsl<f32> c>          constexpr String hsl                   { rgb<c> };
	template<Hsl<f32> c>          constexpr String background_hsl        { background_rgb<c> };//win11
	template<Hsl<f32> c>          constexpr String background_hsl_palette{ background_rgb_palette<c> };
	constexpr String clear                { string<"\x1b[2J">   };
	constexpr String scrollBack           { string<"\x1b[3J">   };
	constexpr String hideCursor           { string<"\x1b[?25l"> };
	constexpr String terminalResetSequence{ string<"\x1b[39m">  };
	constexpr String saveCursorPos        { string<"\x1b[s">    };
	constexpr String restoreCursorPos     { string<"\x1b[u">    };
	constexpr String superior_clear       { setCursorPosH<0,0> + clear + scrollBack };

	STATIC_ASSERT(setCursorPosH<0,0>        .chars == "\x1b[0;0H");
	STATIC_ASSERT(setCursorPosF<0,0>        .chars == "\x1b[0;0f");
	STATIC_ASSERT(setCursorPosH<123,456>    .chars == "\x1b[123;456H");
	STATIC_ASSERT(setCursorPosF<123,456>    .chars == "\x1b[123;456f");
	STATIC_ASSERT(rgb<{ 0.f, 0.f, 0.f }>    .chars == "\x1b[38;2;0;0;0m");
	STATIC_ASSERT(rgb<{ 1.f, 1.f, 1.f }>    .chars == "\x1b[38;2;255;255;255m");
	STATIC_ASSERT(rgb<{ 1.f, 0.5f, 0.f }>   .chars == "\x1b[38;2;255;128;0m");
	STATIC_ASSERT(hsl<{ 0.f, 0.f, 0.f }>    .chars == "\x1b[38;2;0;0;0m");
	STATIC_ASSERT(hsl<{ 0.f, 0.f, 1.f }>    .chars == "\x1b[38;2;255;255;255m");
	STATIC_ASSERT(hsl<{ 0.f, 1.f, 0.5f }>   .chars == "\x1b[38;2;255;0;0m");
	STATIC_ASSERT(hsl<{ 1.f/3.f, 1.f, .5f }>.chars == "\x1b[38;2;0;255;0m");
	STATIC_ASSERT(hsl<{ 2.f/3.f, 1.f, .5f }>.chars == "\x1b[38;2;0;0;255m");
	STATIC_ASSERT(hsl<{ 0.45f, 1.f, 0.82f }>.chars == "\x1b[38;2;163;255;227m");
	STATIC_ASSERT(background_rgb<{ 0.f, 0.f, 0.f }>                    .chars == "\x1b]11;rgb:00/00/00\x07");
	STATIC_ASSERT(background_rgb<{ 1.f, 1.f, 1.f }>                    .chars == "\x1b]11;rgb:ff/ff/ff\x07");
	STATIC_ASSERT(background_rgb<{ 1.f, 0.5f, 0.f }>                   .chars == "\x1b]11;rgb:ff/80/00\x07");
	STATIC_ASSERT(background_rgb<{ 1.f/255.f, 15.f/255.f, 16.f/255.f }>.chars == "\x1b]11;rgb:01/0f/10\x07");
	STATIC_ASSERT(background_hsl<{ 0.f, 0.f, 0.f }>                    .chars == "\x1b]11;rgb:00/00/00\x07");
	STATIC_ASSERT(background_hsl<{ 0.f, 0.f, 1.f }>                    .chars == "\x1b]11;rgb:ff/ff/ff\x07");
	STATIC_ASSERT(background_hsl<{ 0.f, 1.f, 0.5f }>                   .chars == "\x1b]11;rgb:ff/00/00\x07");
	STATIC_ASSERT(background_hsl<{ 1.f/3.f, 1.f, .5f }>                .chars == "\x1b]11;rgb:00/ff/00\x07");
	STATIC_ASSERT(background_hsl<{ 2.f/3.f, 1.f, .5f }>                .chars == "\x1b]11;rgb:00/00/ff\x07");
	STATIC_ASSERT(background_hsl<{ 0.45f, 1.f, 0.82f }>                .chars == "\x1b]11;rgb:a3/ff/e3\x07");
}
namespace details
{
	template<class T>constexpr bool is_console_sequence{};
	template<c8...c>constexpr bool is_console_sequence<ConsoleSequence::String<c...>>{ true };
}
template<class T>concept $ConsoleSequence = details::is_console_sequence<std::remove_cvref_t<T>>;