EverGrandeCity_GlaciasRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_GlaciasRoom_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, EverGrandeCity_GlaciasRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_GlaciasRoom_OnWarp
	.byte 0

EverGrandeCity_GlaciasRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_GlaciasRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_GlaciasRoom_EventScript_PlayerTurnNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	end

EverGrandeCity_GlaciasRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 2, EverGrandeCity_GlaciasRoom_EventScript_WalkInCloseDoor
	.2byte 0

EverGrandeCity_GlaciasRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 3
	releaseall
	end

EverGrandeCity_GlaciasRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_GLACIA, EverGrandeCity_GlaciasRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 3, EverGrandeCity_GlaciasRoom_EventScript_CloseDoor
	end

EverGrandeCity_GlaciasRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

EverGrandeCity_GlaciasRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

EverGrandeCity_GlaciasRoom_EventScript_Glacia::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_GLACIA, EverGrandeCity_GlaciasRoom_EventScript_PostBattleSpeech
	goto_if_set FLAG_GLACIA_REMATCH, EverGrandeCity_GlaciasRoom_EventScript_GlaciaRematch
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_GlaciasRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GLACIA, EverGrandeCity_GlaciasRoom_Text_Defeat
	goto EverGrandeCity_GlaciasRoom_EventScript_Defeated
	end

EverGrandeCity_GlaciasRoom_EventScript_GlaciaRematch::
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_GlaciasRoom_Text_DoublesOrSingles
	dynmultichoice 20, 8, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, EverGrandeCity_SidneysRoom_Text_Doubles, EverGrandeCity_SidneysRoom_Text_Singles
	switch VAR_RESULT
	case 0, EverGrandeCity_GlaciasRoom_EventScript_GlaciaRematch_Doubles
	case 1, EverGrandeCity_GlaciasRoom_EventScript_GlaciaRematch_Singles
	case MULTI_B_PRESSED, EverGrandeCity_SidneysRoom_EventScript_SidneyRematch_NotReady
	end

EverGrandeCity_GlaciasRoom_EventScript_GlaciaRematch_Singles::
	msgbox EverGrandeCity_GlaciasRoom_Text_IntroSpeech2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GLACIA_2_SINGLE, EverGrandeCity_GlaciasRoom_Text_Defeat2
	goto EverGrandeCity_GlaciasRoom_EventScript_Defeated
	end

EverGrandeCity_GlaciasRoom_EventScript_GlaciaRematch_Doubles::
	getpartysize
	goto_if_eq VAR_RESULT, 1, EverGrandeCity_SidneysRoom_EventScript_SidneyRematch_Doubles_CantBattle
	msgbox EverGrandeCity_GlaciasRoom_Text_IntroSpeech2, MSGBOX_DEFAULT
	trainerbattle_no_intro  TRAINER_GLACIA_2_DOUBLE, EverGrandeCity_GlaciasRoom_Text_Defeat2
	goto EverGrandeCity_GlaciasRoom_EventScript_Defeated
	end

EverGrandeCity_GlaciasRoom_EventScript_PostBattleSpeech::
	msgbox EverGrandeCity_GlaciasRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_GlaciasRoom_EventScript_Defeated::
	setflag FLAG_DEFEATED_ELITE_4_GLACIA
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox EverGrandeCity_GlaciasRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_GlaciasRoom_Text_IntroSpeech:
	.string "Bienvenue. Je suis Glacia du\n"
	.string "Conseil 4.\p"
	.string "J'ai fait le chemin jusqu'à Hoenn pour\n"
	.string "apprendre à mieux utiliser la glace.\p"
	.string "Mais je n'ai affronté que des Dresseurs\n"
	.string "et des Pokémon faibles.\p"
	.string "Et toi?\p"
	.string "Ça me ferait extrêmement plaisir de\n"
	.string "me donner à fond contre toi!$"

EverGrandeCity_GlaciasRoom_Text_DoublesOrSingles:
	.string "Rebonjour, je suis Glacia. Inutile\n"
	.string "de me présenter, tu me connais.\p"
	.string "Je n'ai pas eu de vrai défi depuis\n"
	.string "notre dernier combat.\p"
	.string "Et toi? As-tu affûté\n"
	.string "tes talents?\p"
	.string "Avant de commencer, je te laisse\n"
	.string "choisir: m'affronteras-tu en\l"
	.string "Combat Duo ou en Combat Solo?$"

EverGrandeCity_GlaciasRoom_Text_IntroSpeech2:
	.string "Rien ne me ferait plus plaisir que\n"
	.string "de tout donner contre toi!\p"
	.string "Cette fois… je vais gagner!$"

EverGrandeCity_GlaciasRoom_Text_Defeat:
	.string "Tes Pokémon et toi… Une telle chaleur\n"
	.string "se dégage de vos esprits!\p"
	.string "Ce débordement de chaleur est\n"
	.string "accablant.\p"
	.string "Je comprends pourquoi je n'ai pas\n"
	.string "réussi à vous affecter avec la glace.$"

EverGrandeCity_GlaciasRoom_Text_Defeat2:
	.string "Ta flamme brûle toujours! Et moi,\p"
	.string "me voilà encore laissée de glace…$"

EverGrandeCity_GlaciasRoom_Text_PostBattleSpeech:
	.string "Avance jusqu'à la prochaine pièce.\p"
	.string "Et là, tu comprendras pourquoi la\n"
	.string "Ligue Pokémon est si redoutable.$"
