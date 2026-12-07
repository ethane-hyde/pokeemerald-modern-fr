LavaridgeTown_Mart_MapScripts::
	.byte 0

LavaridgeTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart 0
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_EventScript_Clerk2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart LavaridgeTown_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
LavaridgeTown_Mart_Pokemart:
	.2byte ITEM_X_SPEED
	.2byte ITEM_NONE
	release
	end

LavaridgeTown_Mart_EventScript_ExpertM::
	msgbox LavaridgeTown_Mart_Text_XSpeedFirstStrike, MSGBOX_NPC
	end

LavaridgeTown_Mart_EventScript_OldWoman::
	msgbox LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney, MSGBOX_NPC
	end

LavaridgeTown_Mart_Text_XSpeedFirstStrike:
	.string "Utilise Vitesse + pour augmenter la\n"
	.string "Vitesse d'un Pokémon au combat.\p"
	.string "Ça lui donnera plus de chances de\n"
	.string "frapper le premier, un sacré avantage!$"

LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney:
	.string "Au sommet du Mont Chimnée, on\n"
	.string "trouve une spécialité locale qu'on ne\l"
	.string "peut acheter que là-haut.\p"
	.string "Donne-la à un Pokémon. Il sera ravi.$"

