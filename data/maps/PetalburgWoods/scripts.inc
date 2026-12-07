.set LOCALID_GRUNT, 3
.set LOCALID_DEVON_EMPLOYEE, 4
.set LOCALID_CELEBI, 17
.set LOCALID_OLD_MAN, 15
.set LOCALID_DUSCLOPS, 16

PetalburgWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgWoods_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	.byte 0

PetalburgWoods_OnTransition::
	callnative ChangeEncounterTable
	goto_if_unset FLAG_EXTRA_LEGENDARIES, PetalburgWoods_SwitchToOld
	call_if_unset FLAG_SYS_GAME_CLEAR, PetalburgWoods_NoCelebiEvent
	call_if_set FLAG_SYS_GAME_CLEAR, PetalburgWoods_YesCelebiEvent
	end

PetalburgWoods_SwitchToOld::
	setmaplayoutindex LAYOUT_PETALBURG_WOODS_OLD
	setflag FLAG_OLD_MAN_AND_DUSCLOPS
	removeobject LOCALID_OLD_MAN
	removeobject LOCALID_DUSCLOPS
	return
	end

PetalburgWoods_NoCelebiEvent::
	checkflag FLAG_CELEBI_EVENT
	call_if_unset FLAG_CELEBI_EVENT, PetalburgWoods_CelebiEvent_End
	end

PetalburgWoods_YesCelebiEvent::
	checkflag FLAG_DEFEATEDCELEBI
	call_if_set FLAG_DEFEATEDCELEBI, PetalburgWoods_CelebiEvent_End
	call_if_unset FLAG_DEFEATEDCELEBI, PetalburgWoods_YesCelebiEvent2
	end

PetalburgWoods_YesCelebiEvent2::
	setflag FLAG_CELEBI_EVENT
	end

PetalburgWoods_CelebiEvent::
	lock
	playse SE_SUDOWOODO_SHAKE
	waitse
	msgbox Text_PetalburgWoods_Celebi0, MSGBOX_SIGN
	closemessage
	checkflag FLAG_CELEBI_EVENT
	call_if_unset FLAG_CELEBI_EVENT, PetalburgWoods_CelebiEvent_End
	call_if_set FLAG_CELEBI_EVENT, PetalburgWoods_CelebiEventGo
	end

PetalburgWoods_CelebiEventGo::
	applymovement OBJ_EVENT_ID_PLAYER, Movement_PetalburgWoods_Celebi1
	waitmovement 0
	msgbox Text_PetalburgWoods_Celebi1, MSGBOX_SIGN
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, PetalburgWoods_CelebiEvent_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_RAIKOU, PetalburgWoods_CelebiEvent_Continue1
	msgbox Text_PetalburgWoods_Celebi_Donthave, MSGBOX_SIGN
	end

PetalburgWoods_CelebiEvent_Continue1::
	msgbox Text_PetalburgWoods_Celebi2, MSGBOX_SIGN
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, PetalburgWoods_CelebiEvent_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_ENTEI, PetalburgWoods_CelebiEvent_Continue2
	msgbox Text_PetalburgWoods_Celebi_Donthave, MSGBOX_SIGN
	end

PetalburgWoods_CelebiEvent_Continue2::
	msgbox Text_PetalburgWoods_Celebi3, MSGBOX_SIGN
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, PetalburgWoods_CelebiEvent_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_SUICUNE, PetalburgWoods_CelebiBattle
	msgbox Text_PetalburgWoods_Celebi_Donthave, MSGBOX_SIGN
	end

PetalburgWoods_CelebiEvent_End::
	releaseall
	end

PetalburgWoods_CelebiBattle::
	faceplayer
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, Movement_PetalburgWoods_Celebi1
	waitmovement 0
	msgbox Text_PetalburgWoods_Celebi4, MSGBOX_DEFAULT
	seteventmon SPECIES_CELEBI, 45
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement LOCALID_CELEBI, PetalburgWoods_EventScript_CelebiMoves
	waitmovement 0
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PetalburgWoods_CelebiEvent_Won
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, PetalburgWoods_CelebiEvent_Won
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, PetalburgWoods_CelebiEvent_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, PetalburgWoods_CelebiEvent_Ran
	releaseall
	end

