SlateportCity_House_MapScripts::
	.byte 0

SlateportCity_House_EventScript_PokefanM::
	msgbox SlateportCity_House_Text_NatureToDoWithStatGains, MSGBOX_NPC
	end

SlateportCity_House_EventScript_Girl::
	msgbox SlateportCity_House_Text_MustBeGoingToBattleTent, MSGBOX_NPC
	end

SlateportCity_House_Text_NatureToDoWithStatGains:
	.string "Mon Pokémon est Pressé.\n"
	.string "C'est sa nature.\p"
	.string "Sa Vitesse est plus élevée que celle de\n"
	.string "mes autres Pokémon.\p"
	.string "La nature des Pokémon a peut-être\n"
	.string "un rapport avec leurs stats.$"

SlateportCity_House_Text_MustBeGoingToBattleTent:
	.string "Tu es un Dresseur, n'est-ce pas?\p"
	.string "Tu dois vouloir te rendre à la Tente\n"
	.string "DE Combat de Poivressel, non?$"

