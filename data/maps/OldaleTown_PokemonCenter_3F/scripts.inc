OldaleTown_PokemonCenter_3F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WonderTrade_OnFrame
	.byte 0

WonderTrade_OnFrame:
	map_script_2 VAR_WONDERTRADE, 0, EventScript_FirstTimeWonder_Unlimited  @0 is unlimited
	map_script_2 VAR_WONDERTRADE, 1, EventScript_FirstTimeWonder_Limited    @1 is limited
	.2byte 0															    @2 doesn't trigger first time text

SetWonderTradeModeLimited:
	setvar VAR_WONDERTRADE, 1
	return

EventScript_FirstTimeWonder_Unlimited: @0 is unlimited
	lockall
	msgbox EventScript_FirstTimeWonder_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Wondertrade_Movement_PlayerApproachCounter
	waitmovement 0
	delay 30
	msgbox EventScript_FirstTimeWonder_Text_Unlimited, MSGBOX_DEFAULT
	closemessage
	setvar VAR_WONDERTRADE, 2 @2 doesn't trigger first time text
	releaseall
	end

EventScript_FirstTimeWonder_Limited: @1 is limited
	lockall
	msgbox EventScript_FirstTimeWonder_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Wondertrade_Movement_PlayerApproachCounter
	waitmovement 0
	delay 30
	msgbox EventScript_FirstTimeWonder_Text, MSGBOX_DEFAULT
	closemessage
	setvar VAR_WONDERTRADE, 2 @2 doesn't trigger first time text
	releaseall
	end

Wondertrade_Movement_PlayerApproachCounter:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

EventScript_DoWonderTrade::
	goto_if_unset FLAG_WT_ENABLED, EventScript_WTNotActiveYet_NoWT
	goto_if_set FLAG_UNLIMITIED_WONDERTRADE, EventScript_DoWonderTradeStartNoLimit
	special CheckIfRandomizerIsActive
	goto_if_unset FLAG_WT_ENABLED_RANDOMIZER, EventScript_DoWonderTradeStart
	special CheckIfChallengesAreActive
	goto_if_set FLAG_WONDERTRADE3, EventScript_NoMoreForToday
	goto_if_set FLAG_NO_WT_BECAUSE_CHALLENGE, EventScript_WTChallenges
	goto_if_unset FLAG_WONDERTRADE1, EventScript_DoWonderTradeFirstTrade
	goto_if_unset FLAG_WONDERTRADE2, EventScript_DoWonderTradeSecondTrade
	goto_if_unset FLAG_WONDERTRADE3, EventScript_DoWonderTradeThirdTrade
	end

EventScript_DoWonderTradeStart:
	goto_if_unset FLAG_BADGE05_GET, EventScript_WTNotActiveYet
	msgbox EventScript_DoWonderTrade_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	special CheckIfChallengesAreActive
	goto_if_set FLAG_WONDERTRADE3, EventScript_NoMoreForToday
	goto_if_set FLAG_NO_WT_BECAUSE_CHALLENGE, EventScript_WTChallenges
	goto_if_unset FLAG_WONDERTRADE1, EventScript_DoWonderTradeFirstTrade
	goto_if_unset FLAG_WONDERTRADE2, EventScript_DoWonderTradeSecondTrade
	goto_if_unset FLAG_WONDERTRADE3, EventScript_DoWonderTradeThirdTrade
	end

EventScript_WTChallenges::
	goto_if_unset FLAG_SYS_GAME_CLEAR, EventScript_WTChallengesCancel
	goto_if_unset FLAG_WONDERTRADE1, EventScript_DoWonderTradeFirstTrade
	goto_if_unset FLAG_WONDERTRADE2, EventScript_DoWonderTradeSecondTrade
	goto_if_unset FLAG_WONDERTRADE3, EventScript_DoWonderTradeThirdTrade
	end

EventScript_WTChallengesCancel::
	msgbox EventScript_DoWonderTrade_Text_Challenges, MSGBOX_DEFAULT
	closemessage
	end

EventScript_WTNotActiveYet::
	msgbox EventScript_DoWonderTrade_Text_FiveBadges, MSGBOX_DEFAULT
	closemessage
	end

EventScript_WTNotActiveYet_NoWT::
	msgbox EventScript_DoWonderTrade_Text_EnableAfterBeatingGame, MSGBOX_DEFAULT
	closemessage
	end

EventScript_DoWonderTradeFirstTrade::
	setflag FLAG_WONDERTRADE1
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, 0, EventScript_DoWonderTradeCancelSaveFirstTrade
	special ChoosePartyMon
	waitstate
	goto EventScript_DoWonderTradeTrade

EventScript_DoWonderTradeCancelSaveFirstTrade::
	clearflag FLAG_WONDERTRADE1
	msgbox EventScript_DoWonderTrade_Text_Done, MSGBOX_DEFAULT
	closemessage
	end

EventScript_DoWonderTradeSecondTrade::
	setflag FLAG_WONDERTRADE2
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, 0, EventScript_DoWonderTradeCancelSaveSecondTrade
	special ChoosePartyMon
	waitstate
	goto EventScript_DoWonderTradeTrade