PetalburgWoods_CelebiEvent_Won::
	applymovement LOCALID_CELEBI, PetalburgWoods_EventScript_CelebiMoves2
	waitmovement 0
	setflag FLAG_DEFEATEDCELEBI
	clearflag FLAG_CELEBI_EVENT
	end

PetalburgWoods_CelebiEvent_Ran::
	applymovement LOCALID_CELEBI, PetalburgWoods_EventScript_CelebiMoves2
	waitmovement 0
	end

PetalburgWoods_EventScript_CelebiMoves:
	walk_down
	set_visible
	jump_in_place_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

PetalburgWoods_EventScript_CelebiMoves2:
	set_invisible
	walk_up
	step_end

Text_PetalburgWoods_Celebi0:
	.string "L'arbre bruisse doucement.\p"
	.string "Vous sentez une présence. Quelqu'un\n"
	.string "ou quelque chose vous observe…\p"
	.string "Pourtant, aucun Pokémon en vue.$"

Text_PetalburgWoods_Celebi1:
	.string "…\p"
	.string "…\p"
	.string "Vous entendez une voix lointaine.\p"
	.string "M..t.e-m.i .e . . .k. m.n\p"
	.string "…\p"
	.string "M..tre-m.i le Po..mon T.nn.rre…$"

Text_PetalburgWoods_Celebi2:
	.string "…\p"
	.string "…\p"
	.string "Mo..re-m.i .e P.k..on .olc.n$"

Text_PetalburgWoods_Celebi3:
	.string "…\p"
	.string "…\p"
	.string "Mon..e-moi l. P.k..on A.ro.e.$"

Text_PetalburgWoods_Celebi4:
	.string "…\p"
	.string "Quelque chose approche…\p"
	.string "…$"

Text_PetalburgWoods_Celebi_Donthave:
	.string "…\p"
	.string "T. ..e l'.s p…\p"
	.string "Tu ne l'as pas…$"

Movement_PetalburgWoods_Celebi1:
	emote_exclamation_mark
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

PetalburgWoods_Dusclops::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DUSCLOPS, CRY_MODE_NORMAL
	msgbox PetalburgWoods_Text_Dusclops, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PetalburgWoods_Text_Dusclops:
	.string "Ténébro: Téra, téra!$"

PetalburgWoods_Celebi_Sign::
	faceplayer
	goto_if_unset FLAG_PETALBURG_SHRINE_FIRST_TIME, PetalburgWoods_Celebi_SignFirstTime
	goto_if_set FLAG_DEFEATEDCELEBI, PetalburgWoods_Celebi_SignEventFinished
	goto_if_set FLAG_SYS_GAME_CLEAR, PetalburgWoods_Celebi_SignChampion
	msgbox Text_PetalburgWoods_Celebi_Sign, MSGBOX_NPC
	end

PetalburgWoods_Celebi_SignFirstTime::
	faceplayer
	msgbox Text_PetalburgWoods_Celebi_SignFirstTime, MSGBOX_NPC
	setflag FLAG_PETALBURG_SHRINE_FIRST_TIME
	end

PetalburgWoods_Celebi_SignEventFinished::
	faceplayer
	msgbox Text_PetalburgWoods_Celebi_SignEventFinished, MSGBOX_NPC
	end

PetalburgWoods_Celebi_SignChampion::
	faceplayer
	msgbox Text_PetalburgWoods_Celebi_SignEventChampion, MSGBOX_NPC
	end

Text_PetalburgWoods_Celebi_Sign:
	.string "Bonjour, {PLAYER}.\p"
	.string "Dangereux? Non, non. Ne t'inquiète\l"
	.string "pas, j'ai toujours Ténébro avec moi.$"

