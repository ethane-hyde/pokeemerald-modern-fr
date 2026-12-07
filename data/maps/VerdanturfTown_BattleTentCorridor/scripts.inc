.set LOCALID_ATTENDANT, 1

VerdanturfTown_BattleTentCorridor_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VerdanturfTown_BattleTentCorridor_OnFrame
	.byte 0

VerdanturfTown_BattleTentCorridor_OnFrame:
	map_script_2 VAR_TEMP_0, 0, VerdanturfTown_BattleTentCorridor_EventScript_EnterCorridor
	.2byte 0

VerdanturfTown_BattleTentCorridor_EventScript_EnterCorridor::
	lockall
	setvar VAR_TEMP_0, 1
	applymovement LOCALID_ATTENDANT, VerdanturfTown_BattleTentCorridor_Movement_WalkToDoor
	applymovement OBJ_EVENT_ID_PLAYER, VerdanturfTown_BattleTentCorridor_Movement_WalkToDoor
	waitmovement 0
	opendoor 2, 1
	waitdooranim
	applymovement LOCALID_ATTENDANT, VerdanturfTown_BattleTentCorridor_Movement_AttendantEnterDoor
	applymovement OBJ_EVENT_ID_PLAYER, VerdanturfTown_BattleTentCorridor_Movement_PlayerEnterDoor
	waitmovement 0
	closedoor 2, 1
	waitdooranim
	setvar VAR_0x8006, 0
	warp MAP_VERDANTURF_TOWN_BATTLE_TENT_BATTLE_ROOM, 6, 5
	waitstate
	releaseall
	end

VerdanturfTown_BattleTentCorridor_Movement_WalkToDoor:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

VerdanturfTown_BattleTentCorridor_Movement_PlayerEnterDoor:
	walk_up
VerdanturfTown_BattleTentCorridor_Movement_AttendantEnterDoor:
	walk_up
	set_invisible
	step_end


@ Leftover text from when this was a Contest Hall in R/S
@ Unused
VerdanturfTown_ContestHall_Text_WhichContestYouEntering:
	.string "À quel Concours tu participes?\n"
	.string "Tu veux un petit conseil?\p"
	.string "Dans un Concours, par exemple un\n"
	.string "Concours Grâce, je ne crois pas\l"
	.string "qu'on soit jugé que sur la grâce\l"
	.string "au premier tour.\p"
	.string "Il faut trouver des moyens de mieux\n"
	.string "élever ses Pokémon.$"

@ Unused
VerdanturfTown_ContestHall_Text_RaisedMonToBeCute:
	.string "J'ai élevé mon Pokémon pour qu'il\n"
	.string "soit mignon.\p"
	.string "Et j'ai découvert qu'il existe des\n"
	.string "Concours de grâce!\p"
	.string "Je suis si contente de l'avoir élevé\n"
	.string "avec tant d'amour…$"

@ Unused
VerdanturfTown_ContestHall_Text_MyMonRules:
	.string "Mon Pokémon est le meilleur!\p"
	.string "Il est cool, robuste, beau, mignon\n"
	.string "et intelligent. Il est complet!\p"
	.string "Autant viser la victoire dans tous\n"
	.string "les Concours.$"

@ Unused
VerdanturfTown_ContestHall_Text_NormalRankStage:
	.string "Concours Pokémon\n"
	.string "Catégorie Normal!$"

