EverGrandeCity_PhoebesRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, EverGrandeCity_PhoebesRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_PhoebesRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_PhoebesRoom_OnFrame
	.byte 0

EverGrandeCity_PhoebesRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_PhoebesRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_PhoebesRoom_EventScript_PlayerTurnNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	end

EverGrandeCity_PhoebesRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 1, EverGrandeCity_PhoebesRoom_EventScript_WalkInCloseDoor
	.2byte 0

EverGrandeCity_PhoebesRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 2
	releaseall
	end

EverGrandeCity_PhoebesRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_PHOEBE, EverGrandeCity_PhoebesRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 2, EverGrandeCity_PhoebesRoom_EventScript_CloseDoor
	end

EverGrandeCity_PhoebesRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

EverGrandeCity_PhoebesRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

EverGrandeCity_PhoebesRoom_EventScript_Phoebe::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_PHOEBE, EverGrandeCity_PhoebesRoom_EventScript_PostBattleSpeech
	goto_if_set FLAG_PHOEBE_REMATCH, EverGrandeCity_PhoebesRoom_EventScript_PhoebeRematch
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_PhoebesRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PHOEBE, EverGrandeCity_PhoebesRoom_Text_Defeat
	goto EverGrandeCity_PhoebesRoom_EventScript_Defeated
	end

EverGrandeCity_PhoebesRoom_EventScript_PhoebeRematch::
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_PhoebesRoom_Text_IntroSpeech_DoublesOrSingles
	dynmultichoice 20, 8, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, EverGrandeCity_SidneysRoom_Text_Doubles, EverGrandeCity_SidneysRoom_Text_Singles
	switch VAR_RESULT
	case 0, EverGrandeCity_PhoebesRoom_EventScript_PhoebeRematch_Doubles
	case 1, EverGrandeCity_PhoebesRoom_EventScript_PhoebeRematch_Singles
	case MULTI_B_PRESSED, EverGrandeCity_SidneysRoom_EventScript_SidneyRematch_NotReady
	end

EverGrandeCity_PhoebesRoom_EventScript_PhoebeRematch_Singles::
	msgbox EverGrandeCity_PhoebesRoom_Text_IntroSpeech2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PHOEBE_2_SINGLE, EverGrandeCity_PhoebesRoom_Text_Defeat2
	goto EverGrandeCity_PhoebesRoom_EventScript_Defeated
	end

EverGrandeCity_PhoebesRoom_EventScript_PhoebeRematch_Doubles::
	getpartysize
	goto_if_eq VAR_RESULT, 1, EverGrandeCity_SidneysRoom_EventScript_SidneyRematch_Doubles_CantBattle
	msgbox EverGrandeCity_PhoebesRoom_Text_IntroSpeech2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PHOEBE_2_DOUBLE, EverGrandeCity_PhoebesRoom_Text_Defeat2
	goto EverGrandeCity_PhoebesRoom_EventScript_Defeated
	end

EverGrandeCity_PhoebesRoom_EventScript_PostBattleSpeech::
	msgbox EverGrandeCity_PhoebesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PhoebesRoom_EventScript_Defeated::
	setflag FLAG_DEFEATED_ELITE_4_PHOEBE
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox EverGrandeCity_PhoebesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PhoebesRoom_Text_IntroSpeech:
	.string "Ah, ah, ah!\p"
	.string "Je suis Spectra du Conseil 4.\n"
	.string "Je me suis entraînée au Mont Mémoria.\p"
	.string "Là-bas, j'ai appris à communier avec\n"
	.string "les Pokémon du type Spectre.\p"
	.string "Oui, le lien que j'ai créé avec eux\n"
	.string "est très étroit.\p"
	.string "Viens! On verra si tu arrives à infliger\n"
	.string "des dommages à mes Pokémon!$"

EverGrandeCity_PhoebesRoom_Text_IntroSpeech_DoublesOrSingles:
	.string "Ahahaha! Encore toi!\p"
	.string "Je suis Spectra du Conseil 4.\n"
	.string "Le lien qui m'unit à mes Pokémon\l"
	.string "est devenu encore plus fort!\p"
	.string "Tu peux choisir entre un Combat\n"
	.string "Duo et un Combat Solo.\l"
	.string "Lequel choisis-tu?$"

EverGrandeCity_PhoebesRoom_Text_IntroSpeech2:
	.string "Essaie un peu d'infliger des dégâts\n"
	.string "à mes Pokémon, pour voir.\p"
	.string "Parce que ce ne sera pas comme\n"
	.string "la dernière fois!$"

EverGrandeCity_PhoebesRoom_Text_Defeat:
	.string "Oh, non!\n"
	.string "J'ai lancé le défi et j'ai perdu…$"

EverGrandeCity_PhoebesRoom_Text_Defeat2:
	.string "Oh, zut…\n"
	.string "Ça s'est encore produit.$"

EverGrandeCity_PhoebesRoom_Text_PostBattleSpeech:
	.string "Toi aussi, un lien fort t'unit\n"
	.string "à tes Pokémon.\p"
	.string "Je n'ai pas voulu le reconnaître et\n"
	.string "forcément, j'ai perdu.\p"
	.string "J'aimerais bien voir jusqu'où ce lien\n"
	.string "si fort te mènera.\p"
	.string "Avance jusqu'à la prochaine pièce.$"