Text_PetalburgWoods_Celebi_SignFirstTime:
	.string "Oh, un Dresseur…\p"
	.string "Que fais-tu ici, dans ces bois\n"
	.string "sombres et ombragés?\p"
	.string "…\p"
	.string "Ah, je vois, tu es juste de passage.\p"
	.string "Quoi? Ah, moi?\p"
	.string "Je m'occupe simplement du sanctuaire,\n"
	.string "comme je l'ai toujours fait.\p"
	.string "Tu te demandes pourquoi je veille\n"
	.string "sur un vieux sanctuaire au milieu\l"
	.string "du Bois Clémenti, n'est-ce pas?\p"
	.string "Eh bien, ce sanctuaire est spécial.\n"
	.string "Dans ces bois vit un Pokémon\l"
	.string "fabuleux: le Gardien de la Forêt.\p"
	.string "Je veille sur lui depuis plus\n"
	.string "de vingt ans.\p"
	.string "Et je te l'assure, cette histoire\n"
	.string "est aussi vraie que l'air qu'on respire.\p"
	.string "Le Gardien de la Forêt est petit,\n"
	.string "vert, et le contempler, c'est…\p"
	.string "Comme voir l'esprit de la forêt.\p"
	.string "Hélas, la dernière fois que je l'ai\n"
	.string "vu, c'était il y a bien longtemps…\p"
	.string "Où peut bien être le Gardien?\p"
	.string "Enfin, je retourne à mes tâches.\n"
	.string "À bientôt!$"

Text_PetalburgWoods_Celebi_SignEventFinished:
	.string "…\p"
	.string "Je n'en crois pas mes yeux!\n"
	.string "Tu as affronté le Gardien!?\p"
	.string "Je n'oublierai jamais ce moment.\p"
	.string "Je continuerai de veiller sur le\l"
	.string "sanctuaire jusqu'à son retour!$"

Text_PetalburgWoods_Celebi_SignEventChampion:
	.string "Rebonjour, jeune Dresseur.\p"
	.string "Il se passe quelque chose d'étrange\n"
	.string "au sanctuaire du Gardien.\p"
	.string "J'entends de faibles murmures\n"
	.string "autour du grand arbre.\p"
	.string "C'est difficile à comprendre, mais\n"
	.string "on y parle d'un Pokémon Tonnerre,\l"
	.string "d'un Pokémon Volcan et d'un\l"
	.string "Pokémon Aurore…\p"
	.string "Attends… Ces descriptions me\n"
	.string "disent quelque chose… Trois bêtes…\p"
	.string "Mais pas de cette région…?\n"
	.string "D'où pourraient-elles venir?\p"
	.string "Et si elles sont ici, se cachent-elles\n"
	.string "dans des lieux liés à leur élément?\p"
	.string "Si tu as le temps, tu devrais peut-être\n"
	.string "enquêter. Qu'en dis-tu?$"

PetalburgWoods_EventScript_DevonResearcherLeft::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherLeft
	waitmovement 0
	applymovement LOCALID_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaApproachPlayer
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitLeft
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherRight::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherRight
	waitmovement 0
	applymovement LOCALID_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitRight
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherIntro::
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherLookAround
	waitmovement 0
	msgbox PetalburgWoods_Text_NotAOneToBeFound, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_DevonResearcherPostBattle::
	msgbox PetalburgWoods_Text_YouveGotSomeNerve, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GRUNT, PetalburgWoods_Movement_AquaRunAway
	waitmovement 0
	removeobject LOCALID_GRUNT
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox PetalburgWoods_Text_ThatWasAwfullyClose, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_BagFull
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_BagFull::
	msgbox PetalburgWoods_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_DevonResearcherFinish::
	msgbox PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro, MSGBOX_DEFAULT
	applymovement LOCALID_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherStartExit
	waitmovement 0
	msgbox PetalburgWoods_Text_ICantBeWastingTime, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_RemoveDevonResearcher::
	removeobject LOCALID_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	releaseall
	end

