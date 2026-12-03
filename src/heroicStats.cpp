/*A decoupled set of functions meant for use in the entire Heroic Stats subsystem; Heroic Stats (in-game
referred to as Heroic Achievements) are a list of statistics that track the many deeds the player character
individually and the party collectively perform as the game session progresses, retrieved directly from
the player creature object. Ultimately, the update is performed in richpresence.cpp via a singular
function call.*/

#include "heroicStats.h"

#include "dao/generated/ScriptApi.h"
#include "dao/String.h"
#include "dao/Tlk.h"

#include <iomanip>
#include <sstream>
#include <array>
#include <random>

//default Image Key for if we get an unexpected invalid state
const char* STAT_ImageKey = "secret";

//implementations of helpers that don't need to be global
namespace
{

	//DAO consts
	namespace hero_stat
	{
		// Stat constants - Individual
		inline constexpr int KILLS = 1001;
		inline constexpr int TOTAL_DAMAGE_DEALT = 1002;
		inline constexpr int FRIENDLY_FIRE_DEALT = 1003;
		inline constexpr int HIGHEST_DAMAGE_DEALT = 1004;
		inline constexpr int TOTAL_DAMAGE_PERCENT = 1005;
		inline constexpr int HIT_RATE = 1006;
		inline constexpr int MOST_POWERFUL_SLAIN = 1007;
		inline constexpr int INJURIES = 1008;

		// Stat constants - Party
		inline constexpr int PARTY_KILLS = 2001;
		inline constexpr int PARTY_DAMAGE_DEALT = 2002;
		inline constexpr int MOST_POWERFUL_SLAIN_BY_PARTY = 2003;
		inline constexpr int GROUPTYPE_DEMONS = 2004;
		inline constexpr int GROUPTYPE_FANTASTICAL = 2005;
		inline constexpr int GROUPTYPE_CONSTRUCT = 2006;
		inline constexpr int GROUPTYPE_HUMANOIDS = 2007;
		inline constexpr int GROUPTYPE_DARKSPAWNS = 2008;
		inline constexpr int GROUPTYPE_ARCH_ENEMIES = 2009;
		inline constexpr int GROUPTYPE_DRACONICS = 2010;
		inline constexpr int GROUPTYPE_CORRUPTED_ANIMALS = 2011;
		inline constexpr int GROUPTYPE_VERMIN = 2012;
		inline constexpr int GROUPTYPE_ANIMALS = 2013;
		inline constexpr int STEALING_SUCCESS = 2015;
		inline constexpr int STEALING_FAILURE = 2016;
		inline constexpr int MOST_MONEY_EVER = 2017;
		inline constexpr int MONEY_SPENT = 2018;
		inline constexpr int DIALOGUES = 2019;
		inline constexpr int CODEX_ENTRIES = 2020;
		//inline constexpr int WALKED_DISTANCE_MILES = 2021;
		inline constexpr int AREAS_EXPLORED = 2022;
		inline constexpr int TOTAL_TIME_PLAYED = 2023;
		//inline constexpr int WALKED_DISTANCE_METERS = 2028;
		inline constexpr int ITEMS_CRAFTED = 2031;
	}

	// Retrieve stats, round to two digits past decimal based on if we need decimal points or not
	std::wstring GetHeroicStatValue(int iValue)
	{
		auto oHero = dao::script::api::GetHero();
		float fResult = dao::script::api::GetCreatureProperty(oHero, iValue);
		const bool bKeepDecimals =	//iValue == hero_stat::WALKED_DISTANCE_METERS ||
									//iValue == hero_stat::WALKED_DISTANCE_MILES ||
									iValue == hero_stat::TOTAL_DAMAGE_PERCENT ||
									iValue == hero_stat::HIT_RATE ||
									iValue == hero_stat::AREAS_EXPLORED;

		//preconvert meters to kilometers
		//DEPRECATED - Distance travelled is not recorded by the game.
		//if (iValue == hero_stat::WALKED_DISTANCE_METERS)
		//{
		//	fResult = fResult / 1000.0f;
		//}

		return dao::script::api::FloatToString(fResult, 18, bKeepDecimals ? 2 : 0);
	}

	//A helper to convert playtime into sensible hh:mm:ss display, as playtime is recorded in seconds
	std::string FormatDuration(float fSeconds)
	{
		auto totalSeconds = static_cast<unsigned long long>(fSeconds);

		auto hours		= totalSeconds / 3600;
		auto minutes	= (totalSeconds % 3600) / 60;
		auto seconds	= totalSeconds % 60;

		std::ostringstream stream;
		stream	<< std::setfill('0')
				<< std::setw(2) << hours << ':'
				<< std::setw(2) << minutes << ':'
				<< std::setw(2) << seconds;

		return stream.str();
	}

	//A helper to split currency values akin to how DAO displays them; essentially, D&D style
	std::string FormatCurrency(float fMoney)
	{
		auto moneySum = static_cast<unsigned long long>(fMoney);

		auto gold	= moneySum / 10000;
		auto silver = (moneySum % 10000) / 100;
		auto copper = moneySum % 100;

		std::ostringstream stream;
		stream	<< gold << "🟡 "
				<< silver << "⚪ "
				<< copper << "🟤";

		return stream.str();
	}

