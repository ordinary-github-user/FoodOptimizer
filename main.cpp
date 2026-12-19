#include "lib/Util/StringFormat/Table.h"
#include "lib/Windows/CommandLine.h"
#include "lib/Windows/Console/CliConsole.h"
#include "lib/Windows/File/File.h"
#include "lib/Windows/File/SuperiorMonitor.h"
#include "FoodOptimizer.h"
constexpr Sjn::ParsingOptions parseOpts{ .RollBackOnFail = 0, .Comment = 1, .KeyVerify = 1, .SlashU = 0, .AllowUnknowns = 0, .AllowMissing = 1, .WtfVerify = 1 };
constexpr Sjn::PrintingOptions printOpts{ .Pack = 0,.EnumFlagName = 0,.EnumFlagFields = 1 };
static_assert(is_compatible<parseOpts, printOpts>);
Windows::CliConsole console;
using CfgMonitor = SuperiorFileMonitor<Windows::DynamicFileMonitor<Windows::NtPath>>;
INLINE bool impl(CfgMonitor& cfgMonitor)noexcept
{
	using T = f64;
	switch(cfgMonitor.update(TimePointDiff::seconds(0.1)))
	{
		case CfgMonitor::Status::no_access:
		{
			console.redln(ConsoleSequence::superior_clear, TS("no access: "), cfgMonitor.path());
			return false;
		}
		case CfgMonitor::Status::modified: break;
		default:return true;
	}
	const DynamicArray<u8>& chars{ cfgMonitor.bytes() };
	const u8* pBegin{ chars.data() + ((chars.size() >= 3 && byte_pattern_simd_preload<"EF BB BF">.match(chars.data())) ? u8{3} : u8{0}) };
	const u8* pEnd{ chars.end() };
	FoodOptimizer::Config<T> config;
	if (!Sjn::parse<parseOpts>(config, Span{ pBegin, pEnd })) [[unlikely]]
	{
		console.redln(ConsoleSequence::superior_clear, TS("failed to parse config\n"), StringView{ (const c8*)pBegin, (const c8*)pEnd });
		return false;
	}
	// StringBuilder8 sb;
	// Sjn::print<printOpts>(sb, config);
	// console.greenln(sb.str());
	const TimePoint start{ TimePoint::now() };
	const DynamicArray<FoodOptimizer::Solution<T>> solutions{ FoodOptimizer::solve<Greater>(config) };
	const TimePoint finish{ TimePoint::now() };
	console.blueln(ConsoleSequence::superior_clear, TS("Found "), solutions.size(), TS(" solutions in "), Duration{ finish - start }.toMilliseconds(), TS("ms"));
	for (const FoodOptimizer::Solution<T>& solution: solutions)
	{
		Table<c8, 11> table{ usize{ solution.servings.size() + 2 } };
		auto* pRow{ table.data() };
		(*pRow)[0] = StringBuilder8{ TS("Solution["), solutions.index_of(solution), TS("] = "), solution.score }.str();
		(*pRow)[1] = FixedString{ "amount" };
		(*pRow)[2] = FixedString{ "kcal" };
		(*pRow)[3] = FixedString{ "sodium" };
		(*pRow)[4] = FixedString{ "protein" };
		(*pRow)[5] = FixedString{ "carbs" };
		(*pRow)[6] = FixedString{ "fat" };
		(*pRow)[7] = FixedString{ "sugar" };
		(*pRow)[8] = FixedString{ "fat sat" };
		(*pRow)[9] = FixedString{ "fat unsat" };
		(*pRow)[10]= FixedString{ "fat trans" };
		++pRow;
		(*pRow)[0] = FixedString{ "total" };
		// (*pRow)[1] = FixedString{ "" };
		(*pRow)[2] = StringBuilder8{ flt<1>(solution.kcal()) }.str();
		(*pRow)[3] = StringBuilder8{ flt<1>(solution.sodium()) }.str();
		(*pRow)[4] = StringBuilder8{ '(', flt<1, 5>(solution.protein_ratio() * 100.f), TS("%) "), flt<1>(solution.protein()) }.str();
		(*pRow)[5] = StringBuilder8{ '(', flt<1, 5>(solution.carbs_ratio()   * 100.f), TS("%) "), flt<1>(solution.carbs  ()) }.str();
		(*pRow)[6] = StringBuilder8{ '(', flt<1, 5>(solution.fat_ratio()     * 100.f), TS("%) "), flt<1>(solution.fat    ()) }.str();
		(*pRow)[7] = StringBuilder8{ flt<1>(solution.sugar          ()) }.str();
		(*pRow)[8] = StringBuilder8{ flt<1>(solution.saturated_fat  ()) }.str();
		(*pRow)[9] = StringBuilder8{ flt<1>(solution.unsaturated_fat()) }.str();
		(*pRow)[10]= StringBuilder8{ flt<1>(solution.trans_fat      ()) }.str();
		++pRow;
		for (const FoodOptimizer::Serving<T>& serving: solution.servings)
		{
			(*pRow)[0] = serving.pFood->name;
			StringBuilder8 unit;
			unit << serving.quantity * serving.pFood->serving.primary.amount << ' ' << serving.pFood->serving.primary.unit;
			if (serving.pFood->serving.secondary)
			{
				unit << FixedString{ " (" };
				unit << serving.quantity * serving.pFood->serving.secondary->amount << ' ' << serving.pFood->serving.secondary->unit;
				unit << ')';
			}
			(*pRow)[1] = MOV(unit.str());
			(*pRow)[2] = StringBuilder8{ flt<1>(serving.pFood->kcal    * serving.quantity) }.str();
			(*pRow)[3] = StringBuilder8{ flt<1>(serving.pFood->sodium  * serving.quantity) }.str();
			(*pRow)[4] = StringBuilder8{ flt<1>(serving.pFood->protein * serving.quantity) }.str();
			(*pRow)[5] = StringBuilder8{ flt<1>(serving.pFood->carbs   * serving.quantity) }.str();
			(*pRow)[6] = StringBuilder8{ flt<1>(serving.pFood->fat     * serving.quantity) }.str();
			if (serving.pFood->sugar)			(*pRow)[7] = StringBuilder8{ flt<1>(*serving.pFood->sugar			 * serving.quantity) }.str();
			if (serving.pFood->saturated_fat)	(*pRow)[8] = StringBuilder8{ flt<1>(*serving.pFood->saturated_fat	 * serving.quantity) }.str();
			if (serving.pFood->unsaturated_fat)	(*pRow)[9] = StringBuilder8{ flt<1>(*serving.pFood->unsaturated_fat	 * serving.quantity) }.str();
			if (serving.pFood->trans_fat)		(*pRow)[10]= StringBuilder8{ flt<1>(*serving.pFood->trans_fat		 * serving.quantity) }.str();
			++pRow;
		}
		console.greenln(table);
	}
	return true;
}
int main()
{
	Windows::DosPath path;
	if (!Sca::parse(path, commandline()))
		path = Windows::exeDir() / TS("config.sjn");
	CfgMonitor cfgMonitor;
	if (!cfgMonitor.init(path))
	{
		console.red(TS("Failed to init config file monitor: "), path, TS("\nPress space to continue . . . "));
		console.waitForKeyDown<KeyId::space, KeyId::esc>();
	}
	else for(;;)
		impl(cfgMonitor);
}