#pragma once
#include "../../Math/Color.h"
#include "../../Util/Compact.h"
#include "ConsoleSequence.h"
namespace Windows
{
	template<$Char Char, c8...c>
	INLINE constexpr Char* terminalAppendColorSequence(Char* p, ConsoleSequence::String<c...>)noexcept
	{
		(..., (*p++ = Char{ c }));
		return p;
	}
	template<Rgb<f32> upper, Rgb<f32> other, Rgb<f32> digit, Rgb<f32> symbol>
	struct ConsoleChar2RgbConverter
	{
		enum class Color : u8{ invisible, digits, uppers, symbols, others };
		static constexpr auto maxSequenceLength{compact<Algo::max(
			ConsoleSequence::rgb<digit >.size(),
			ConsoleSequence::rgb<upper >.size(),
			ConsoleSequence::rgb<other >.size(),
			ConsoleSequence::rgb<symbol>.size()
		)>};
		using Size = std::remove_cvref_t<decltype(maxSequenceLength)>;
		template<$Char Char>
		INLINE static constexpr Color operator()(Char c)noexcept
		{
			switch (c)
			{
				case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':
					return Color::digits;
				case 'A':case 'B':case 'C':case 'D':case 'E':case 'F':case 'G':case 'H':case 'I':case 'J':case 'K':case 'L':case 'M':case 'N':case 'O':case 'P':case 'Q':case 'R':case 'S':case 'T':case 'U':case 'V':case 'W':case 'X':case 'Y':case 'Z':
					return Color::uppers;
				case '+':case '-':case '.':
				case ',':
				case '*':case '/':case '%':case '=':
				case '~':case '@':case '$':case '#':case '^':case '&':case '|':
				case '(':case ')':
				case '[':case ']':
				case '<':case '>':
				case '{':case '}':
				case ';':case ':':case '?':case '!':
				case '"':case '\'':case '\\':case '_':
					return Color::symbols;
				default:
					return (UNSIGNED(c) <= UNSIGNED(Char{ ' ' })) ? Color::invisible : Color::others;
			}
		}
		INLINE static constexpr Size sequenceSize(Color color)noexcept
		{
			switch (color)
			{
				case Color::digits: return ConsoleSequence::rgb<digit >.size();
				case Color::uppers: return ConsoleSequence::rgb<upper >.size();
				case Color::others: return ConsoleSequence::rgb<other >.size();
				case Color::symbols:return ConsoleSequence::rgb<symbol>.size();
				default:UNREACHABLE;
			}
		}
		template<$Char Char>
		INLINE static constexpr Char* appendSequence(Char* p, Color color)noexcept
		{
			switch (color)
			{
				case Color::digits: return terminalAppendColorSequence<Char>(p, ConsoleSequence::rgb<digit>);
				case Color::uppers: return terminalAppendColorSequence<Char>(p, ConsoleSequence::rgb<upper>);
				case Color::others: return terminalAppendColorSequence<Char>(p, ConsoleSequence::rgb<other>);
				case Color::symbols:return terminalAppendColorSequence<Char>(p, ConsoleSequence::rgb<symbol>);
				default:UNREACHABLE;
			}
		}
	};
    template<Hsl<f32> color, f32 rotate>
    constexpr auto makeConsoleChar2RgbConverter{ ConsoleChar2RgbConverter
	<
		color,
		color.rotated(rotate * 1.f),
		color.rotated(rotate * 2.f),
		color.rotated(rotate * 3.f)
	>{} };
}