	std::string STAT_Kills()
	{
		STAT_ImageKey = "ach_feat_grey_warden";
		return "Kills: " + dao::Utf8(GetHeroicStatValue(hero_stat::KILLS));
	}

	std::string STAT_TotalDamageDealt()
	{
		STAT_ImageKey = "ach_feat_heavy_hitter";
		return "Damage dealt: " + dao::Utf8(GetHeroicStatValue(hero_stat::TOTAL_DAMAGE_DEALT));
	}

	std::string STAT_FriendlyFireDealt()
	{
		STAT_ImageKey = "ach_abi_elementalist";
		return "Friendly-fire damage dealt: " + dao::Utf8(GetHeroicStatValue(hero_stat::FRIENDLY_FIRE_DEALT));
	}

	std::string STAT_HighestDamageDealt()
	{
		STAT_ImageKey = "ach_feat_heavy_hitter";
		return "Greatest damage dealt: " + dao::Utf8(GetHeroicStatValue(hero_stat::HIGHEST_DAMAGE_DEALT));
	}

	std::string STAT_TotalDamagePercent()
	{
		STAT_ImageKey = "ach_feat_heavy_hitter";
		return "Contribution to party damage: " + dao::Utf8(GetHeroicStatValue(hero_stat::TOTAL_DAMAGE_PERCENT)) + "%";
	}

	std::string STAT_HitRate()
	{
		STAT_ImageKey = "ach_feat_heavy_hitter";
		return "Hit rate: " + dao::Utf8(GetHeroicStatValue(hero_stat::HIT_RATE)) + "%";
	}

	std::string STAT_MostPowerfulSlain()
	{
		auto oHero = dao::script::api::GetHero();
		auto fResult = dao::script::api::GetCreatureProperty(oHero, hero_stat::MOST_POWERFUL_SLAIN);
		auto sResult = dao::tlk::String(dao::script::api::FloatToInt(fResult));
		
		STAT_ImageKey = "ach_feat_master_warden";
		return "Most powerful foe slain: " + dao::Utf8(sResult);
	}

	std::string STAT_Injuries()
	{
		STAT_ImageKey = "ach_feat_a_big_deal";
		return "Injuries: " + dao::Utf8(GetHeroicStatValue(hero_stat::INJURIES));
	}

	std::string STAT_PartyKills()
	{
		STAT_ImageKey = "ach_feat_blight_queller";
		return "Party kills: " + dao::Utf8(GetHeroicStatValue(hero_stat::PARTY_KILLS));
	}

	std::string STAT_PartyDamageDealt()
	{
		STAT_ImageKey = "ach_feat_heavy_hitter";
		return "Damage dealt by party: " + dao::Utf8(GetHeroicStatValue(hero_stat::PARTY_DAMAGE_DEALT));
	}

	std::string STAT_MostPowerfulSlainByParty()
	{
		auto oHero = dao::script::api::GetHero();
		auto fResult = dao::script::api::GetCreatureProperty(oHero, hero_stat::MOST_POWERFUL_SLAIN_BY_PARTY);
		auto sResult = dao::tlk::String(dao::script::api::FloatToInt(fResult));

		STAT_ImageKey = "ach_feat_tactician";
		return "Most powerful foe slain by party: " + dao::Utf8(sResult);
	}

	std::string STAT_GrouptypeDemons()
	{
		STAT_ImageKey = "rage_demon";
		return "Demons and undead killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_DEMONS));
	}

	std::string STAT_GrouptypeFantastical()
	{
		STAT_ImageKey = "ach_decisive_slayer";
		return "Fantastic creatures killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_FANTASTICAL));
	}

	std::string STAT_GrouptypeConstruct()
	{
		STAT_ImageKey = "ach_prc_rockhardplace";
		return "Golems killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_CONSTRUCT));
	}

	std::string STAT_GrouptypeHumanoids()
	{
		STAT_ImageKey = "ach_stats_the_punisher";
		return "People killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_HUMANOIDS));
	}

	std::string STAT_GrouptypeDarkspawn()
	{
		STAT_ImageKey = "ach_feat_blight_queller";
		return "Darkspawn killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_DARKSPAWNS));
	}

	std::string STAT_GrouptypeArchEnemies()
	{
		STAT_ImageKey = "ach_destroyedworld";
		return "Bosses killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_ARCH_ENEMIES));
	}

	std::string STAT_GrouptypeDraconics()
	{
		STAT_ImageKey = "ach_feat_dragonslayer";
		return "Dragonkin killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_DRACONICS));
	}

	std::string STAT_GrouptypeCorruptedAnimals()
	{
		STAT_ImageKey = "cg_ico_race_corrupt";
		return "Corrupted animals killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_CORRUPTED_ANIMALS));
	}

	std::string STAT_GrouptypeVermin()
	{
		STAT_ImageKey = "portrait_37";
		return "Vermin killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_VERMIN));
	}

