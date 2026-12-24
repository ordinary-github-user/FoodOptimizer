#pragma once
#include "lib/Math/Numeric/IsFinite.h"
#include "lib/Math/Numeric/Pow2.h"
#include "lib/Util/Algorithm/Contain.h"
#include "lib/Util/Algorithm/Count.h"
#include "lib/Util/Algorithm/Find.h"
#include "lib/Util/Algorithm/Sort.h"
#include "lib/Util/DataStructures/DynamicArray.h"
#include "lib/Util/DataStructures/GrowableArray.h"
#include "lib/Util/DataStructures/Heap.h"
#include "lib/Util/DataStructures/OptionalImpl.h"
#include "lib/Util/DataStructures/StringSso.h"
#include "lib/Util/Macro/Lexi.h"
#include "lib/Util/NoFastMath.h"
#include "lib/Util/Sjn.h"
#include "lib/Util/StaticAssert.h"
#include "lib/Windows/Threading.h"
//todo: Food::fiber/non_fiber_carbs, Config::normalization_mode{ assume_fiber, normalize }
namespace FoodOptimizer
{
	template<$Floating T>constexpr T kcal_per_protein{ 4 };
	template<$Floating T>constexpr T kcal_per_carbs  { 4 };
	template<$Floating T>constexpr T kcal_per_fat    { 9 };
	template<$Floating T>constexpr T protein2kcal(T protein)noexcept{ return protein * kcal_per_protein<T>; }
	template<$Floating T>constexpr T carbs2kcal  (T carbs  )noexcept{ return carbs   * kcal_per_carbs  <T>; }
	template<$Floating T>constexpr T fat2kcal    (T fat    )noexcept{ return fat     * kcal_per_fat    <T>; }
	template<$Floating T>constexpr T kcal2protein(T kcal   )noexcept{ return kcal    / kcal_per_protein<T>; }
	template<$Floating T>constexpr T kcal2carbs  (T kcal   )noexcept{ return kcal    / kcal_per_carbs  <T>; }
	template<$Floating T>constexpr T kcal2fat    (T kcal   )noexcept{ return kcal    / kcal_per_fat    <T>; }
	namespace details
	{
		constexpr bool is_space(c8 c)noexcept { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
		constexpr bool is_digit(c8 c)noexcept { return '0' <= c && c <= '9'; }
		constexpr StringView8 trim(StringView8 s)noexcept
		{
			const c8* pBegin{ s.begin() };
			const c8* pEnd  { s.end()   };
			while (pBegin != pEnd && details::is_space(pBegin[0])) ++pBegin;
			while (pBegin != pEnd && details::is_space(pEnd [-1])) --pEnd;
			return { pBegin, pEnd };
		}
	}
	template
	<
		class T,
		T Min = []static{ if constexpr($Floating<T>)return -std::numeric_limits<T>::infinity(); else return std::numeric_limits<T>::lowest(); }(),
		T Max = []static{ if constexpr($Floating<T>)return +std::numeric_limits<T>::infinity(); else return std::numeric_limits<T>::max   (); }()
	>
	requires($Int<T> || $Floating<T>)
	struct Range
	{
		T min, max;
		constexpr Range& operator*=(T r)noexcept
		{
			if constexpr ($UInt<T>)
			{
				min = (r && min > Max / r) ? Max : min * r;
				max = (r && max > Max / r) ? Max : max * r;
			}
			else
			{
				min *= r;
				max *= r;
			}
			return *this;
		}
		constexpr T span()const noexcept{ return max - min; }
		constexpr bool contains(T x)const noexcept{ return min <= x && x <= max; }
		constexpr bool contains(T numerator, T denominator)const noexcept { return denominator * min <= numerator && (max == std::numeric_limits<T>::infinity() || numerator <= max * denominator); }
		constexpr T mean()const noexcept requires($Floating<T>){ return (min + max) * T(0.5); }
		template<auto...args>
		friend constexpr bool parse_impl(Range& result, Span<const c8>& input)noexcept
		{
			static constexpr auto parse{ [](const char* pBegin, const char* pEnd, T& out)static
			{
				const StringView8 trimmed{ details::trim({pBegin, pEnd}) };
				const fast_float::from_chars_result res{ fast_float::from_chars(trimmed.begin(), trimmed.end(), out) };
				return res && res.ptr == trimmed.end();
			} };
			String8 value;
			if (!Sjn::parse_impl<args...>(value, input)) [[unlikely]] return false;
			if (const c8* pColon{ value.find(':') })
			{
				if (!parse(value.begin(), pColon, result.min))[[unlikely]]return false;
				if (!parse(pColon + 1, value.end(), result.max))[[unlikely]]return false;
			}
			else
			{
				if (!parse(value.begin(), value.end(), result.min))[[unlikely]]return false;
				result.max = result.min;
			}
			return result.min <= result.max
				&& result.min >= Min
				&& result.max <= Max;
		}
	};
	template<$Floating T>
	struct Config
	{
		struct Target
		{
			Range<T, T{0}> kcal;
			Range<T, T{0}> sodium{ T{}, std::numeric_limits<T>::infinity() };
			Range<T, T{0}, T{1}> protein_ratio{ T{}, T{1} };
			Range<T, T{0}, T{1}> carbs_ratio{ T{}, T{1} };
			Range<T, T{0}, T{1}> fat_ratio{ T{}, T{1} };
			constexpr bool sjn_parse_on_finish()noexcept
			{
				if (!Math::isFinite(kcal  .max))[[unlikely]]return false;
				//if (!Math::isFinite(sodium.max))[[unlikely]]return false;
				if (protein_ratio.min + carbs_ratio.min + fat_ratio.min > T{1})[[unlikely]]return false;
				if (protein_ratio.max + carbs_ratio.max + fat_ratio.max < T{1})[[unlikely]]return false;
				return true;
			}
		};
		struct Food
		{
			struct Serving
			{
				struct Quantity
				{
					T amount;
					String8 unit;
					friend constexpr bool parse(Quantity& result, StringView8 value)noexcept
					{
						//amount = \s*[0-9]+(\.[0-9]*)?\s*
						//unit   = the rest trimmed
						const c8* pEnd{ value.end() };
						const c8* p   { value.begin() };
						while (p != pEnd && details::is_space(*p))++p;
						const c8* const pNumber{ p };
						while (p != pEnd && details::is_digit(*p))++p;
						if (p == pNumber) [[unlikely]] return false;
						if (p != pEnd && *p == '.')
						{
							++p;
							while (p != pEnd && details::is_digit(*p)) ++p;
						}
						if (!fast_float::from_chars(pNumber, p, result.amount))[[unlikely]]return false;
						result.unit = details::trim({p, pEnd});
						return true;
					}
				};
				Quantity primary;
				Opt<Quantity> secondary;
				constexpr Serving& operator/=(T r)noexcept{primary.amount /= r; if(secondary)secondary->amount /= r; return *this;}
				template<auto...args>
				friend constexpr bool parse_impl(Serving& result, Span<const c8>& input)noexcept
				{
					String8 value;
					if (!Sjn::parse_impl<args...>(value, input)) [[unlikely]] return false;
					const c8* pEnd{ value.end() };
					const c8* pSecondary{ value.begin() };
					while (pSecondary != pEnd && *pSecondary != '(')++pSecondary;
					if (!parse(result.primary, {value.begin(), pSecondary}))[[unlikely]]return false;
					if (pSecondary == pEnd)return true;
					else
					{
						++pSecondary;
						const c8* pSecondaryEnd{ pSecondary };
						while (pSecondaryEnd != pEnd && *pSecondaryEnd != ')')++pSecondaryEnd;
						if (pSecondaryEnd == pEnd)[[unlikely]]return false;//unpaired '('
						result.secondary.unchecked_emplace();
						return parse(*result.secondary, { pSecondary, pSecondaryEnd })
							&& details::trim({pSecondaryEnd + 1, pEnd}).empty();//there should not be anything other than space after ')'
					}
				}
			};
			String8 name;
			Serving serving;
			usize split{1};
			Range<usize> limit{.min{}, .max{usize(-1)}};
			T kcal;
			T sodium{};
			T protein{};
			T carbs{};
			T fat{};
			Opt<T> sugar{};
			Opt<T> saturated_fat{};
			Opt<T> unsaturated_fat{};
			Opt<T> trans_fat{};
			constexpr bool sjn_parse_on_finish()noexcept
			{
				if (protein + carbs + fat == T{} && kcal != T{})                                    [[unlikely]]return false;
				if (split   == 0)                                                                   [[unlikely]]return false;
				if (!Math::isFinite(kcal   ) || kcal    <= 0)                                       [[unlikely]]return false;
				if (!Math::isFinite(sodium ) || sodium  <  0)                                       [[unlikely]]return false;
				if (!Math::isFinite(protein) || protein <  0)                                       [[unlikely]]return false;
				if (!Math::isFinite(carbs  ) || carbs   <  0)                                       [[unlikely]]return false;
				if (!Math::isFinite(fat    ) || fat     <  0)                                       [[unlikely]]return false;
				if (sugar           && (!Math::isFinite(*sugar          ) || *sugar           < 0)) [[unlikely]]return false;
				if (saturated_fat   && (!Math::isFinite(*saturated_fat  ) || *saturated_fat   < 0)) [[unlikely]]return false;
				if (unsaturated_fat && (!Math::isFinite(*unsaturated_fat) || *unsaturated_fat < 0)) [[unlikely]]return false;
				if (trans_fat       && (!Math::isFinite(*trans_fat      ) || *trans_fat       < 0)) [[unlikely]]return false;
				serving										/= static_cast<T>(split);
				limit										*=                split ;
				kcal										/= static_cast<T>(split);
				sodium										/= static_cast<T>(split);
				protein										/= static_cast<T>(split);
				carbs										/= static_cast<T>(split);
				fat											/= static_cast<T>(split);
				if(sugar)			*sugar					/= static_cast<T>(split);
				if(saturated_fat)	*saturated_fat			/= static_cast<T>(split);
				if(unsaturated_fat)	*unsaturated_fat		/= static_cast<T>(split);
				if(trans_fat)		*trans_fat				/= static_cast<T>(split);
				const T macro_kcal{ protein2kcal(protein) + carbs2kcal(carbs) + fat2kcal(fat) };
				if (kcal > 0 && macro_kcal > 0)
				{
					const T ratio{ kcal / macro_kcal };
					protein *= ratio;
					carbs   *= ratio;
					fat     *= ratio;
					if(sugar)           *sugar           *= ratio;
					if(saturated_fat)   *saturated_fat   *= ratio;
					if(unsaturated_fat) *unsaturated_fat *= ratio;
					if(trans_fat)       *trans_fat       *= ratio;
				}
				const T trans{ trans_fat ? *trans_fat : 0 };
				if ( saturated_fat && !unsaturated_fat) unsaturated_fat.unchecked_emplace(Algo::max(T{}, fat - *saturated_fat   - trans));
				if (!saturated_fat &&  unsaturated_fat)   saturated_fat.unchecked_emplace(Algo::max(T{}, fat - *unsaturated_fat - trans));
				return true;
			}
		};
		struct PairedRatio
		{
			String8 numerator;
			String8 denominator;
			Range<T, T{0}> ratio;
			constexpr bool sjn_parse_on_finish()noexcept { return numerator != denominator; }
		};
		usize max_solution_count{1};
		Target target;
		DynamicArray<Food> foods;
		DynamicArray<PairedRatio> ratios;
		constexpr bool sjn_parse_on_finish()noexcept
		{
			if (!max_solution_count)[[unlikely]]return false;
			//check identical names
			if (!foods.empty())
			{
				DynamicArray<String8> names{ uninitialized, foods.size() };
				for (const auto i: iota_up(foods.size()))
					CTOR_CONST(names[i], foods[i].name);
				Algo::sort(names, Less{});
				for (const auto i: iota_up(foods.size() - 1))
					if (names[i] == names[i + 1])[[unlikely]]
						return false;
			}
			//check & normalize ratio names
			for (PairedRatio& ratio: ratios)
			{
				const Food* pNumerator  { Algo::find_if(foods, [&](const Food& food)LAMBDA_INLINE{ return food.name == ratio.numerator;   }) };if (!pNumerator  )[[unlikely]]return false;
				const Food* pDenominator{ Algo::find_if(foods, [&](const Food& food)LAMBDA_INLINE{ return food.name == ratio.denominator; }) };if (!pDenominator)[[unlikely]]return false;
				ratio.ratio *= static_cast<T>(pNumerator->split) / static_cast<T>(pDenominator->split);
			}
			//tighten food.limit.max
			const T max_kcal   { target.kcal.max };
			const T max_sodium { target.sodium.max };
			const T max_protein{ kcal2protein(target.kcal.max * target.protein_ratio.max) };
			const T max_carbs  { kcal2carbs  (target.kcal.max * target.carbs_ratio  .max) };
			const T max_fat    { kcal2fat    (target.kcal.max * target.fat_ratio    .max) };
			for (Food& food: foods)
			{
				if (Math::isFinite(max_kcal   ) && food.kcal   )food.limit.max = Algo::min(food.limit.max, static_cast<usize>(max_kcal    / food.kcal));
				if (Math::isFinite(max_sodium ) && food.sodium )food.limit.max = Algo::min(food.limit.max, static_cast<usize>(max_sodium  / food.sodium));
				if (Math::isFinite(max_protein) && food.protein)food.limit.max = Algo::min(food.limit.max, static_cast<usize>(max_protein / food.protein));
				if (Math::isFinite(max_carbs  ) && food.carbs  )food.limit.max = Algo::min(food.limit.max, static_cast<usize>(max_carbs   / food.carbs));
				if (Math::isFinite(max_fat    ) && food.fat    )food.limit.max = Algo::min(food.limit.max, static_cast<usize>(max_fat     / food.fat));
			}
			return true;
		}
	};
	template<$Floating T>
	struct Target//looser constraint than Config<T>::Target, used for pruning and scoring only
	{
		static constexpr T kcal_weight{ 2 };
		Range<T, T{0}> kcal;
		Range<T, T{0}> sodium;
		Range<T> protein;	//grams
		Range<T> carbs;		//grams
		Range<T> fat;		//grams
		T ideal_kcal;
		T ideal_protein;	//grams
		T ideal_carbs;		//grams
		T ideal_fat;		//grams
		constexpr Target(const Config<T>::Target& target)noexcept:
			kcal         { target.kcal },
			sodium       { target.sodium },
			protein      { .min{kcal2protein(target.kcal.min * target.protein_ratio.min)}, .max{kcal2protein(target.kcal.max * target.protein_ratio.max)} },
			carbs        { .min{kcal2carbs  (target.kcal.min * target.carbs_ratio  .min)}, .max{kcal2carbs  (target.kcal.max * target.carbs_ratio  .max)} },
			fat          { .min{kcal2fat    (target.kcal.min * target.fat_ratio    .min)}, .max{kcal2fat    (target.kcal.max * target.fat_ratio    .max)} }
		{
			const T K{ target.kcal         .mean()     };//goal kcal
			const T P{ target.protein_ratio.mean() * K };//goal protein in kcal
			const T C{ target.carbs_ratio  .mean() * K };//goal carbs   in kcal
			const T F{ target.fat_ratio    .mean() * K };//goal fat     in kcal
			//k = p + c + f (in kcal)
			//  score(p,c,f)     =   w^2(K-k)^2 +  (P-p)^2 + (C-c)^2 + (F-f)^2
			//d(score(p,c,f))/dp = -2w^2(K-k)   - 2(P-p)
			//d(score(p,c,f))/dc = -2w^2(K-k)   - 2(C-c)
			//d(score(p,c,f))/df = -2w^2(K-k)   - 2(F-f)
			//at global min of score: all 3 derivatives = 0
			//k,p,c,f at global min are the ideals
			const T Δ{ (K - P - C - F) / constant<1 + 3 * Math::sqr(kcal_weight)> };
			ideal_kcal    = K - Δ;
			ideal_protein = kcal2protein(P + constant<Math::sqr(kcal_weight)> * Δ);
			ideal_carbs   = kcal2carbs  (C + constant<Math::sqr(kcal_weight)> * Δ);
			ideal_fat     = kcal2fat    (F + constant<Math::sqr(kcal_weight)> * Δ);
		}
		//overshoot never shrinks
		constexpr T overshoot(T kcal_, T protein_, T carbs_, T fat_)const noexcept
		{
			return Math::sqr(kcal_weight * Algo::max(T{}, kcal_    - ideal_kcal    ))
				+  Math::sqr(protein2kcal (Algo::max(T{}, protein_ - ideal_protein)))
				+  Math::sqr(carbs2kcal   (Algo::max(T{}, carbs_   - ideal_carbs  )))
				+  Math::sqr(fat2kcal     (Algo::max(T{}, fat_     - ideal_fat    )));
		}
		constexpr T score(T kcal_, T protein_, T carbs_, T fat_)const noexcept
		{
			return Math::sqr(kcal_weight * (kcal_    - ideal_kcal   ))
				+  Math::sqr(protein2kcal  (protein_ - ideal_protein))
				+  Math::sqr(carbs2kcal    (carbs_   - ideal_carbs  ))
				+  Math::sqr(fat2kcal      (fat_     - ideal_fat    ));
		}
	};
	template<$Floating T>
	struct PairedRatio
	{
		usize numerator;
		usize denominator;
		Range<T, T{0}> ratio;
	};
	template<$Floating T>
	struct Serving
	{
		const Config<T>::Food* pFood;
		usize quantity;
	};
	template<$Floating T>
	struct ScoredQuantities
	{
		DynamicArray<usize> quantities;
		T score;
		DEFINE_LEXI(score)
	};
	template<$Floating T>
	struct Solution
	{
		DynamicArray<Serving<T>> servings;
		T score;
		constexpr Solution(const ScoredQuantities<T>& scored_quantities, const Config<T>& config)noexcept: servings{ uninitialized, Algo::count_if(scored_quantities.quantities, [](usize quantity)static{return 0 != quantity;}) }, score{ scored_quantities.score }
		{
			Serving<T>* p{ servings.data() };
			for (const auto i: iota_up(scored_quantities.quantities.size()))
				if (scored_quantities.quantities[i])
					CTOR_CONST_AT(p++, &config.foods[i], scored_quantities.quantities[i]);
		}
		DEFINE_LEXI(score)
		constexpr T kcal           ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) total += serving.quantity * serving.pFood->kcal   ; return total; }
		constexpr T sodium         ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) total += serving.quantity * serving.pFood->sodium ; return total; }
		constexpr T protein        ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) total += serving.quantity * serving.pFood->protein; return total; }
		constexpr T carbs          ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) total += serving.quantity * serving.pFood->carbs  ; return total; }
		constexpr T fat            ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) total += serving.quantity * serving.pFood->fat    ; return total; }
		constexpr T sugar          ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) if (serving.pFood->sugar)           total += serving.quantity * *serving.pFood->sugar          ; return total; }
		constexpr T saturated_fat  ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) if (serving.pFood->saturated_fat)   total += serving.quantity * *serving.pFood->saturated_fat  ; return total; }
		constexpr T unsaturated_fat()const noexcept{ T total{}; for (const Serving<T>& serving: servings) if (serving.pFood->unsaturated_fat) total += serving.quantity * *serving.pFood->unsaturated_fat; return total; }
		constexpr T trans_fat      ()const noexcept{ T total{}; for (const Serving<T>& serving: servings) if (serving.pFood->trans_fat)       total += serving.quantity * *serving.pFood->trans_fat      ; return total; }
		constexpr T protein_ratio  ()const noexcept{ return protein2kcal(protein()) / kcal(); }
		constexpr T carbs_ratio    ()const noexcept{ return carbs2kcal  (carbs  ()) / kcal(); }
		constexpr T fat_ratio      ()const noexcept{ return fat2kcal    (fat    ()) / kcal(); }
	};
	template<class Compare = Less, $Floating T>
	requires($Sig<Compare, bool(const Solution<T>, const Solution<T>)>)
	constexpr DynamicArray<Solution<T>> solve(Config<T>& config)noexcept
	{
		const Target<T> target{ config.target };
		Algo::stable_sort(config.foods, [](const Config<T>::Food& l, const Config<T>::Food& r)static
		{
			if (!l.limit.span() ^ !r.limit.span())return !l.limit.span();
			else                                  return l.carbs *r.kcal < r.carbs * l.kcal;
		});
		const auto min_ratio_table{ [&]($Sig<T(const typename Config<T>::Food)> auto&& numerator, $Sig<T(const typename Config<T>::Food)> auto&& denominator)
		{
			DynamicArray<T> result{ uninitialized, config.foods.size() + 1 };
			CTOR_CONST(result.back(), std::numeric_limits<T>::infinity());
			for (const auto i: reversed(iota_up(config.foods.size())))
				CTOR_CONST(result[i], Algo::min(result[i + 1], denominator(config.foods[i]) > 0 ? numerator(config.foods[i]) / denominator(config.foods[i]) : std::numeric_limits<T>::infinity()));
			return result;
		} };
		const DynamicArray<T> kcal_sodium_ratio   { min_ratio_table([](const Config<T>::Food& food)static{ return food.kcal; },    [](const Config<T>::Food& food)static{ return food.sodium;  }) };
		const DynamicArray<T> kcal_protein_ratio  { min_ratio_table([](const Config<T>::Food& food)static{ return food.kcal; },    [](const Config<T>::Food& food)static{ return food.protein; }) };
		const DynamicArray<T> kcal_carbs_ratio    { min_ratio_table([](const Config<T>::Food& food)static{ return food.kcal; },    [](const Config<T>::Food& food)static{ return food.carbs;   }) };
		const DynamicArray<T> kcal_fat_ratio      { min_ratio_table([](const Config<T>::Food& food)static{ return food.kcal; },    [](const Config<T>::Food& food)static{ return food.fat;     }) };
		const DynamicArray<T> sodium_kcal_ratio   { min_ratio_table([](const Config<T>::Food& food)static{ return food.sodium; },  [](const Config<T>::Food& food)static{ return food.kcal;    }) };
		const DynamicArray<T> sodium_protein_ratio{ min_ratio_table([](const Config<T>::Food& food)static{ return food.sodium; },  [](const Config<T>::Food& food)static{ return food.protein; }) };
		const DynamicArray<T> sodium_carbs_ratio  { min_ratio_table([](const Config<T>::Food& food)static{ return food.sodium; },  [](const Config<T>::Food& food)static{ return food.carbs;   }) };
		const DynamicArray<T> sodium_fat_ratio    { min_ratio_table([](const Config<T>::Food& food)static{ return food.sodium; },  [](const Config<T>::Food& food)static{ return food.fat;     }) };
		const DynamicArray<T> protein_sodium_ratio{ min_ratio_table([](const Config<T>::Food& food)static{ return food.protein; }, [](const Config<T>::Food& food)static{ return food.sodium;  }) };
		const DynamicArray<T> protein_kcal_ratio  { min_ratio_table([](const Config<T>::Food& food)static{ return food.protein; }, [](const Config<T>::Food& food)static{ return food.kcal;    }) };
		const DynamicArray<T> protein_carbs_ratio { min_ratio_table([](const Config<T>::Food& food)static{ return food.protein; }, [](const Config<T>::Food& food)static{ return food.carbs;   }) };
		const DynamicArray<T> protein_fat_ratio   { min_ratio_table([](const Config<T>::Food& food)static{ return food.protein; }, [](const Config<T>::Food& food)static{ return food.fat;     }) };
		const DynamicArray<T> carbs_sodium_ratio  { min_ratio_table([](const Config<T>::Food& food)static{ return food.carbs; },   [](const Config<T>::Food& food)static{ return food.sodium;  }) };
		const DynamicArray<T> carbs_kcal_ratio    { min_ratio_table([](const Config<T>::Food& food)static{ return food.carbs; },   [](const Config<T>::Food& food)static{ return food.kcal;    }) };
		const DynamicArray<T> carbs_protein_ratio { min_ratio_table([](const Config<T>::Food& food)static{ return food.carbs; },   [](const Config<T>::Food& food)static{ return food.protein; }) };
		const DynamicArray<T> carbs_fat_ratio     { min_ratio_table([](const Config<T>::Food& food)static{ return food.carbs; },   [](const Config<T>::Food& food)static{ return food.fat;     }) };
		const DynamicArray<T> fat_sodium_ratio    { min_ratio_table([](const Config<T>::Food& food)static{ return food.fat; },     [](const Config<T>::Food& food)static{ return food.sodium;  }) };
		const DynamicArray<T> fat_kcal_ratio      { min_ratio_table([](const Config<T>::Food& food)static{ return food.fat; },     [](const Config<T>::Food& food)static{ return food.kcal;    }) };
		const DynamicArray<T> fat_protein_ratio   { min_ratio_table([](const Config<T>::Food& food)static{ return food.fat; },     [](const Config<T>::Food& food)static{ return food.protein; }) };
		const DynamicArray<T> fat_carbs_ratio     { min_ratio_table([](const Config<T>::Food& food)static{ return food.fat; },     [](const Config<T>::Food& food)static{ return food.carbs;   }) };
		DynamicArray<DynamicArray<PairedRatio<T>>> ratio_table{ [&]
		{
			DynamicArray<DynamicArray<PairedRatio<T>>> result{ config.foods.size() + 1 };
			for (const auto i: iota_up(config.foods.size()))
			{
				DynamicArray<PairedRatio<T>>& bucket{ result[i + 1] };
				bucket.resize_uninitialized([&]
				{
					usize count{};//how many ratios can be checked at this exactly depth, not earlier
					for (const typename Config<T>::PairedRatio& config_ratio: config.ratios)
						if ((config.foods[i].name == config_ratio.numerator   && Algo::contain_if(Span{ config.foods.data(), config.foods.data() + i }, [&](const Config<T>::Food& food)LAMBDA_INLINE{ return food.name == config_ratio.denominator; })) ||
							(config.foods[i].name == config_ratio.denominator && Algo::contain_if(Span{ config.foods.data(), config.foods.data() + i }, [&](const Config<T>::Food& food)LAMBDA_INLINE{ return food.name == config_ratio.numerator;   })))
							++count;
					return count;
				}());
				PairedRatio<T>* p{ bucket.data() };
				for (const typename Config<T>::PairedRatio& config_ratio: config.ratios)
					/* */if (config.foods[i].name == config_ratio.numerator)
					{
						if (const typename Config<T>::Food* pDenominator{ Algo::find_if(Span{ config.foods.data(), config.foods.data() + i }, [&](const Config<T>::Food& food)LAMBDA_INLINE{ return food.name == config_ratio.denominator; }) })
							CTOR_CONST_AT(p++, i, config.foods.index_of(pDenominator), config_ratio.ratio);
					}
					else if (config.foods[i].name == config_ratio.denominator)
						if (const typename Config<T>::Food* pNumerator{ Algo::find_if(Span{ config.foods.data(), config.foods.data() + i }, [&](const Config<T>::Food& food)LAMBDA_INLINE{ return food.name == config_ratio.numerator;   }) })
							CTOR_CONST_AT(p++, config.foods.index_of(pNumerator), i, config_ratio.ratio);
			}
			return result;
		}() };
		Heap<GrowableArray<ScoredQuantities<T>>, Greater> solutions; solutions.reserve(config.max_solution_count);
		if consteval
		{
			DynamicArray<usize> current{ config.foods.size(), usize{} };
			if (config.foods.empty())[[unlikely]]
			{
				if (target.kcal.   min == T{} &&
					target.sodium. min == T{} &&
					target.protein.min == T{} &&
					target.carbs.  min == T{} &&
					target.fat.    min == T{})
					solutions.unchecked_emplace(MOV(current), target.score(T{}, T{}, T{}, T{}));
			}
			else[[likely]]
			{
				struct Frame
				{
					T kcal;
					T sodium;
					T protein;
					T carbs;
					T fat;
					usize quantity;
					usize quantity_max;//inclusive
				};
				GrowableArray<Frame> stack; stack.reserve(config.foods.size());
				stack.unchecked_emplace_back(T{}, T{}, T{}, T{}, T{}, config.foods[0].limit.min, config.foods[0].limit.max);
				while (!stack.empty())
				{
					Frame&      frame    { stack.back()     };
					const usize depth    { stack.size() - 1 };
					const T     kcal     { frame.kcal       };
					const T     sodium   { frame.sodium     };
					const T     protein  { frame.protein    };
					const T     carbs    { frame.carbs      };
					const T     fat      { frame.fat        };
					const typename Config<T>::Food& food{ config.foods[depth] };
					const T     food_kcal   { food.kcal    };
					const T     food_sodium { food.sodium  };
					const T     food_protein{ food.protein };
					const T     food_carbs  { food.carbs   };
					const T     food_fat    { food.fat     };
					while (frame.quantity <= frame.quantity_max)
					{
						const usize quantity{ frame.quantity++ };
						const T new_kcal   { kcal    + static_cast<T>(quantity) * food_kcal    };
						const T new_sodium { sodium  + static_cast<T>(quantity) * food_sodium  };
						const T new_protein{ protein + static_cast<T>(quantity) * food_protein };
						const T new_carbs  { carbs   + static_cast<T>(quantity) * food_carbs   };
						const T new_fat    { fat     + static_cast<T>(quantity) * food_fat     };
						if (solutions.size() == solutions.capacity() && target.overshoot(new_kcal, new_protein, new_carbs, new_fat) >= solutions.root().score) break;
						if (target.sodium .min > new_sodium  && target.kcal.   max - new_kcal    < (target.sodium .min - new_sodium ) * kcal_sodium_ratio   [depth + 1]) continue;
						if (target.protein.min > new_protein && target.kcal.   max - new_kcal    < (target.protein.min - new_protein) * kcal_protein_ratio  [depth + 1]) continue;
						if (target.carbs  .min > new_carbs   && target.kcal.   max - new_kcal    < (target.carbs  .min - new_carbs  ) * kcal_carbs_ratio    [depth + 1]) continue;
						if (target.fat    .min > new_fat     && target.kcal.   max - new_kcal    < (target.fat    .min - new_fat    ) * kcal_fat_ratio      [depth + 1]) continue;
						if (target.kcal   .min > new_kcal    && target.sodium .max - new_sodium  < (target.kcal   .min - new_kcal   ) * sodium_kcal_ratio   [depth + 1]) continue;
						if (target.carbs  .min > new_carbs   && target.sodium .max - new_sodium  < (target.carbs  .min - new_carbs  ) * sodium_carbs_ratio  [depth + 1]) continue;
						if (target.protein.min > new_protein && target.sodium .max - new_sodium  < (target.protein.min - new_protein) * sodium_protein_ratio[depth + 1]) continue;
						if (target.fat    .min > new_fat     && target.sodium .max - new_sodium  < (target.fat    .min - new_fat    ) * sodium_fat_ratio    [depth + 1]) continue;
						if (target.kcal   .min > new_kcal    && target.protein.max - new_protein < (target.kcal   .min - new_kcal   ) * protein_kcal_ratio  [depth + 1]) continue;
						if (target.sodium .min > new_sodium  && target.protein.max - new_protein < (target.sodium .min - new_sodium ) * protein_sodium_ratio[depth + 1]) continue;
						if (target.carbs  .min > new_carbs   && target.protein.max - new_protein < (target.carbs  .min - new_carbs  ) * protein_carbs_ratio [depth + 1]) continue;
						if (target.fat    .min > new_fat     && target.protein.max - new_protein < (target.fat    .min - new_fat    ) * protein_fat_ratio   [depth + 1]) continue;
						if (target.kcal   .min > new_kcal    && target.carbs  .max - new_carbs   < (target.kcal   .min - new_kcal   ) * carbs_kcal_ratio    [depth + 1]) continue;
						if (target.sodium .min > new_sodium  && target.carbs  .max - new_carbs   < (target.sodium .min - new_sodium ) * carbs_sodium_ratio  [depth + 1]) continue;
						if (target.protein.min > new_protein && target.carbs  .max - new_carbs   < (target.protein.min - new_protein) * carbs_protein_ratio [depth + 1]) continue;
						if (target.fat    .min > new_fat     && target.carbs  .max - new_carbs   < (target.fat    .min - new_fat    ) * carbs_fat_ratio     [depth + 1]) continue;
						if (target.kcal   .min > new_kcal    && target.fat    .max - new_fat     < (target.kcal   .min - new_kcal   ) * fat_kcal_ratio      [depth + 1]) continue;
						if (target.sodium .min > new_sodium  && target.fat    .max - new_fat     < (target.sodium .min - new_sodium ) * fat_sodium_ratio    [depth + 1]) continue;
						if (target.protein.min > new_protein && target.fat    .max - new_fat     < (target.protein.min - new_protein) * fat_protein_ratio   [depth + 1]) continue;
						if (target.carbs  .min > new_carbs   && target.fat    .max - new_fat     < (target.carbs  .min - new_carbs  ) * fat_carbs_ratio     [depth + 1]) continue;
						current[depth] = quantity;
						if ([&]LAMBDA_INLINE
							{
								for (const PairedRatio<T>& ratio: ratio_table[depth + 1])
								{
									const usize numerator  { current[ratio.numerator  ] };
									const usize denominator{ current[ratio.denominator] };
									if (!ratio.ratio.contains(static_cast<T>(numerator), static_cast<T>(denominator)))return false;//todo: epsilon
								}
								return true;
							}())
						{
							if (depth + 1 != config.foods.size())[[likely]]
							{
								const typename Config<T>::Food& next_food{ config.foods[depth + 1] };
								stack.unchecked_emplace_back(new_kcal, new_sodium, new_protein, new_carbs, new_fat, next_food.limit.min, [&]LAMBDA_INLINE
								{
									usize max{ next_food.limit.max };
									if (target.kcal   .max - new_kcal    < max * next_food.kcal   ) max = static_cast<usize>((target.kcal   .max - new_kcal   ) / next_food.kcal   );
									if (target.sodium .max - new_sodium  < max * next_food.sodium ) max = static_cast<usize>((target.sodium .max - new_sodium ) / next_food.sodium );
									if (target.protein.max - new_protein < max * next_food.protein) max = static_cast<usize>((target.protein.max - new_protein) / next_food.protein);
									if (target.carbs  .max - new_carbs   < max * next_food.carbs  ) max = static_cast<usize>((target.carbs  .max - new_carbs  ) / next_food.carbs  );
									if (target.fat    .max - new_fat     < max * next_food.fat    ) max = static_cast<usize>((target.fat    .max - new_fat    ) / next_food.fat    );
									return max;
								}());
								break;
							}
							else[[unlikely]]if (target.sodium.contains(new_sodium) &&
												(
													(target.kcal.min == T{} && new_kcal == T{}) ||
													(
														target.kcal                .contains(new_kcal)                             &&
														config.target.protein_ratio.contains(protein2kcal(new_protein) / new_kcal) &&
														config.target.carbs_ratio  .contains(carbs2kcal  (new_carbs  ) / new_kcal) &&
														config.target.fat_ratio    .contains(fat2kcal    (new_fat    ) / new_kcal)
													)
												))
							{
								const T score{ target.score(new_kcal, new_protein, new_carbs, new_fat) };
								/* */if (solutions.size() < config.max_solution_count)[[unlikely]]solutions.unchecked_emplace(current, score);
								else if (solutions.root().score > score)              [[unlikely]]solutions.replace_root     (current, score);
							}
						}
					}
					if (stack.size() == depth + 1)//pop if nothing was pushed
						stack.pop_back();
				}
			}
		}
		else
		{
			PRAGMA_GCC(GCC diagnostic push);PRAGMA_GCC(GCC diagnostic ignored "-Winterference-size");
			if (config.foods.empty())[[unlikely]]
			{
				if (target.kcal.   min == T{} &&
					target.sodium. min == T{} &&
					target.protein.min == T{} &&
					target.carbs.  min == T{} &&
					target.fat.    min == T{})
					solutions.unchecked_emplace(DynamicArray<usize>{ config.foods.size(), usize{} }, target.score(T{}, T{}, T{}, T{}));
			}
			else[[likely]]
			{
				struct Frame
				{
					T kcal;
					T sodium;
					T protein;
					T carbs;
					T fat;
					usize quantity;
					usize quantity_max;//inclusive
				};
				struct Task
				{
					DynamicArray<usize> quantities;
					usize max;//inclusive max food quantity this level
					usize level;
				};
				SpinLock lock;//for solutions access
				Aligned<std::atomic<T>, std::hardware_destructive_interference_size> score_cutoff{ std::numeric_limits<T>::infinity() };//solutions.root().score: (score_cutoff == inf) means solutions not full
				parallel_work
				(
					[&]LAMBDA_INLINE
					{
						Task task
						{
							.quantities{ config.foods.size(), usize{} },
							.max{ config.foods[0].limit.max },
							.level{}
						};
						task.quantities[0] = config.foods[0].limit.min;
						return task;
					}(),
					[&](Task&& task, auto&& ctx)LAMBDA_INLINE
					{
						GrowableArray<Frame> stack; stack.reserve(config.foods.size() - task.level);
						T prefix_kcal{};
						T prefix_sodium{};
						T prefix_protein{};
						T prefix_carbs{};
						T prefix_fat{};
						for (const auto i: iota_up(task.level))
						{
							prefix_kcal    += task.quantities[i] * config.foods[i].kcal;
							prefix_sodium  += task.quantities[i] * config.foods[i].sodium;
							prefix_protein += task.quantities[i] * config.foods[i].protein;
							prefix_carbs   += task.quantities[i] * config.foods[i].carbs;
							prefix_fat     += task.quantities[i] * config.foods[i].fat;
						}
						stack.unchecked_emplace_back(prefix_kcal, prefix_sodium, prefix_protein, prefix_carbs, prefix_fat, task.quantities[task.level], task.max);
						while (!stack.empty())
						{
							if (ctx.has_idle())
								for (const auto iStack: iota_up(stack.size() - 1))
									if (Frame& frame{ stack[iStack] }; frame.quantity <= frame.quantity_max)
									{
										const usize depth{ task.level + iStack };
										const typename Config<T>::Food& food{ config.foods[depth] };
										if (target.kcal.max    < frame.kcal    + static_cast<T>(frame.quantity) * food.kcal    ||
											target.sodium.max  < frame.sodium  + static_cast<T>(frame.quantity) * food.sodium  ||
											target.protein.max < frame.protein + static_cast<T>(frame.quantity) * food.protein ||
											target.carbs.max   < frame.carbs   + static_cast<T>(frame.quantity) * food.carbs   ||
											target.fat.max     < frame.fat     + static_cast<T>(frame.quantity) * food.fat)
										{
											frame.quantity_max = frame.quantity - 1;
											continue;
										}
										if (ctx.has_idle() && ctx.try_emplace([&]LAMBDA_INLINE
											{
												auto quantities{ task.quantities };
												quantities[depth] = frame.quantity;
												return quantities;
											}(),
											frame.quantity_max,
											depth)) [[likely]]
											frame.quantity_max = frame.quantity - 1;
										else [[unlikely]]
											break;
									}
							Frame&      frame    { stack.back()                  };
							const usize depth    { stack.size() + task.level - 1 };
							const T     kcal     { frame.kcal                    };
							const T     sodium   { frame.sodium                  };
							const T     protein  { frame.protein                 };
							const T     carbs    { frame.carbs                   };
							const T     fat      { frame.fat                     };
							const typename Config<T>::Food& food{ config.foods[depth] };
							const T     food_kcal     { food.kcal    };
							const T     food_sodium   { food.sodium  };
							const T     food_protein  { food.protein };
							const T     food_carbs    { food.carbs   };
							const T     food_fat      { food.fat     };
							while (frame.quantity <= frame.quantity_max)
							{
								const usize quantity{ frame.quantity++ };
								const T new_kcal   { kcal    + static_cast<T>(quantity) * food_kcal    };
								const T new_sodium { sodium  + static_cast<T>(quantity) * food_sodium  };
								const T new_protein{ protein + static_cast<T>(quantity) * food_protein };
								const T new_carbs  { carbs   + static_cast<T>(quantity) * food_carbs   };
								const T new_fat    { fat     + static_cast<T>(quantity) * food_fat     };
								if (const T cutoff{ score_cutoff->load(std::memory_order_relaxed) }; cutoff != std::numeric_limits<T>::infinity() && target.overshoot(new_kcal, new_protein, new_carbs, new_fat) >= cutoff) break;
								if (target.sodium .min > new_sodium  && target.kcal.   max - new_kcal    < (target.sodium .min - new_sodium ) * kcal_sodium_ratio   [depth + 1]) continue;
								if (target.protein.min > new_protein && target.kcal.   max - new_kcal    < (target.protein.min - new_protein) * kcal_protein_ratio  [depth + 1]) continue;
								if (target.carbs  .min > new_carbs   && target.kcal.   max - new_kcal    < (target.carbs  .min - new_carbs  ) * kcal_carbs_ratio    [depth + 1]) continue;
								if (target.fat    .min > new_fat     && target.kcal.   max - new_kcal    < (target.fat    .min - new_fat    ) * kcal_fat_ratio      [depth + 1]) continue;
								if (target.kcal   .min > new_kcal    && target.sodium .max - new_sodium  < (target.kcal   .min - new_kcal   ) * sodium_kcal_ratio   [depth + 1]) continue;
								if (target.carbs  .min > new_carbs   && target.sodium .max - new_sodium  < (target.carbs  .min - new_carbs  ) * sodium_carbs_ratio  [depth + 1]) continue;
								if (target.protein.min > new_protein && target.sodium .max - new_sodium  < (target.protein.min - new_protein) * sodium_protein_ratio[depth + 1]) continue;
								if (target.fat    .min > new_fat     && target.sodium .max - new_sodium  < (target.fat    .min - new_fat    ) * sodium_fat_ratio    [depth + 1]) continue;
								if (target.kcal   .min > new_kcal    && target.protein.max - new_protein < (target.kcal   .min - new_kcal   ) * protein_kcal_ratio  [depth + 1]) continue;
								if (target.sodium .min > new_sodium  && target.protein.max - new_protein < (target.sodium .min - new_sodium ) * protein_sodium_ratio[depth + 1]) continue;
								if (target.carbs  .min > new_carbs   && target.protein.max - new_protein < (target.carbs  .min - new_carbs  ) * protein_carbs_ratio [depth + 1]) continue;
								if (target.fat    .min > new_fat     && target.protein.max - new_protein < (target.fat    .min - new_fat    ) * protein_fat_ratio   [depth + 1]) continue;
								if (target.kcal   .min > new_kcal    && target.carbs  .max - new_carbs   < (target.kcal   .min - new_kcal   ) * carbs_kcal_ratio    [depth + 1]) continue;
								if (target.sodium .min > new_sodium  && target.carbs  .max - new_carbs   < (target.sodium .min - new_sodium ) * carbs_sodium_ratio  [depth + 1]) continue;
								if (target.protein.min > new_protein && target.carbs  .max - new_carbs   < (target.protein.min - new_protein) * carbs_protein_ratio [depth + 1]) continue;
								if (target.fat    .min > new_fat     && target.carbs  .max - new_carbs   < (target.fat    .min - new_fat    ) * carbs_fat_ratio     [depth + 1]) continue;
								if (target.kcal   .min > new_kcal    && target.fat    .max - new_fat     < (target.kcal   .min - new_kcal   ) * fat_kcal_ratio      [depth + 1]) continue;
								if (target.sodium .min > new_sodium  && target.fat    .max - new_fat     < (target.sodium .min - new_sodium ) * fat_sodium_ratio    [depth + 1]) continue;
								if (target.protein.min > new_protein && target.fat    .max - new_fat     < (target.protein.min - new_protein) * fat_protein_ratio   [depth + 1]) continue;
								if (target.carbs  .min > new_carbs   && target.fat    .max - new_fat     < (target.carbs  .min - new_carbs  ) * fat_carbs_ratio     [depth + 1]) continue;
								task.quantities[depth] = quantity;
								if ([&]LAMBDA_INLINE
									{
										for (const PairedRatio<T>& ratio: ratio_table[depth + 1])
										{
											const usize numerator  { task.quantities[ratio.numerator  ] };
											const usize denominator{ task.quantities[ratio.denominator] };
											if (!ratio.ratio.contains(static_cast<T>(numerator), static_cast<T>(denominator)))return false;//todo: epsilon
										}
										return true;
									}())
								{
									if (depth + 1 != config.foods.size())[[likely]]
									{
										const typename Config<T>::Food& next_food{ config.foods[depth + 1] };
										stack.unchecked_emplace_back(new_kcal, new_sodium, new_protein, new_carbs, new_fat, next_food.limit.min, [&]LAMBDA_INLINE
										{
											usize max{ next_food.limit.max };
											if (target.kcal   .max - new_kcal    < max * next_food.kcal   ) max = static_cast<usize>((target.kcal   .max - new_kcal   ) / next_food.kcal   );
											if (target.sodium .max - new_sodium  < max * next_food.sodium ) max = static_cast<usize>((target.sodium .max - new_sodium ) / next_food.sodium );
											if (target.protein.max - new_protein < max * next_food.protein) max = static_cast<usize>((target.protein.max - new_protein) / next_food.protein);
											if (target.carbs  .max - new_carbs   < max * next_food.carbs  ) max = static_cast<usize>((target.carbs  .max - new_carbs  ) / next_food.carbs  );
											if (target.fat    .max - new_fat     < max * next_food.fat    ) max = static_cast<usize>((target.fat    .max - new_fat    ) / next_food.fat    );
											return max;
										}());
										break;
									}
									else[[unlikely]]if (target.sodium.contains(new_sodium) &&
														(
															(target.kcal.min == T{} && new_kcal == T{}) ||
															(
																target.kcal                .contains(new_kcal)                             &&
																config.target.protein_ratio.contains(protein2kcal(new_protein) / new_kcal) &&
																config.target.carbs_ratio  .contains(carbs2kcal  (new_carbs  ) / new_kcal) &&
																config.target.fat_ratio    .contains(fat2kcal    (new_fat    ) / new_kcal)
															)
														))
									{
										const T score{ target.score(new_kcal, new_protein, new_carbs, new_fat) };
										if (const T cutoff{ score_cutoff->load(std::memory_order_relaxed) }; cutoff == std::numeric_limits<T>::infinity() || score < cutoff)[[unlikely]]
										{
											lock.lock();
											if (solutions.size() < solutions.capacity())[[unlikely]]
											{
												solutions.unchecked_emplace(task.quantities, score);
												if (solutions.size() == solutions.capacity())
													score_cutoff->store(solutions.root().score, std::memory_order_relaxed);
											}
											else if (solutions.root().score > score)[[unlikely]]
											{
												solutions.replace_root(task.quantities, score);
												score_cutoff->store(solutions.root().score, std::memory_order_relaxed);
											}
											lock.unlock();
										}
									}
								}
							}
							if (stack.size() + task.level == depth + 1)//pop if nothing was pushed
								stack.pop_back();
						}
					}
				);
			}
			PRAGMA_GCC(GCC diagnostic pop);
		}
		DynamicArray<Solution<T>> result{ uninitialized, solutions.size() };
		Solution<T>* p{ result.data() };
		for (const ScoredQuantities<T>& scored_quantities: solutions)
			CTOR_CONST_AT(p++, scored_quantities, config);
		Algo::stable_sort(result, Compare{});
		return result;
	}
	namespace tests
	{
		using T = f64;
		constexpr Sjn::ParsingOptions parseOpts{ .RollBackOnFail = 0, .Comment = 1, .KeyVerify = 1, .SlashU = 0, .AllowUnknowns = 0, .AllowMissing = 1, .WtfVerify = 1 };
		consteval bool fail(StringView8 input)noexcept
		{
			Config<T> config;
			return !Sjn::parse<parseOpts>(config, input);
		}
		consteval bool success(usize expected_solution_count, StringView8 input)noexcept
		{
			Config<T> config;
			if(!Sjn::parse<parseOpts>(config, input))return false;
			const DynamicArray<Solution<T>> solutions{ solve(config) };
			if (solutions.size() != expected_solution_count)return false;
			return true;
		}
		STATIC_ASSERT(fail(R"sjn({
			max_solution_count:10,
			target
			{
				kcal         "0 : 0"
				sodium       "0 : 0"
				protein_ratio"1 : 1"
				carbs_ratio  "1 : 1"
				fat_ratio    "1 : 1"
				//protein_ratio.min + carbs_ratio.min + fat_ratio.min > 1
			}
			foods[]
			ratios[]
		})sjn"));
		STATIC_ASSERT(fail(R"sjn({
			max_solution_count:10,
			target
			{
				kcal         "0 : 0"
				sodium       "0 : 0"
				protein_ratio"0 : 0.3"
				carbs_ratio  "0 : 0.3"
				fat_ratio    "0 : 0.3"
				//protein_ratio.max + carbs_ratio.max + fat_ratio.max < 1
			}
			foods[]
			ratios[]
		})sjn"));
		STATIC_ASSERT(fail(R"sjn({
			max_solution_count:10,
			target
			{
				kcal         "0 : 0"
				sodium       "0 : 0"
				protein_ratio"0 : 1"
				carbs_ratio  "0 : 1"
				fat_ratio    "0 : 1"
			}
			foods
			[
				{name"a", limit"1: 10" serving"1 unit", kcal: 10, protein: 1}
				{name"b", limit"1: 10" serving"1 unit", kcal: 10,            carbs: 1}
			]
			ratios
			[
				{ numerator"a" denominator"c" ratio"0:0.5" }//denominator "c" does not exist in foods
			]
		})sjn"));
		STATIC_ASSERT(fail(R"sjn({
			max_solution_count:10,
			target
			{
				kcal         "0 : 0"
				sodium       "0 : 0"
				protein_ratio"0 : 1"
				carbs_ratio  "0 : 1"
				fat_ratio    "0 : 1"
			}
			foods
			[
				{name"a", limit"1: 10" serving"1 unit", kcal: 10, protein: 1}
				{name"b", limit"1: 10" serving"1 unit", kcal: 10,            carbs: 1}
			]
			ratios
			[
				{ numerator"a" denominator"a" ratio"0:0.5" }//numerator == denominator
			]
		})sjn"));
		STATIC_ASSERT(success(1, R"sjn({
			max_solution_count:10,
			target
			{
				kcal         "0 : 0"
				sodium       "0 : inf"
				protein_ratio"0 : 1"
				carbs_ratio  "0 : 1"
				fat_ratio    "0 : 1"
			}
			foods[]
			ratios[]
		})sjn"));
		STATIC_ASSERT(success(10, R"sjn({
			max_solution_count:100000,
			target
			{
				kcal         "10 : 100"
				sodium       "0  : inf"
				protein_ratio"0  : 1"
				carbs_ratio  "0  : 1"
				fat_ratio    "0  : 1"
			}
			foods
			[
				{name"a", serving"1 unit", kcal: 10, protein: 1}
			]
			ratios[]
		})sjn"));
		STATIC_ASSERT(success(5, R"sjn({
			max_solution_count:100000,
			target
			{
				kcal         "10  : 100"
				sodium       "0   : inf"
				protein_ratio"0.5 : 1"
				carbs_ratio  "0.5 : 1"
				fat_ratio    "0   : 1"
			}
			foods
			[
				{name"a", serving"1 unit", kcal: 10, protein: 1}
				{name"b", serving"1 unit", kcal: 10,            carbs: 1}
			]
			ratios[]
		})sjn"));
		STATIC_ASSERT(success(1, R"sjn({
			max_solution_count:100000,
			target
			{
				kcal         "10  : 100"
				sodium       "0   : inf"
				protein_ratio"0.5 : 1"
				carbs_ratio  "0.5 : 1"
				fat_ratio    "0   : 1"
			}
			foods
			[
				{name"a", limit"1" serving"1 unit", kcal: 10, protein: 1}
				{name"b", limit"1" serving"1 unit", kcal: 10,            carbs: 1}
			]
			ratios[]
		})sjn"));
		STATIC_ASSERT(success(4, R"sjn({
			max_solution_count:100,
			target
			{
				kcal         "10  : 100"
				sodium       "0   : inf"
				protein_ratio"0.3 : 1"
				carbs_ratio  "0.3 : 1"
				fat_ratio    "0   : 1"
			}
			foods
			[
				{name"a", limit"1: 10" serving"1 unit", kcal: 10, protein: 1}
				{name"b", limit"1: 10" serving"1 unit", kcal: 10,            carbs: 1}
			]
			ratios
			[
				{ numerator"a" denominator"b" ratio"0:0.5" }
			]
		})sjn"));
		STATIC_ASSERT(success(2, R"sjn({
			max_solution_count:100,
			target
			{
				kcal         "10 : 20"
				sodium       "0  : inf"
				protein_ratio"0  : 1"
				carbs_ratio  "0  : 1"
				fat_ratio    "0  : 1"
			}
			foods
			[
				{name"a", limit"1"   serving"1 unit", kcal: 10, protein: 1}
				{name"b", limit"0:1" serving"1 unit", kcal: 10,            carbs: 1}
			]
			ratios
			[
				{ numerator"a" denominator"b" ratio"0:inf" }
			]
		})sjn"));
		STATIC_ASSERT(success(0, R"sjn({
			max_solution_count:10,
			target
			{
				kcal         "0 : 0"
				sodium       "1 : inf"
				protein_ratio"0 : 1"
				carbs_ratio  "0 : 1"
				fat_ratio    "0 : 1"
			}
			foods[]
			ratios[]
		})sjn"));
		STATIC_ASSERT(success(26, R"sjn({
			max_solution_count:100,
			target
			{
				kcal         "0  : 50"
				sodium       "50 : 100"
				protein_ratio"0  : 1"
				carbs_ratio  "0  : 1"
				fat_ratio    "0  : 1"
			}
			foods
			[
				{name"a", split:2, serving"2 unit", kcal: 20, sodium: 60, protein: 1}
				{name"b",          serving"1 unit", kcal: 10, sodium: 25,            carbs: 1}
				{name"c",          serving"1 unit", kcal: 10,                                 fat: 1}
			]
			ratios[]
		})sjn"));
	}
}