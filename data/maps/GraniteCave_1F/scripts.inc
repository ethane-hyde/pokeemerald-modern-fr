GraniteCave_1F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	map_script MAP_SCRIPT_ON_TRANSITION, EncounterTable
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hé, toi!\n"
	.string "Il fait terriblement sombre là-dedans.\l"
	.string "Ça va être difficile à explorer.\p"
	.string "Ce type qui est passé tout à l'heure…\n"
	.string "Pierre, je crois que c'était ça.\p"
	.string "Il savait utiliser Flash, alors il n'a pas\n"
	.string "dû avoir de problème, mais…\p"
	.string "Pour nous, les Montagnards, la devise\n"
	.string "est d'aider ceux que l'on rencontre.\p"
	.string "Vas-y et bon courage!$"

GraniteCave_1F_Text_ExplainFlash:
	.string "You can use Flash if you have the HM in\n"
	.string "the bag and a Pokémon who can learn it.\l"
	.string "No need to teach it.\p"
	.string "But, to use it, you need the Gym Badge\n"
	.string "from Dewford's Pokémon Gym.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.$"