PetalburgWoods_Movement_DevonResearcherLookAround:
	face_up
	delay_16
	delay_4
	face_right
	delay_16
	delay_8
	face_left
	delay_16
	delay_8
	face_down
	delay_16
	face_right
	delay_16
	delay_8
	face_up
	delay_16
	step_end

PetalburgWoods_Movement_DevonResearcherExitLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft:
	delay_16
	face_player
	walk_down
	walk_down
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerRight:
	delay_16
	face_player
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PetalburgWoods_Movement_DevonResearcherExitRight:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_WatchResearcherLeave:
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight:
	walk_fast_down
	walk_fast_right
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherStartExit:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	face_up
	step_end

PetalburgWoods_Movement_AquaApproachResearcherLeft:
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaBackOff:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

PetalburgWoods_Movement_AquaRunAway:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachResearcherRight:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaEntrance:
	walk_down
	walk_down
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachPlayer:
	walk_down
	step_end

PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_StayOutOfTallGrass, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRACLE_SEED, PetalburgWoods_EventScript_ExplainMiracleSeed
	msgbox PetalburgWoods_Text_TryUsingThisItem, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRACLE_SEED
	release
	end

PetalburgWoods_EventScript_ExplainMiracleSeed::
	msgbox PetalburgWoods_Text_MiracleSeedExplanation, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_TrainerTipsExperience, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_TrainerTipsPP, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Lyle::
	trainerbattle_single TRAINER_LYLE, PetalburgWoods_Text_GoBugPokemonTeam, PetalburgWoods_Text_ICouldntWin
	msgbox PetalburgWoods_Text_ImOutOfPokeBalls, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_NotAOneToBeFound:
	.string "Humm…\n"
	.string "Rien du tout…$"

PetalburgWoods_Text_HaveYouSeenShroomish:
	.string "Salut! T'aurais pas vu un Pokémon\n"
	.string "appelé Balignon dans le coin?\p"
	.string "J'aime beaucoup ce Pokémon.$"

PetalburgWoods_Text_IWasGoingToAmbushYou:
	.string "Je voulais te piéger, mais ça fait\n"
	.string "une éternité que tu traînes dans le\l"
	.string "Bois Clémenti!\p"
	.string "Ras l'bol d'attendre! Alors me voilà!$"

PetalburgWoods_Text_HandOverThosePapers:
	.string "Toi! Le Chercheur DE Devon!\p"
	.string "Donne-moi ces papiers!$"

PetalburgWoods_Text_YouHaveToHelpMe:
	.string "Oh, hé!\p"
	.string "Tu es un Dresseur de Pokémon, non?\n"
	.string "Il faut que tu m'aides. S'il te plaît!$"

PetalburgWoods_Text_NoOneCrossesTeamAqua:
	.string "Hum? Tu penses faire quoi?\n"
	.string "Comment! Tu vas le défendre?\p"
	.string "La Team Aqua n'a jamais de pitié pour\n"
	.string "ses ennemis. Pas même pour un enfant!\p"
	.string "Viens te battre!$"

PetalburgWoods_Text_YoureKiddingMe:
	.string "Tu m'as bluffé! Quelle force!$"

PetalburgWoods_Text_YouveGotSomeNerve:
	.string "Grrr… Tu as eu le culot de t'opposer\n"
	.string "à la Team Aqua!\p"
	.string "Viens et affronte-moi de nouveau!\p"
	.string "C'est ce que j'aurais aimé te dire,\n"
	.string "mais je suis à court de Pokémon…\p"
	.string "Et en plus, nous, la Team Aqua, on a\n"
	.string "quelque chose à faire à Mérouville.\p"
	.string "Ça va pour aujourd'hui. J'te laisse\n"
	.string "filer!$"

PetalburgWoods_Text_ThatWasAwfullyClose:
	.string "Ouf…\n"
	.string "Il s'en est fallu de peu!\p"
	.string "Grâce à toi, il ne m'a pas volé ces\n"
	.string "importants papiers.\p"
	.string "Je sais! Pour te remercier, je vais te\n"
	.string "donner cette Super Ball.$"

PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro:
	.string "Cette brute de la Team Aqua n'a-t-elle\n"
	.string "pas dit qu'ils avaient quelque chose à\l"
	.string "faire à Mérouville?$"

PetalburgWoods_Text_ICantBeWastingTime:
	.string "Oh là là! C'est une catastrophe!\n"
	.string "Je n'ai pas de temps à perdre!$"

PetalburgWoods_Text_YoureLoadedWithItems:
	.string "Tu croules sous les objets. Je ne peux\n"
	.string "pas te donner cette Super Ball.$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "J'ai attrapé tout un tas de Pokémon!\p"
	.string "Allez, allez, allez!\n"
	.string "Mon équipe de Pokémon Insecte!$"

PetalburgWoods_Text_ICouldntWin:
	.string "J'avais tous ces Pokémon et\n"
	.string "je n'ai même pas gagné…$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "J'ai attrapé tout un tas de Pokémon.\n"
	.string "Maintenant, je n'ai plus de Poké Balls.$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "Si t'emmènes des Pokémon Insecte à\n"
	.string "l'école, t'es tout de suite populaire!$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "Je n'peux pas être populaire\n"
	.string "si je perds.$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "Quand tu as un gros Pokémon Insecte,\n"
	.string "les gens te respectent.$"

PetalburgWoods_Text_IWantRematch1:
	.string "J'aurai ma revanche dès que mes\n"
	.string "Pokémon Insecte auront grandi!\p"
	.string "Je vais t'enregistrer dans mon PokéNav!$"

PetalburgWoods_Text_IWantRematch2:
	.string "J'aurai ma revanche dès que mes\n"
	.string "Pokémon Insecte auront grandi!\p"
	.string "Je vais t'enregistrer dans mon PokéNav!$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "Mon Pokémon Insecte a grandi.\n"
	.string "Je vais redevenir populaire.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "Je n'peux pas être populaire\n"
	.string "si je perds.$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "On devient populaire quand on a des\n"
	.string "Pokémon puissants, pas vrai?\p"
	.string "Alors je m'entraîne dur.$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "Yo, là!\n"
	.string "Ça baigne pour tes Pokémon?\p"
	.string "Si tes Pokémon sont faibles et que tu\n"
	.string "ne veux pas te battre, il vaut mieux ne\l"
	.string "pas t'attarder dans les hautes herbes.$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "Parfois, il y a des choses par terre\n"
	.string "qu'on ne peut même pas voir.\p"
	.string "C'est pour ça que je fais toujours\n"
	.string "attention où je marche.$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "Oh, génial! C'est le Badge de l'Arène de\n"
	.string "Mérouville!\p"
	.string "Tu dois être Dresseur.\n"
	.string "Tu devrais essayer d'utiliser cet objet.$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "C'est un Grain Miracl.\n"
	.string "Lorsqu'un Pokémon tient cet objet, ses \l"
	.string "attaques Plante sont plus puissantes.\p"
	.string "Mais il existe d'autres objets tout\n"
	.string "aussi pratiques, que les Pokémon\l"
	.string "peuvent porter.$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "Conseils aux Dresseurs\p"
	.string "Tout Pokémon apparaissant au combat,\n"
	.string "même une fois, reçoit des points Exp.\p"
	.string "Pour faire progresser un Pokémon\n"
	.string "faible, placez-le en tête d'équipe.\p"
	.string "Dès le début du combat, échangez-le.\n"
	.string "Il recevra ainsi des points Exp. sans\l"
	.string "prendre le moindre risque.$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "Conseils aux Dresseurs\p"
	.string "En plus des Points de Vie (PV), les\n"
	.string "Pokémon ont des Points DE Pouvoir (PP)\l"
	.string "pour utiliser les capacités au combat.\p"
	.string "Si un Pokémon n'a plus de PP, il faut\n"
	.string "l'emmener dans un Centre Pokémon.$"