EventScript_DoWonderTradeCancelSaveSecondTrade::
	clearflag FLAG_WONDERTRADE2
	msgbox EventScript_DoWonderTrade_Text_Done, MSGBOX_DEFAULT
	closemessage
	end

EventScript_DoWonderTradeThirdTrade::
	setflag FLAG_WONDERTRADE3
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, 0, EventScript_DoWonderTradeCancelSaveThirdTrade
	special ChoosePartyMon
	waitstate
	goto EventScript_DoWonderTradeTrade

EventScript_DoWonderTradeCancelSaveThirdTrade::
	clearflag FLAG_WONDERTRADE3
	msgbox EventScript_DoWonderTrade_Text_Done, MSGBOX_DEFAULT
	closemessage
	end

EventScript_DoWonderTradeStartNoLimit::
	goto_if_unset FLAG_BADGE05_GET, EventScript_WTNotActiveYet
	msgbox EventScript_DoWonderTrade_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	special CheckIfChallengesAreActive
	goto_if_set FLAG_NO_WT_BECAUSE_CHALLENGE, EventScript_WTChallengesUnlimited
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, 0, EventScript_DoWonderTradeCancelSaveThirdTrade
	special ChoosePartyMon
	waitstate
	goto EventScript_DoWonderTradeTrade

EventScript_WTChallengesUnlimited::
	goto_if_unset FLAG_SYS_GAME_CLEAR, EventScript_WTChallengesCancel
	return

EventScript_DoWonderTradeTrade::
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge EventScript_End
	copyvar VAR_0x8005, VAR_0x8004
	special CreateWonderTradePokemon
	special DoInGameTradeScene
	waitstate
	special ForceSaveGame
	waitstate
	msgbox EventScript_DoWonderTrade_Text_Done, MSGBOX_DEFAULT
	closemessage
	end

EventScript_NoMoreForToday::
	msgbox EventScript_NoMoreForToday_Text, MSGBOX_DEFAULT
	closemessage
	end

EventScript_End::
	end

EventScript_FirstTimeWonder_Text_Welcome:
	.string "Bonjour!\p"
	.string "C'est sans doute votre première\n"
	.string "visite ici.\p"
	.string "Je vais vous montrer comment\n"
	.string "fonctionne la Station d'Échange\l"
	.string "Miracle du Centre Pokémon.\p"
	.string "D'abord, je dois vous faire visiter\n"
	.string "cet étage de notre Centre Pokémon.\p"
	.string "Par ici, s'il vous plaît.$"

EventScript_FirstTimeWonder_Text:
	.string "Laissez-moi vous expliquer comment\n"
	.string "fonctionne la Station d'Échange\l"
	.string "Miracle.\p"
	.string "L'Échange Miracle est une nouvelle\n"
	.string "technologie de la Devon Sarl qui\l"
	.string "permet d'échanger anonymement.\p"
	.string "Envoyez un Pokémon et recevez-en\n"
	.string "un autre en retour!\p"
	.string "Vous ne savez pas ce que vous allez\n"
	.string "recevoir, et l'autre non plus.\l"
	.string "C'est ça qui est amusant!\p"
	.string "Pour ne pas surcharger le serveur,\n"
	.string "seuls 3 Échanges Miracle sont\l"
	.string "possibles par jour.\p"
	.string "Bons Échanges Miracle!$"

EventScript_FirstTimeWonder_Text_Unlimited:
	.string "Laissez-moi vous expliquer comment\n"
	.string "fonctionne la Station d'Échange\l"
	.string "Miracle.\p"
	.string "L'Échange Miracle est une nouvelle\n"
	.string "technologie de la Devon Sarl qui\l"
	.string "permet d'échanger anonymement.\p"
	.string "Envoyez un Pokémon et recevez-en\n"
	.string "un autre en retour!\p"
	.string "Vous ne savez pas ce que vous allez\n"
	.string "recevoir, et l'autre non plus.\l"
	.string "C'est ça qui est amusant!\p"
	.string "Bons Échanges Miracle!$"

EventScript_DoWonderTrade_Text_Welcome:
	.string "Bienvenue à la Station d'Échange\n"
	.string "Miracle du Centre Pokémon!\p"
	.string "Avant de choisir le Pokémon à\n"
	.string "échanger, je dois sauvegarder\l"
	.string "votre partie.$"

EventScript_NoMoreForToday_Text:
	.string "Oh! Vous avez déjà utilisé vos\n"
	.string "3 échanges du jour.\p"
	.string "Revenez demain!$"

EventScript_DoWonderTrade_Text_Done:
	.string "Nous espérons que cet Échange\n"
	.string "Miracle vous a plu!$"

EventScript_DoWonderTrade_Text_Challenges:
	.string "Il semble que vous ayez des défis\n"
	.string "actifs. Revenez après avoir\l"
	.string "vaincu la Ligue Pokémon.$"

EventScript_DoWonderTrade_Text_FiveBadges:
	.string "Hélas, le système d'Échange Miracle\n"
	.string "n'est pas encore actif. Revenez\l"
	.string "plus tard.$"

EventScript_DoWonderTrade_Text_EnableAfterBeatingGame:
	.string "Hélas, le système d'Échange Miracle\n"
	.string "n'est pas encore actif. Revenez\l"
	.string "quand vous serez Maître!$"
