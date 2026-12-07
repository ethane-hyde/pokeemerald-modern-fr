.set LOCALID_WOMAN, 8
.set LOCALID_GRUNT_1, 10
.set LOCALID_GRUNT_2, 11
.set LOCALID_GRUNT_3, 12
.set LOCALID_GRUNT_4, 13
.set LOCALID_MAXIE, 14
.set LOCALID_SCOTT, 16
.set LOCALID_JIRACHI, 18

MossdeepCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	.byte 0

MossdeepCity_OnTransition:
	callnative ChangeEncounterTable
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_1
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_2
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_3
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_4
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

MossdeepCity_EventScript_Evo::
	msgbox MossdeepCity_EventScript_Evo_Text, MSGBOX_NPC
	end

MossdeepCity_EventScript_Evo_Text:
	.string "Le Pokémon Évoli peut évoluer\n"
	.string "de bien des manières.\p"
	.string "Avec une Pierrefoudre, une Pierre\n"
	.string "Feu, une Pierre Eau… Comme Élektek\l"
	.string "et Magmar, pour n'en citer que deux.\p"
	.string "Eux aussi évoluent avec des Pierres.$"

MossdeepCity_EventScript_Evo2::
	msgbox MossdeepCity_EventScript_Evo2_Text, MSGBOX_NPC
	end

MossdeepCity_EventScript_Evo2_Text:
	.string "Ma femme adore le Pokémon Évoli.\p"
	.string "Elle connaît toutes ses évolutions.\n"
	.string "Par exemple, en tenant une Pierre\l"
	.string "Eau ou une Pierreplante.\p"
	.string "Oui, en la tenant! Pas en l'utilisant!\n"
	.string "Tu le savais? Moi, non.\p"
	.string "Ou en étant heureux le jour\n"
	.string "ou la nuit.\p"
	.string "Ou en étant mignon tout en\n"
	.string "utilisant une capacité Fée!\p"
	.string "…\p"
	.string "Tu sais où je peux trouver\n"
	.string "un Évoli sauvage?\p"
	.string "Je devrais peut-être en capturer\n"
	.string "un pour elle. Elle va adorer!$"

MossdeepCity_EventScript_PokefanF::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_DIVE, MossdeepCity_EventScript_PokefanFMagmaGone
	msgbox MossdeepCity_Text_SpaceCenterReceivedLetter, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PokefanFMagmaGone::
	msgbox MossdeepCity_Text_SpaceCenterLaunchingRockets, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_Sailor::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_DIVE, MossdeepCity_EventScript_SailorMagmaGone
	msgbox MossdeepCity_Text_MossdeepTargetedByMagma, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_SailorMagmaGone::
	msgbox MossdeepCity_Text_FeelReliefOnLand, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_NinjaBoy::
	msgbox MossdeepCity_Text_WailmerWatching, MSGBOX_NPC
	end

MossdeepCity_EventScript_ExpertM::
	msgbox MossdeepCity_Text_LifeNeedsSeaToLive, MSGBOX_NPC
	end

MossdeepCity_EventScript_Girl::
	msgbox MossdeepCity_Text_NiceIfWorldCoveredByFlowers, MSGBOX_NPC
	end

MossdeepCity_EventScript_Woman::
	goto_if_set FLAG_JIRACHI, MossdeepCity_EventScript_Woman2
	msgbox MossdeepCity_Text_SpecialSpaceCenterRock, MSGBOX_NPC
	end

MossdeepCity_EventScript_Woman2::
	msgbox MossdeepCity_Text_SpecialSpaceCenterRock2, MSGBOX_NPC
	end

MossdeepCity_EventScript_WhiteRock::
	msgbox MossdeepCity_Text_ItsAWhiteRock, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_JIRACHI, MossdeepCity_EventScript_WhiteRockEnd
	goto_if_unset FLAG_EXTRA_LEGENDARIES, MossdeepCity_EventScript_WhiteRockEnd
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_EventScript_Jirachi
	end

MossdeepCity_EventScript_WhiteRockEnd::
	end

