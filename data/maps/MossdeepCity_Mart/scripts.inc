MossdeepCity_Mart_MapScripts::
	.byte 0

MossdeepCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart 0
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_Clerk2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MossdeepCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
MossdeepCity_Mart_Pokemart:
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFEND
	.2byte ITEM_NONE
	release
	end

MossdeepCity_Mart_EventScript_Woman::
	msgbox MossdeepCity_Mart_Text_ReviveIsFantastic, MSGBOX_NPC
	end

MossdeepCity_Mart_EventScript_Boy::
	msgbox MossdeepCity_Mart_Text_MaxRepelLastsLongest, MSGBOX_NPC
	end

MossdeepCity_Mart_EventScript_Sailor::
	msgbox MossdeepCity_Mart_Text_NetAndDiveBallsRare, MSGBOX_NPC
	end

MossdeepCity_Mart_Text_ReviveIsFantastic:
	.string "Rappel est fabuleux!\p"
	.string "Si tu en donnes à un Pokémon K.O.,\n"
	.string "il reprend connaissance.\p"
	.string "Mais attention, Rappel ne restitue\n"
	.string "pas les PP des capacités déjà utilisés.$"

MossdeepCity_Mart_Text_MaxRepelLastsLongest:
	.string "Max Repousse maintient les Pokémon\n"
	.string "faibles à l'écart.\p"
	.string "Parmi tous les Repousses, c'est celui\n"
	.string "qui dure le plus longtemps.$"

MossdeepCity_Mart_Text_NetAndDiveBallsRare:
	.string "Les FILET BALLS et les SCUBA BALLS\n"
	.string "sont des POKé Balls rares, qui ne\l"
	.string "sont fabriquées qu'à Algatia.\p"
	.string "La Filet Ball est efficace contre les\n"
	.string "Pokémon des types Insecte et Eau.\p"
	.string "La Scuba Ball est plus efficace\n"
	.string "contre les Pokémon qui vivent\l"
	.string "au fond de la mer.$"

