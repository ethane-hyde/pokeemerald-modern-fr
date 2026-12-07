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
	.string "The tree shakes softly.\p"
	.string "You sense a presence. Someone or\n"
	.string "something is watching you…\p"
	.string "Yet, no Pokémon is in sight.$"

Text_PetalburgWoods_Celebi1:
	.string ". . . \p"
	.string ". . . \p"
	.string "You can hear a dim voice.\p"
	.string "S..w .. ..e . . .er . k. on\p"
	.string ". . . \p"
	.string "S..w me the Thund.r Po..mon…$"

Text_PetalburgWoods_Celebi2:
	.string ". . . \p"
	.string ". . . \p"
	.string "Sh.. me .he .olcano . ..mon$"

Text_PetalburgWoods_Celebi3:
	.string ". . . \p"
	.string ". . . \p"
	.string "Sho.. me t.. Au.ora …émon.$"

Text_PetalburgWoods_Celebi4:
	.string ". . . \p"
	.string "Something is approaching…\p"
	.string ". . . $"

Text_PetalburgWoods_Celebi_Donthave:
	.string ". . . \p"
	.string "..u d..'t h… i….\p"
	.string "You don't have it…$"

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
	.string "Dusky: Dusk, dusk!$"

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
	.string "Hi, {PLAYER}.\p"
	.string "Dangerous? No, no. Don’t worry.\l"
	.string "I always have Dusky with me.$"

Text_PetalburgWoods_Celebi_SignFirstTime:
	.string "Oh, a trainer…\p"
	.string "What are you doing here in these\n"
	.string "dark, shady woods?\p"
	.string ". . .\p"
	.string "Oh, I see - you’re just passing by.\p"
	.string "What? Ah, me?\p"
	.string "I’m simply tending to the shrine,\n"
	.string "as I always have.\p"
	.string "You’re wondering why I take care of\n"
	.string "an old shrine in the middle of\l"
	.string "Petalburg Woods, aren’t you?\p"
	.string "Well, this shrine is special.\n"
	.string "In these woods lives a Mythical\l"
	.string "Pokémon - the Forest Guardian.\p"
	.string "I’ve been watching over it for\n"
	.string "more than twenty years.\p"
	.string "And I can assure you, this story\n"
	.string "is as real as the air we breathe.\p"
	.string "The Forest Guardian is small, green,\n"
	.string "and gazing at it feels…\p"
	.string "Like seeing the spirit of the forest.\p"
	.string "Sadly, I last saw it many, many\n"
	.string "years ago…\p"
	.string "Where could the Guardian be now?\p"
	.string "Anyway, I’ll continue my duties.\n"
	.string "See you soon!$"

Text_PetalburgWoods_Celebi_SignEventFinished:
	.string ". . .\p"
	.string "I can hardly believe my eyes!\n"
	.string "You actually battled the Guardian!?\p"
	.string "I’ll never forget this moment.\p"
	.string "I’ll keep tending to the shrine\l"
	.string "until the Guardian returns!$"

Text_PetalburgWoods_Celebi_SignEventChampion:
	.string "Hello again, young Trainer.\p"
	.string "Something strange is happening\n"
	.string "with the Guardian shrine.\p"
	.string "I’ve been hearing faint muttering\n"
	.string "around the large tree.\p"
	.string "It’s hard to make out, but it speaks\n"
	.string "of a Thunder, Volcano,\l"
	.string "and Aurora Pokémon…\p"
	.string "Wait… I know those descriptions…\n"
	.string "Three beasts… but…\p"
	.string "Not from this region…?\n"
	.string "Where could they be from?\p"
	.string "And if they’re here, could they be\n"
	.string "hiding in places tied to their\l"
	.string "elements?\p"
	.string "If you have time, perhaps you should\n"
	.string "investigate. What do you think?$"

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
	.string "Salut! T'aurais pas vu un POKéMON\n"
	.string "appelé BALIGNON dans le coin?\p"
	.string "J'aime beaucoup ce POKéMON.$"

PetalburgWoods_Text_IWasGoingToAmbushYou:
	.string "Je voulais te piéger, mais ça fait\n"
	.string "une éternité que tu traînes dans le\l"
	.string "BOIS CLEMENTI!\p"
	.string "Ras l'bol d'attendre! Alors me voilà!$"

PetalburgWoods_Text_HandOverThosePapers:
	.string "Toi! Le CHERCHEUR DE DEVON!\p"
	.string "Donne-moi ces papiers!$"

PetalburgWoods_Text_YouHaveToHelpMe:
	.string "Oh, hé!\p"
	.string "Tu es un DRESSEUR de POKéMON, non?\n"
	.string "Il faut que tu m'aides. S'il te plaît!$"

PetalburgWoods_Text_NoOneCrossesTeamAqua:
	.string "Hum? Tu penses faire quoi?\n"
	.string "Comment! Tu vas le défendre?\p"
	.string "La TEAM AQUA n'a jamais de pitié pour\n"
	.string "ses ennemis. Pas même pour un enfant!\p"
	.string "Viens te battre!$"