MossdeepCity_EventScript_Jirachi::
	lockall
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, MossdeepCity_EventScript_JirachiMoves
	applymovement LOCALID_WOMAN, MossdeepCity_EventScript_JirachiMoves2
	waitmovement 0
	msgbox MossdeepCity_Text_ItsAWhiteRock2, MSGBOX_DEFAULT
	waitmessage
	waitse
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	seteventmon SPECIES_JIRACHI, 50
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	applymovement LOCALID_JIRACHI, MossdeepCity_EventScript_JirachiMoves3
	waitmovement 0
	msgbox MossdeepCity_Text_ItsAWhiteRock3, MSGBOX_DEFAULT
	closemessage
	special BattleSetup_StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MossdeepCity_EventScript_JirachiWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MossdeepCity_EventScript_JirachiWon
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MossdeepCity_EventScript_JirachiRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MossdeepCity_EventScript_JirachiRan
	release
	end

MossdeepCity_EventScript_JirachiWon::
	setflag FLAG_JIRACHI
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	callnative UpdateFollowingPokemon
	goto Common_EventScript_RemoveStaticPokemon
	releaseall
	end

MossdeepCity_EventScript_JirachiRan::
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	applymovement LOCALID_JIRACHI, MossdeepCity_EventScript_JirachiMoves4
	waitmovement 0
	releaseall
	end

MossdeepCity_EventScript_JirachiMoves:
	emote_exclamation_mark
	delay_16
	delay_16
	delay_16
	jump_in_place_up
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

MossdeepCity_EventScript_JirachiMoves2:
	emote_exclamation_mark
	delay_16
	delay_16
	delay_16
	jump_in_place_right
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

MossdeepCity_EventScript_JirachiMoves3:
	delay_16
	delay_16
	delay_16
	set_visible
	walk_down
	step_end

MossdeepCity_EventScript_JirachiMoves4:
	set_invisible
	walk_up
	step_end

MossdeepCity_Text_ItsAWhiteRock2:
	.string "Quelque chose…\p"
	.string "…\p"
	.string "Quelque chose bouge…\n"
	.string "…$"

MossdeepCity_Text_ItsAWhiteRock3:
	.string "Quelque chose a surgi de derrière\n"
	.string "la pierre blanche!$"

MossdeepCity_EventScript_GymSign::
	msgbox MossdeepCity_Text_GymSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySign::
	msgbox MossdeepCity_Text_CitySign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_SpaceCenterSign::
	msgbox MossdeepCity_Text_SpaceCenterSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_VisitedMossdeep::
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setvar VAR_TEMP_1, 1
	end

MossdeepCity_EventScript_TeamMagmaEnterSpaceCenter::
	lockall
	applymovement LOCALID_MAXIE, MossdeepCity_Movement_MaxieGestureToSpaceCenter
	waitmovement 0
	applymovement LOCALID_GRUNT_1, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_GRUNT_2, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_GRUNT_3, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_GRUNT_4, MossdeepCity_Movement_GruntFaceSpaceCenter
	waitmovement 0
	applymovement LOCALID_MAXIE, MossdeepCity_Movement_MaxieEnterSpaceCenter
	applymovement LOCALID_GRUNT_1, MossdeepCity_Movement_Grunt1EnterSpaceCenter
	applymovement LOCALID_GRUNT_2, MossdeepCity_Movement_Grunt2EnterSpaceCenter
	applymovement LOCALID_GRUNT_3, MossdeepCity_Movement_Grunt3EnterSpaceCenter
	applymovement LOCALID_GRUNT_4, MossdeepCity_Movement_Grunt4EnterSpaceCenter
	waitmovement 0
	removeobject LOCALID_MAXIE
	removeobject LOCALID_GRUNT_1
	removeobject LOCALID_GRUNT_2
	removeobject LOCALID_GRUNT_3
	removeobject LOCALID_GRUNT_4
	delay 30
	setvar VAR_MOSSDEEP_CITY_STATE, 2
	setflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	releaseall
	end

MossdeepCity_Movement_MaxieGestureToSpaceCenter:
	delay_16
	face_right
	delay_16
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	delay_16
	step_end

