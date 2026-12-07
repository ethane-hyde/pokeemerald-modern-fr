.set LOCALID_WALLACE, 1
.set LOCALID_RIVAL, 2
.set LOCALID_BIRCH, 3

EverGrandeCity_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_ChampionsRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
	.byte 0

EverGrandeCity_ChampionsRoom_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	end

EverGrandeCity_ChampionsRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	end

EverGrandeCity_ChampionsRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

EverGrandeCity_ChampionsRoom_SetWeatherHardMode::
	setweather WEATHER_RAIN
	doweather
	goto EverGrandeCity_ChampionsRoom_EventScript_EnterRoom2

EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
	goto_if_unset FLAG_DIFFICULTY_HARD, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom2
	goto_if_set FLAG_DIFFICULTY_HARD, EverGrandeCity_ChampionsRoom_SetWeatherHardMode
	end

EverGrandeCity_ChampionsRoom_EventScript_EnterRoom2::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 40
	applymovement OBJ_EVENT_ID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace
	waitmovement 0
	goto_if_set FLAG_WALLACE_REMATCH, EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch
	setvar VAR_TEMP_1, 1
	goto EverGrandeCity_ChampionsRoom_EventScript_Wallace
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_EventScript_Wallace::
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch::
	getpartysize
	goto_if_eq VAR_RESULT, 1, EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_ForceSingles
	msgbox EverGrandeCity_ChampionsRoom_Text_DoublesOrSingles, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_ChooseFormat
	end

EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_ChooseFormat::
	dynmultichoice 20, 8, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, EverGrandeCity_SidneysRoom_Text_Doubles, EverGrandeCity_SidneysRoom_Text_Singles
	switch VAR_RESULT
	case 0, EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_Doubles
	case 1, EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_Singles
	case MULTI_B_PRESSED, EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_ChooseFormat
	end

EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_Doubles::
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE_2_DOUBLE, EverGrandeCity_ChampionsRoom_Text_Defeat2
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated2
	end

EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_ForceSingles::
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech2_NoDoubleOrSingles, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_Singles
	end

EverGrandeCity_ChampionsRoom_EventScript_WallaceRematch_Singles::
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech2, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE_2_SINGLE, EverGrandeCity_ChampionsRoom_Text_Defeat2
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated2
	end

EverGrandeCity_ChampionsRoom_EventScript_Defeated::
	setweather WEATHER_NONE
	doweather
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic
	addobject LOCALID_RIVAL
	call EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_MayAdvice
	goto_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice
	end

EverGrandeCity_ChampionsRoom_EventScript_Defeated2::
	setweather WEATHER_NONE
	doweather
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit2
	applymovement OBJ_EVENT_ID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit2
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	setflag FLAG_STEVEN_REMATCH
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_MayAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applymovement LOCALID_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applymovement LOCALID_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF::
	closemessage
	addobject LOCALID_BIRCH
	applymovement LOCALID_BIRCH, EverGrandeCity_ChampionsRoom_Movement_BirchArrives
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex, MSGBOX_DEFAULT
	call ProfBirch_EventScript_RatePokedex
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchCongratulations, MSGBOX_DEFAULT
	applymovement LOCALID_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	applymovement LOCALID_WALLACE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart
	applymovement OBJ_EVENT_ID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
	applymovement LOCALID_BIRCH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalFollows
	waitmovement 0
	delay 20
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations
	closemessage
	applymovement LOCALID_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit
	applymovement OBJ_EVENT_ID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer::
	applymovement LOCALID_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth::
	applymovement LOCALID_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth
	waitmovement 0
	return

EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
	walk_up
	delay_16
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerExit2:
	walk_up
	delay_16
	walk_up
	delay_8
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth:
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_right
	delay_16
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalFollows:
	walk_right
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExit:
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExit2:
	walk_up
	delay_8
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_BirchArrives:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_in_place_faster_left
	step_end

