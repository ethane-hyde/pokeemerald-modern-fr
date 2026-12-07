.set LOCALID_LITTLE_BOY, 5

Route119_WeatherInstitute_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_1F_OnTransition
	.byte 0

Route119_WeatherInstitute_1F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos
	end

Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos::
	setobjectxyperm LOCALID_LITTLE_BOY, 0, 5
	setobjectmovementtype LOCALID_LITTLE_BOY, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_1F_EventScript_LittleBoy::
	lock
	faceplayer
	special GetPlayerBigGuyGirlString
	goto_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere
	msgbox Route119_WeatherInstitute_1F_Text_WowYoureStrong, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere::
	msgbox Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker1::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_1F_EventScript_StudyingRain
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_1F_EventScript_StudyingRain  @ Both defeated
	msgbox Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_1F_EventScript_StudyingRain::
	msgbox Route119_WeatherInstitute_1F_Text_ProfStudyingRain, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker2::
	msgbox Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo, MSGBOX_NPC
	end

Route119_WeatherInstitute_1F_EventScript_Bed::
	specialvar VAR_RESULT, IsPokecenterChallengeActivated
	goto_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_1F_EventScript_Bed_PokecenterChallenge
	lockall
	msgbox Route119_WeatherInstitute_1F_Text_TakeRestInBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_Bed_PokecenterChallenge::
	msgbox Route119_WeatherInstitute_1F_Text_TakeRestInBed_PokecenterChallenge, MSGBOX_DEFAULT
	closemessage
	end

Route119_WeatherInstitute_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_1, Route119_WeatherInstitute_1F_Text_Grunt1Intro, Route119_WeatherInstitute_1F_Text_Grunt1Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_4, Route119_WeatherInstitute_1F_Text_Grunt4Intro, Route119_WeatherInstitute_1F_Text_Grunt4Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_Text_Grunt1Intro:
	.string "Le Chef s'intéresse aux recherches\n"
	.string "qu'ils font ici.\l"
	.string "C'est pour ça qu'il nous envoie.\p"
	.string "Occupe-toi de tes oignons!$"

Route119_WeatherInstitute_1F_Text_Grunt1Defeat:
	.string "Quelle humiliation!\n"
	.string "Se faire battre par un gosse…$"

Route119_WeatherInstitute_1F_Text_Grunt1PostBattle:
	.string "Notre Chef sait tout.\p"
	.string "Mais je ne suis qu'un Sbire. Je n'ai\n"
	.string "aucune idée de ce qu'il prépare!$"

Route119_WeatherInstitute_1F_Text_Grunt4Intro:
	.string "Hein?\n"
	.string "Qu'est-ce que ce môme fait ici?$"

Route119_WeatherInstitute_1F_Text_Grunt4Defeat:
	.string "Hein?\n"
	.string "J'ai perdu?!?$"

Route119_WeatherInstitute_1F_Text_Grunt4PostBattle:
	.string "Oh, non… J'ai perdu contre un môme.\n"
	.string "Je vais me prendre un de ces savons…\p"
	.string "Je vais aller me reposer…$"

Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs:
	.string "Tout le monde est monté à l'étage\n"
	.string "pendant que je dormais!$"

Route119_WeatherInstitute_1F_Text_WowYoureStrong:
	.string "Ouah, tu es super balèze!\p"
	.string "J'aimerais devenir un Dresseur de\n"
	.string "Pokémon comme toi!$"

Route119_WeatherInstitute_1F_Text_ProfStudyingRain:
	.string "Le Professeur adore la pluie.\n"
	.string "C'est indéniable.\p"
	.string "Mais s'il continue de pleuvoir, les gens\n"
	.string "auront des ennuis.\p"
	.string "Ça aussi, c'est indéniable.\p"
	.string "Le Professeur étudie donc la pluie\n"
	.string "pour savoir si elle peut être bénéfique.$"

Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather:
	.string "Au premier étage du Centre, nous\n"
	.string "étudions les conditions météo dans la\l"
	.string "région de Hoenn.\p"
	.string "Nous avons observé récemment des\n"
	.string "périodes de sécheresse brèves et\l"
	.string "isolées suivies de fortes pluies…$"

Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo:
	.string "Bonjour!\n"
	.string "Tes actions nous ont sauvés!\p"
	.string "Mais je ne comprends pas ce que\n"
	.string "la Team Aqua vient faire là-dedans.$"

Route119_WeatherInstitute_1F_Text_TakeRestInBed:
	.string "Il y a un lit…\n"
	.string "Je vais me reposer.$"

Route119_WeatherInstitute_1F_Text_TakeRestInBed_PokecenterChallenge:
	.string "Sorry, you are playing with\n"
	.string "the Pokécenter challenge!$"