MossdeepCity_Movement_GruntFaceSpaceCenter:
	face_right
	delay_16
	delay_16
	delay_16
	step_end

MossdeepCity_Movement_MaxieEnterSpaceCenter:
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt1EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt2EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt3EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt4EnterSpaceCenter:
	delay_16
	delay_8
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_EventScript_Man::
	lock
	faceplayer
	msgbox MossdeepCity_Text_SurfExhilarating, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MossdeepCity_EventScript_KingsRockBoy::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_KINGS_ROCK, MossdeepCity_EventScript_ReceivedKingsRock
	msgbox MossdeepCity_Text_WantKingsRockStevenGaveMe, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_DeclineKingsRock
	msgbox MossdeepCity_Text_YouCanKeepIt, MSGBOX_DEFAULT
	giveitem ITEM_KINGS_ROCK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_KINGS_ROCK
	release
	end

MossdeepCity_EventScript_ReceivedKingsRock::
	msgbox MossdeepCity_Text_StevensHouseOverThere, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_DeclineKingsRock::
	msgbox MossdeepCity_Text_WhatToDoWithWeirdRock, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_BlackBelt::
	msgbox MossdeepCity_Text_SootopolisNewGymLeader, MSGBOX_NPC
	end

MossdeepCity_EventScript_Scott::
	lock
	faceplayer
	msgbox MossdeepCity_Text_ScottSomethingWrongWithTown, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, MossdeepCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MossdeepCity_EventScript_ScottExitEast
	addvar VAR_SCOTT_STATE, 1
	removeobject LOCALID_SCOTT
	release
	end

MossdeepCity_EventScript_ScottExitNorth::
	applymovement OBJ_EVENT_ID_PLAYER, MossdeepCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_SCOTT, MossdeepCity_Movement_ScottExitNorth
	waitmovement 0
	return

MossdeepCity_EventScript_ScottExitEast::
	applymovement OBJ_EVENT_ID_PLAYER, MossdeepCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_SCOTT, MossdeepCity_Movement_ScottExitEast
	waitmovement 0
	return

MossdeepCity_Movement_PlayerWatchScottExit:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MossdeepCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MossdeepCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MossdeepCity_Text_WantKingsRockStevenGaveMe:
	.string "C'est Pierre qui m'a donné ça, mais\n"
	.string "je ne sais pas à quoi ça sert au juste.\p"
	.string "Je crois qu'on appelle ça la Roche\n"
	.string "Royale. Tu la veux?$"

MossdeepCity_Text_YouCanKeepIt:
	.string "Pourquoi en voudrais-tu?\n"
	.string "C'est bizarre.\p"
	.string "Tu peux la garder, mais il ne faut pas\n"
	.string "que Pierre le sache.$"

MossdeepCity_Text_StevensHouseOverThere:
	.string "La maison de Pierre est juste là!$"

MossdeepCity_Text_WhatToDoWithWeirdRock:
	.string "Hé, tu trouves aussi! Qu'est-ce qu'on\n"
	.string "peut bien pouvoir faire avec de drôles\l"
	.string "de pierres?$"

MossdeepCity_Text_WailmerWatching:
	.string "Aux alentours d'Algatia, tu peux\n"
	.string "voir des Wailmer sauvages.\p"
	.string "Ça s'appelle, euh…\n"
	.string "Comment c'est déjà…\p"
	.string "Attends, attends, attends…\p"
	.string "L'observation de Wailmer!$"

MossdeepCity_Text_SpaceCenterReceivedLetter:
	.string "Ce Centre Spatial insulaire a lancé\n"
	.string "de très grosses fusées.\p"
	.string "Mais ils sont très inquiets depuis qu'ils\n"
	.string "ont reçu une certaine lettre.$"

MossdeepCity_Text_SpaceCenterLaunchingRockets:
	.string "Ce Centre Spatial insulaire a lancé\n"
	.string "de très grosses fusées.$"

MossdeepCity_Text_MossdeepTargetedByMagma:
	.string "J'ai appris d'un ami Marin que la\n"
	.string "Team Aqua s'est installée à Nénucrique.\p"
	.string "J'ai aussi appris que quelqu'un s'est\n"
	.string "mêlé de leurs affaires!\p"
	.string "Mais Algatia est déjà la cible de la\n"
	.string "Team Magma.\p"
	.string "Si tu veux savoir ce qu'ils manigancent,\n"
	.string "tu devrais aller au Centre Spatial.$"

