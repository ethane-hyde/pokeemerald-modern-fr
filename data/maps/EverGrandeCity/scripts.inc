EverGrandeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	.byte 0

EverGrandeCity_OnTransition:
	callnative ChangeEncounterTable
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

EverGrandeCity_EventScript_VictoryRoadSign::
	msgbox EverGrandeCity_Text_EnteringVictoryRoad, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_CitySign::
	msgbox EverGrandeCity_Text_CitySign, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_PokemonLeagueSign::
	msgbox EverGrandeCity_Text_EnteringPokemonLeague, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_SetVisitedEverGrande::
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setvar VAR_TEMP_1, 1
	end

EverGrandeCity_Text_EnteringVictoryRoad:
	.string "Debut DE LA Route Victoire$"

EverGrandeCity_Text_EnteringPokemonLeague:
	.string "Entree DE LA Ligue Pokémon\n"
	.string "Droit Devant$"

EverGrandeCity_Text_CitySign:
	.string "Éternara\p"
	.string "“Le paradis des fleurs, de la mer et\n"
	.string "des Pokémon.”$"