EverGrandeCity_ChampionsRoom_Text_IntroSpeech:
	.string "Marc: Bienvenue, {PLAYER}{KUN}.\p"
	.string "À propos de l'incident d'Atalanopolis…\n"
	.string "Réussir à mettre un terme à cette\l"
	.string "crise par tes propres moyens…\p"
	.string "Oups!\p"
	.string "Ça ne serait pas juste de dire que\n"
	.string "tout le mérite te revient.\p"
	.string "Tu as surmonté la situation grâce aux\n"
	.string "liens que tu as avec tes Pokémon.\p"
	.string "Nous, Dresseurs, prenons soin de nos\n"
	.string "Pokémon en leur donnant des objets\l"
	.string "et en leur apprenant des capacités.\p"
	.string "Mais nous apprenons également\n"
	.string "énormément de nos Pokémon.\p"
	.string "Et c'est ici que tu peux tester le\n"
	.string "résultat de tous tes efforts, face à\l"
	.string "d'autres Dresseurs et leurs Pokémon.\p"
	.string "Maintenant!\p"
	.string "Qui de nous deux va pouvoir se vanter\n"
	.string "d'avoir les meilleurs Pokémon d'Hoenn?\p"
	.string "Nous allons le savoir tout de suite!$"

EverGrandeCity_ChampionsRoom_Text_DoublesOrSingles::
	.string "Wallace: Welcome, {PLAYER}{KUN}.\n"
	.string "It's really nice to have you back.\p"
	.string "At first glance, you feel like\n"
	.string "somebody else. Did you get stronger?\p"
	.string "Yes… Yes, you did. Oh…\n"
	.string "That gaze you're giving me…\p"
	.string "Alright, I see that you are already\n"
	.string "prepared for this battle.\p"
	.string "As Champion, I grant you a choice.\n"
	.string "You may choose our Battle format.\p"
	.string "Double or Single - neither will lessen\n"
	.string "the challenge. Which will it be?$"

EverGrandeCity_ChampionsRoom_Text_IntroSpeech2_NoDoubleOrSingles::
	.string "Wallace: Welcome, {PLAYER}{KUN}.\n"
	.string "It's really nice to have you back.\p"
	.string "At first glance, you feel like\n"
	.string "somebody else. Did you get stronger?\p"
	.string "Yes… Yes, you did. Oh…\n"
	.string "That gaze you're giving me…\p"
	.string "Alright, I see that you are already\n"
	.string "prepared for this battle.$"

EverGrandeCity_ChampionsRoom_Text_IntroSpeech2:
	.string "Let's see if you can dance at\n"
	.string "my rhythm.\p"
	.string "Show me that you are the strongest\n"
	.string "Pokémon Trainer in Hoenn!$"

EverGrandeCity_ChampionsRoom_Text_Defeat:
	.string "Tu as réussi à me battre, moi, le\n"
	.string "Maître Pokémon…\p"
	.string "Beau travail.\n"
	.string "Tu as combattu de façon exaspérante,\l"
	.string "mais cependant glorieuse et élégante!\p"
	.string "Gloire à toi, {PLAYER}{KUN}!\p"
	.string "Tu es un DRESSEUR POKéMON\n"
	.string "de grande classe!$"

