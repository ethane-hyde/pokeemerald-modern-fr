Route114_FossilManiacsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_FossilManiacsHouse_OnTransition
	.byte 0

Route114_FossilManiacsHouse_OnTransition:
	setflag FLAG_LANDMARK_FOSSIL_MANIACS_HOUSE
	end

Route114_FossilManiacsHouse_EventScript_FossilManiacsBrother::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_DIG, Route114_FossilManiacsHouse_EventScript_ReceivedDig
	msgbox Route114_FossilManiacsHouse_Text_HaveThisToDigLikeMyBrother, MSGBOX_DEFAULT
	giveitem ITEM_TM_DIG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_DIG
	release
	end

Route114_FossilManiacsHouse_EventScript_ReceivedDig::
	msgbox Route114_FossilManiacsHouse_Text_DigReturnsYouToEntrance, MSGBOX_DEFAULT
	release
	end

Route114_FossilManiacsHouse_EventScript_RockDisplay::
	msgbox Route114_FossilManiacsHouse_Text_RocksFillDisplayCase, MSGBOX_SIGN
	end

Route114_FossilManiacsHouse_EventScript_Bookshelf::
	msgbox Route114_FossilManiacsHouse_Text_CrammedWithBooks, MSGBOX_SIGN
	end

Route114_FossilManiacsHouse_Text_HaveThisToDigLikeMyBrother:
	.string "Mon grand frère est le Maniaque\n"
	.string "Des Fossiles… C'est un gentil\l"
	.string "garçon passionné de Fossiles…\p"
	.string "Il adore creuser des trous, aussi…\n"
	.string "Il a creusé ce trou tout seul…\p"
	.string "Tiens, prends ça, tu pourras utiliser\n"
	.string "Tunnel, comme mon grand frère…$"

Route114_FossilManiacsHouse_Text_DigReturnsYouToEntrance:
	.string "Si ton Pokémon utilise Tunnel dans une\n"
	.string "caverne, tu retournes à l'entrée…$"

Route114_FossilManiacsHouse_Text_RocksFillDisplayCase:
	.string "Des roches aux formes étranges\n"
	.string "sont disposées dans la vitrine.$"

Route114_FossilManiacsHouse_Text_CrammedWithBooks:
	.string "LA Composition DES Strates…\n"
	.string "LA Pluie, L'Erosion ET LA Terre…\l"
	.string "Pierres, Terre ET Autres Rochers…\p"
	.string "C'est rempli de livres.$"