MossdeepCity_Text_FeelReliefOnLand:
	.string "Je suis Marin, la mer est donc très\n"
	.string "importante pour moi.\p"
	.string "Mais tu sais, après un long voyage\n"
	.string "en mer, je me sens soulagé de poser\l"
	.string "le pied à terre.$"

MossdeepCity_Text_NiceIfWorldCoveredByFlowers:
	.string "Ça ne serait pas charmant?\p"
	.string "Si le monde entier était recouvert de\n"
	.string "plantes et de fleurs comme cette île?$"

MossdeepCity_Text_LifeNeedsSeaToLive:
	.string "Toute forme de vie, même terrestre,\n"
	.string "a besoin de la mer pour vivre.\p"
	.string "La vie, une fois consumée, n'est plus\n"
	.string "que poussière qui retourne à la terre.\p"
	.string "Et la mer est toujours reliée à la terre.\p"
	.string "Oui, comme le rivage ici.$"

MossdeepCity_Text_SurfExhilarating:
	.string "C'est sympa de voyager sur un bateau.\p"
	.string "Mais traverser la mer avec un Pokémon\n"
	.string "qui utilise Surf…\p"
	.string "Là, c'est un voyage grisant!\n"
	.string "T'es pas d'accord, mon p'tit?$"

MossdeepCity_Text_SpecialSpaceCenterRock:
	.string "Cette pierre a un sens particulier\n"
	.string "pour les gens du Centre Spatial.\p"
	.string "Ils l'ont posée là et fait le vœu que\n"
	.string "leurs fusées volent en toute sécurité.\p"
	.string "Tu fais comment, toi, pour faire un\n"
	.string "vœu? T'attends de voir une étoile\l"
	.string "filante?\p"
	.string "Moi, je jette une pièce dans une\n"
	.string "fontaine pour que mon vœu se réalise.$"

MossdeepCity_Text_SpecialSpaceCenterRock2:
	.string "C'était quoi, ça? Ce n'était pas\n"
	.string "mon vœu!$"

MossdeepCity_Text_ItsAWhiteRock:
	.string "C'est une pierre blanche.\p"
	.string "Elle dégage une énergie mystérieuse…$"

MossdeepCity_Text_GymSign:
	.string "Arène Pokémon d'Algatia\n"
	.string "Champions: Tatia et Lévy\p"
	.string "“La combinaison mystique!”$"

MossdeepCity_Text_CitySign:
	.string "Algatia\n"
	.string "“Notre slogan: chérir les Pokémon!”$"

MossdeepCity_Text_SpaceCenterSign:
	.string "Centre Spatial D'Algatia\n"
	.string "“L'endroit le plus proche de l'espace.”$"

MossdeepCity_Text_ScottSomethingWrongWithTown:
	.string "Scott: Comment ça va, {PLAYER}{KUN}?\n"
	.string "Pour moi ça roule en tout cas!\p"
	.string "J'ai entendu dire que le Champion\n"
	.string "D'Arène d'Algatia est assez fort, alors\l"
	.string "je viens voir ça de mes propres yeux.\p"
	.string "Mais il y a quelque chose d'étrange\n"
	.string "qui se passe ici.\p"
	.string "Les gens parlent d'une lettre et du\n"
	.string "Centre Spatial…\p"
	.string "Mais tout ça ne me concerne pas de\n"
	.string "toute façon.$"

MossdeepCity_Text_SootopolisNewGymLeader:
	.string "Ahhh… C'est tellement bon de laisser\n"
	.string "les embruns caresser mon visage…\p"
	.string "En parlant de la mer, tu connais cette\n"
	.string "ville insulaire, Atalanopolis?\p"
	.string "Je crois qu'ils ont un nouveau Champion\n"
	.string "dans leur Arène.\p"
	.string "Il paraît que ce nouveau Champion\n"
	.string "était le mentor de Marc.$"
