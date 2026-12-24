#pragma once
#include "../BasicTypes.h"
#include "../Compact.h"
#include "../Concepts/Char.h"
#include "../Concepts/String.h"
#include "../DataStructures/DynamicArray.h"
#include "../DataStructures/StringSso.h"
#include "../Identity.h"
#include "../Iota.h"
#include "../Traits/Like.h"
#include "../TypeAt.h"
#include "StringBuilder.h"
//dynamic rows
//fixed   cols
template<class...>struct TableImpl;

template<$Char T, usize col_count>
using Table = std::remove_pointer_t<decltype([]<usize...I>(std::index_sequence<I...>)static -> TableImpl<T, Identity<BasicString<T>, I>...>*
{
	return {};
}(std::make_index_sequence<col_count>{}))>;

template<$Char T, $String...Cols>
requires(sizeof...(Cols) != 0 && all_same<Cols...>)
struct TableImpl<T, Cols...>
{
	using String = TYPE_AT<0, Cols...>;
	static constexpr Compact<sizeof...(Cols)> col_count{ compact<sizeof...(Cols)> };
	DynamicArray<std::array<String, col_count>> rows;
	using Row = IndexOf<decltype(rows)>;
	using Col = Compact<col_count>;

	constexpr TableImpl(auto&&...args)noexcept requires requires{ decltype(rows){args...}; }: rows{FWD(args)...}{}

	constexpr Row size()const noexcept { return rows.size(); }
	template<class Self>constexpr LikePtr<Self, std::array<String, col_count>> data(this Self&& self)noexcept { return self.rows.begin(); }
	template<class Self>constexpr LikePtr<Self, std::array<String, col_count>> begin(this Self&& self)noexcept { return self.rows.begin(); }
	template<class Self>constexpr LikePtr<Self, std::array<String, col_count>> end(this Self&& self)noexcept { return self.rows.end(); }
	template<class Self>constexpr Like<Self, std::array<String, col_count>> operator[](this Self&& self, Row index)noexcept { return static_cast<Like<Self, std::array<String, col_count>>>(FWD(self).rows[index]); }

	template<class Stream>
	friend constexpr Stream& operator<<(Stream& os, const TableImpl& table)noexcept
	{
		usize widths[col_count]{};
		for (const auto& row: table.rows)
			for (const auto iCol: iota<col_count>)
				if (row[iCol].size() > widths[iCol])
					widths[iCol] = row[iCol].size();
		for (const auto& row: table.rows)
		{
			if (&row != table.rows.data())os.put('\n');
			os.put('|');
			for (const auto iCol: iota<col_count>)
			{
				for (auto _{ widths[iCol] - row[iCol].size() }; _--;)
				os.put(' ');
				os << row[iCol];
				os.put('|');
			}
		}
		return os;
	}
};