	std::string STAT_GrouptypeAnimals()
	{
		STAT_ImageKey = "portrait_49";
		return "Dangerous animals killed: " + dao::Utf8(GetHeroicStatValue(hero_stat::GROUPTYPE_ANIMALS));
	}

	std::string STAT_StealingSuccess()
	{
		STAT_ImageKey = "ach_stats_mugger";
		return "Stealing successes: " + dao::Utf8(GetHeroicStatValue(hero_stat::STEALING_SUCCESS));
	}

	std::string STAT_StealingFailure()
	{
		STAT_ImageKey = "ach_abi_accomplish_rog";
		return "Stealing failures: " + dao::Utf8(GetHeroicStatValue(hero_stat::STEALING_FAILURE));
	}

	std::string STAT_MostMoneyEver()
	{
		STAT_ImageKey = "ico_goldsack";
		auto oHero = dao::script::api::GetHero();
		auto fResult = dao::script::api::GetCreatureProperty(oHero, hero_stat::MOST_MONEY_EVER);

		return "Most money at once: " + FormatCurrency(fResult);
	}

	std::string STAT_MoneySpent()
	{
		STAT_ImageKey = "ico_goldsack";
		auto oHero = dao::script::api::GetHero();
		auto fResult = dao::script::api::GetCreatureProperty(oHero, hero_stat::MONEY_SPENT);
		
		return "Money spent: " + FormatCurrency(fResult);
	}

	std::string STAT_Dialogues()
	{
		STAT_ImageKey = "ach_stats_persuasive";
		return "Conversations initiated: " + dao::Utf8(GetHeroicStatValue(hero_stat::DIALOGUES));
	}

	std::string STAT_CodexEntries()
	{
		STAT_ImageKey = "ach_research_collected";
		return "Codex entries discovered: " + dao::Utf8(GetHeroicStatValue(hero_stat::CODEX_ENTRIES));
	}

	//DEPRECATED - Distance travelled is not recorded by the game.
	//std::string STAT_WalkedDistanceMiles()
	//{
	//	return "Miles traveled: " + dao::Utf8(GetHeroicStatValue(hero_stat::WALKED_DISTANCE_MILES));
	//}

	std::string STAT_AreasExplored()
	{
		STAT_ImageKey = "ach_feat_traveler";
		return "World explored: " + dao::Utf8(GetHeroicStatValue(hero_stat::AREAS_EXPLORED)) + "%";
	}

	std::string STAT_TotalTimePlayed()
	{
		STAT_ImageKey = "redcliffe_concept";
		auto oHero = dao::script::api::GetHero();
		auto fResult = dao::script::api::GetCreatureProperty(oHero, hero_stat::TOTAL_TIME_PLAYED);

		return "Time played: " + FormatDuration(fResult);
	}

	//DEPRECATED - Distance travelled is not recorded by the game.
	//std::string STAT_WalkedDistanceKilometers()
	//{
	//	return "Kilometers traveled: " + dao::Utf8(GetHeroicStatValue(hero_stat::WALKED_DISTANCE_METERS));
	//}

	std::string STAT_ItemsCrafted()
	{
		STAT_ImageKey = "ach_stats_tinkerer";
		return "Items crafted: " + dao::Utf8(GetHeroicStatValue(hero_stat::ITEMS_CRAFTED));
	}

	//array for randomizer as function pointers
	const std::array<std::string(*)(), 30> s_stats{
	&STAT_Kills,
	&STAT_TotalDamageDealt,
	&STAT_FriendlyFireDealt,
	&STAT_HighestDamageDealt,
	&STAT_TotalDamagePercent,
	&STAT_HitRate,
	&STAT_MostPowerfulSlain,
	&STAT_Injuries,
	&STAT_PartyKills,
	&STAT_PartyDamageDealt,
	&STAT_MostPowerfulSlainByParty,
	&STAT_GrouptypeDemons,
	&STAT_GrouptypeFantastical,
	&STAT_GrouptypeConstruct,
	&STAT_GrouptypeHumanoids,
	&STAT_GrouptypeDarkspawn,
	&STAT_GrouptypeArchEnemies,
	&STAT_GrouptypeDraconics,
	&STAT_GrouptypeCorruptedAnimals,
	&STAT_GrouptypeVermin,
	&STAT_GrouptypeAnimals,
	&STAT_StealingSuccess,
	&STAT_StealingFailure,
	&STAT_MostMoneyEver,
	&STAT_MoneySpent,
	&STAT_Dialogues,
	&STAT_CodexEntries,
//	&STAT_WalkedDistanceMiles,
	&STAT_AreasExplored,
	&STAT_TotalTimePlayed,
//	&STAT_WalkedDistanceKilometers,
	&STAT_ItemsCrafted
	};

}

//pulls one random Heroic Stat.
std::string STAT_Random()
{
	static std::mt19937 rng{ std::random_device{}() };

	std::uniform_int_distribution<std::size_t> distribution{
		0, s_stats.size() - 1
	};

	return s_stats[distribution(rng)]();
}