PetalburgWoods_Text_YoureKiddingMe:
	.string "Tu m'as bluffé! Quelle force!$"

PetalburgWoods_Text_YouveGotSomeNerve:
	.string "Grrr… Tu as eu le culot de t'opposer\n"
	.string "à la TEAM AQUA!\p"
	.string "Viens et affronte-moi de nouveau!\p"
	.string "C'est ce que j'aurais aimé te dire,\n"
	.string "mais je suis à court de POKéMON…\p"
	.string "Et en plus, nous, la TEAM AQUA, on a\n"
	.string "quelque chose à faire à MEROUVILLE.\p"
	.string "Ça va pour aujourd'hui. J'te laisse\n"
	.string "filer!$"

PetalburgWoods_Text_ThatWasAwfullyClose:
	.string "Ouf…\n"
	.string "Il s'en est fallu de peu!\p"
	.string "Grâce à toi, il ne m'a pas volé ces\n"
	.string "importants papiers.\p"
	.string "Je sais! Pour te remercier, je vais te\n"
	.string "donner cette SUPER BALL.$"

PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro:
	.string "Cette brute de la TEAM AQUA n'a-t-elle\n"
	.string "pas dit qu'ils avaient quelque chose à\l"
	.string "faire à MEROUVILLE?$"

PetalburgWoods_Text_ICantBeWastingTime:
	.string "Oh là là! C'est une catastrophe!\n"
	.string "Je n'ai pas de temps à perdre!$"

PetalburgWoods_Text_YoureLoadedWithItems:
	.string "Tu croules sous les objets. Je ne peux\n"
	.string "pas te donner cette SUPER BALL.$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "J'ai attrapé tout un tas de POKéMON!\p"
	.string "Allez, allez, allez!\n"
	.string "Mon équipe de POKéMON INSECTE!$"

PetalburgWoods_Text_ICouldntWin:
	.string "J'avais tous ces POKéMON et\n"
	.string "je n'ai même pas gagné…$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "J'ai attrapé tout un tas de POKéMON.\n"
	.string "Maintenant, je n'ai plus de POKé BALLS.$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "Si t'emmènes des POKéMON INSECTE à\n"
	.string "l'école, t'es tout de suite populaire!$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "Je n'peux pas être populaire\n"
	.string "si je perds.$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "Quand tu as un gros POKéMON INSECTE,\n"
	.string "les gens te respectent.$"

PetalburgWoods_Text_IWantRematch1:
	.string "J'aurai ma revanche dès que mes\n"
	.string "POKéMON INSECTE auront grandi!\p"
	.string "Je vais t'enregistrer dans mon POKéNAV!$"

PetalburgWoods_Text_IWantRematch2:
	.string "J'aurai ma revanche dès que mes\n"
	.string "POKéMON INSECTE auront grandi!\p"
	.string "Je vais t'enregistrer dans mon POKéNAV!$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "Mon POKéMON INSECTE a grandi.\n"
	.string "Je vais redevenir populaire.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "Je n'peux pas être populaire\n"
	.string "si je perds.$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "On devient populaire quand on a des\n"
	.string "POKéMON puissants, pas vrai?\p"
	.string "Alors je m'entraîne dur.$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "Yo, là!\n"
	.string "Ça baigne pour tes POKéMON?\p"
	.string "Si tes POKéMON sont faibles et que tu\n"
	.string "ne veux pas te battre, il vaut mieux ne\l"
	.string "pas t'attarder dans les hautes herbes.$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "Parfois, il y a des choses par terre\n"
	.string "qu'on ne peut même pas voir.\p"
	.string "C'est pour ça que je fais toujours\n"
	.string "attention où je marche.$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "Oh, génial! C'est le BADGE de l'ARENE de\n"
	.string "MEROUVILLE!\p"
	.string "Tu dois être DRESSEUR.\n"
	.string "Tu devrais essayer d'utiliser cet objet.$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "C'est un GRAIN MIRACL.\n"
	.string "Lorsqu'un POKéMON tient cet objet, ses \l"
	.string "attaques PLANTE sont plus puissantes.\p"
	.string "Mais il existe d'autres objets tout\n"
	.string "aussi pratiques, que les POKéMON\l"
	.string "peuvent porter.$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "Trainer Tips\p"
	.string "Any Pokémon that appears even once\n"
	.string "in a battle is awarded Exp. Points.\p"
	.string "To raise a weak Pokémon, put it at the\n"
	.string "left of the team list.\p"
	.string "As soon as a battle starts, switch it\n"
	.string "out. It will earn Exp. Points without\l"
	.string "being exposed to any harm.$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "CONSEILS AUX DRESSEURS\p"
	.string "En plus des POINTS DE VIE (PV), les\n"
	.string "POKéMON ont des POINTS DE POUVOIR (PP)\l"
	.string "pour utiliser les capacités au combat.\p"
	.string "Si un POKéMON n'a plus de PP, il faut\n"
	.string "l'emmener dans un CENTRE POKéMON.$"