EverGrandeCity_ChampionsRoom_Text_Defeat2:
	.string "I, the Champion, fall in defeat…\p"
	.string "Again! Incredible. Wonderful work.\n"
	.string "You were elegant, infuriatingly so.\l"
	.string "And yet it was utterly glorious!\p"
	.string "Kudos again to you, {PLAYER}{KUN}!\p"
	.string "You are a truly the best Pokémon\n"
	.string "Trainer of Hoenn!$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech:
	.string "Marc: Les Pokémon que tu as\n"
	.string "envoyés au combat…\p"
	.string "Par moments, ils dansaient comme\n"
	.string "une brise de printemps, à d'autres,\l"
	.string "ils frappaient comme l'éclair.\p"
	.string "Bien que de manière assurée, tu\n"
	.string "as su combattre élégamment!\p"
	.string "Même moi, je fus ébloui par tant\n"
	.string "de maestria!\p"
	.string "Tu te trouves désormais au\n"
	.string "sommet de la Ligue Pokémon.\p"
	.string "Je te proclame maintenant le\n"
	.string "nouveau…$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech2:
	.string "Wallace: The Pokémon you sent into\n"
	.string "battle…\p"
	.string "They remind me of the many dances\n"
	.string "I learnt around the world.\p"
	.string "Their moves were dazzling and their\n"
	.string "performance was even better.\p"
	.string "You now stand at the glorious peak\n"
	.string "of the Pokémon League, again!\p"
	.string "I now proclaim you to be the new\n"
	.string "Hoenn region Champion…!\p"
	.string "That's what I would say\n"
	.string "If you weren't already!$"

EverGrandeCity_ChampionsRoom_Text_MayAdvice:
	.string "May: {PLAYER}{KUN}!\p"
	.string "Here's some advice before you challenge\n"
	.string "the Champion…$"

EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver:
	.string "May: Huh?\n"
	.string "What, what, what?\p"
	.string "{PLAYER}{KUN}…\n"
	.string "Could it be that…\l"
	.string "It's already over?$"

EverGrandeCity_ChampionsRoom_Text_BrendanAdvice:
	.string "Brendan: {PLAYER}!\p"
	.string "How would you like some advice before\n"
	.string "you challenge the Champion?…$"

EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon:
	.string "Brendan: {PLAYER}…\p"
	.string "Are you trying to tell me…\n"
	.string "You've beaten the Champion?$"

EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex:
	.string "Prof. Seko: Tu as vu?\n"
	.string "Qu'est-ce que je t'avais dit, {RIVAL}?\p"
	.string "Ne t'avais-je pas dit de ne pas te faire\n"
	.string "de soucis pour {PLAYER}{KUN}?\p"
	.string "… … … … … … … …\n"
	.string "{PLAYER}{KUN}, tu as enfin réussi!\p"
	.string "Quand j'ai su que tu avais battu ton\n"
	.string "propre père à l'Arène de Clémenti,\l"
	.string "je me suis dit que tu avais une chance…\p"
	.string "Mais réaliser que tu es maintenant\n"
	.string "le Maître!\p"
	.string "Ah, oui!\p"
	.string "Qu'est-il advenu de ton Pokédex?\n"
	.string "Laisse-moi voir.$"

EverGrandeCity_ChampionsRoom_Text_BirchCongratulations:
	.string "Prof. Seko: Quoi qu'il en soit,\n"
	.string "félicitations!\p"
	.string "Entre fièrement dans l'ultime pièce!$"

EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe:
	.string "Marc: {PLAYER}{KUN}…\p"
	.string "Je vais donc terminer ma phrase.\p"
	.string "Le nouveau Maître!\p"
	.string "Suis-moi.$"

EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside:
	.string "Marc: Je suis désolé, mais…\p"
	.string "À partir d'ici, seuls les Dresseurs\n"
	.string "devenus Maîtres peuvent entrer.\p"
	.string "Tu vas devoir attendre à l'extérieur\n"
	.string "avec le Professeur.$"

EverGrandeCity_ChampionsRoom_Text_MayCongratulations:
	.string "May: Groan…\p"
	.string "… … … … … … … …\n"
	.string "… … … … … … … …\p"
	.string "I'm just joking! That's okay!\n"
	.string "That's the rule!\p"
	.string "{PLAYER}{KUN}!\n"
	.string "Honestly, congratulations!$"

EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations:
	.string "Brendan: Whaaaat?! … … … … …\n"
	.string "… … … … … … … …\p"
	.string "It can't be helped if that's the rule.\p"
	.string "{PLAYER}, way to go!\n"
	.string "Congratulations!$"

