.set LOCALID_WOMAN_1, 19
.set LOCALID_MAN_1, 20

LilycoveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, LilycoveCity_OnLoad
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	.byte 0

LilycoveCity_OnTransition:
	callnative ChangeEncounterTable
	setflag FLAG_VISITED_LILYCOVE_CITY
	setvar VAR_CONTEST_HALL_STATE, 0
	setflag FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	call Common_EventScript_SetupRivalGfxId
	end

LilycoveCity_OnLoad:
	call_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_SetWailmerMetatiles
	end

LilycoveCity_EventScript_SetWailmerMetatiles::
	setmetatile 76, 12, METATILE_Lilycove_Wailmer0, TRUE
	setmetatile 77, 12, METATILE_Lilycove_Wailmer1, TRUE
	setmetatile 76, 13, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 13, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 76, 14, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 77, 14, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 76, 15, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 15, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 77, 16, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 78, 16, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 77, 17, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 78, 17, METATILE_Lilycove_Wailmer3, TRUE
	return

LilycoveCity_EventScript_BerryGentleman::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_LILYCOVE_RECEIVED_BERRY, LilycoveCity_EventScript_ReceivedBerry
	msgbox LilycoveCity_Text_BerrySuitsYou, MSGBOX_DEFAULT
	random 10
	addvar VAR_RESULT, FIRST_BERRY_INDEX
	giveitem VAR_RESULT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_LILYCOVE_RECEIVED_BERRY
	msgbox LilycoveCity_Text_BecauseYoureTrainer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ReceivedBerry::
	msgbox LilycoveCity_Text_PokeblocksSuitPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man3::
	msgbox LilycoveCity_Text_ContestHallInTown, MSGBOX_NPC
	end

LilycoveCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_GirlAquaGone
	msgbox LilycoveCity_Text_StrangeCaveInCove, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_GirlAquaGone::
	msgbox LilycoveCity_Text_GoingToMoveDeleterForHMs, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_RichBoy::
	msgbox LilycoveCity_Text_ImFromKanto, MSGBOX_NPC
	end

LilycoveCity_EventScript_Sailor2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Sailor2AquaGone
	msgbox LilycoveCity_Text_TeamAquaBeenTrainingWailmer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor2AquaGone::
	msgbox LilycoveCity_Text_SomeonePuntedTeamAquaOut, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Woman2AquaGone
	msgbox LilycoveCity_Text_SomeoneStoleMyPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2AquaGone::
	msgbox LilycoveCity_Text_MissingPokemonCameBack, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man2::
	msgbox LilycoveCity_Text_ImArtDealer, MSGBOX_NPC
	end

LilycoveCity_EventScript_ExpertM1::
	msgbox LilycoveCity_Text_SeaRemainsForeverYoung, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertF::
	msgbox LilycoveCity_Text_SixtyYearsAgoHusbandProposed, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertM2::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, LilycoveCity_EventScript_ExpertM2AquaGone
	msgbox LilycoveCity_Text_TeamAquaRenovatedCavern, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ExpertM2AquaGone::
	msgbox LilycoveCity_Text_TeamAquaLotGoneForGood, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor1::
	msgbox LilycoveCity_Text_HeardTowerCalledSkyPillar, MSGBOX_NPC
	end

LilycoveCity_EventScript_FatMan::
	msgbox LilycoveCity_Text_SawTallTowerOnRoute131, MSGBOX_NPC
	end

LilycoveCity_EventScript_Man1::
	lockall
	msgbox LilycoveCity_Text_JustArrivedAndSawRarePokemon, MSGBOX_NPC
	applymovement LOCALID_MAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_Woman1::
	lockall
	msgbox LilycoveCity_Text_HoneymoonVowToSeeRarePokemon, MSGBOX_NPC
	applymovement LOCALID_WOMAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_CitySign::
	msgbox LilycoveCity_Text_CitySign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_GymSign::
	msgbox LilycoveCity_Text_GymSign, MSGBOX_SIGN
	end

LilycoveCity_Text_GymSign:
	.string "Arène d'Hyper Training.\p"
	.string "Maximisez facilement le potentiel\n"
	.string "de vos Pokémon!$"

LilycoveCity_EventScript_ContestHallSign::
	msgbox LilycoveCity_Text_ContestHallSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MotelSign::
	msgbox LilycoveCity_Text_MotelSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MuseumSign::
	lockall
	specialvar VAR_0x8004, CountPlayerMuseumPaintings
	switch VAR_0x8004
	case 0, LilycoveCity_EventScript_MuseumSignNoPaintings
	msgbox LilycoveCity_Text_MuseumSignPlayersExhibit, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_MuseumSignNoPaintings::
	msgbox LilycoveCity_Text_MuseumSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_HarborSignFerryReady
	msgbox LilycoveCity_Text_HarborSignUnderConstruction, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSignFerryReady::
	msgbox LilycoveCity_Text_HarborSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_TrainerFanClubSign::
	msgbox LilycoveCity_Text_TrainerFanClubSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_DepartmentStoreSign::
	msgbox LilycoveCity_Text_DepartmentStoreSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MoveDeletersHouseSign::
	msgbox LilycoveCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_WailmerTrainerGrunt::
	lockall
	goto_if_set FLAG_MET_WAILMER_TRAINER, LilycoveCity_EventScript_MetWailmerTrainer
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_Text_GetLostMessingUpTraining, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_MET_WAILMER_TRAINER
	releaseall
	end

LilycoveCity_EventScript_MetWailmerTrainer::
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_AquaGrunt1::
	msgbox LilycoveCity_Text_MovedLootIntoHideoutToday, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt2::
	msgbox LilycoveCity_Text_ChanceToDoBigThings, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt3::
	msgbox LilycoveCity_Text_DontGoNearCaveInCove, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt4::
	msgbox LilycoveCity_Text_IfWorldBecomesOurs, MSGBOX_NPC
	end

LilycoveCity_EventScript_Rival::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LilycoveCity_EventScript_May
	goto_if_eq VAR_RESULT, FEMALE, LilycoveCity_EventScript_Brendan
	end

LilycoveCity_EventScript_May::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	call_if_set FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_MayAskToBattleAgain
	call_if_unset FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_MayAskToBattle
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DeclineMayBattle
	msgbox LilycoveCity_Text_MayWontBeBeaten, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleMayTreecko
	case 1, LilycoveCity_EventScript_BattleMayTorchic
	case 2, LilycoveCity_EventScript_BattleMayMudkip
	end

LilycoveCity_EventScript_MayAskToBattleAgain::
	msgbox LilycoveCity_Text_MayBattleMe, MSGBOX_YESNO
	return

LilycoveCity_EventScript_MayAskToBattle::
	msgbox LilycoveCity_Text_MayShoppingLetsBattle, MSGBOX_YESNO
	return

LilycoveCity_EventScript_DeclineMayBattle::
	setflag FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE
	msgbox LilycoveCity_Text_MayNotRaisingPokemon, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

LilycoveCity_EventScript_Brendan::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	call_if_set FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_BrendanAskToBattleAgain
	call_if_unset FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, LilycoveCity_EventScript_BrendanAskToBattle
	goto_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DeclineBrendanBattle
	msgbox LilycoveCity_Text_BrendanWontBeBeaten, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleBrendanTreecko
	case 1, LilycoveCity_EventScript_BattleBrendanTorchic
	case 2, LilycoveCity_EventScript_BattleBrendanMudkip
	end

LilycoveCity_EventScript_BrendanAskToBattleAgain::
	msgbox LilycoveCity_Text_BrendanBattleMe, MSGBOX_YESNO
	return

LilycoveCity_EventScript_BrendanAskToBattle::
	msgbox LilycoveCity_Text_BrendanShoppingLetsBattle, MSGBOX_YESNO
	return

LilycoveCity_EventScript_DeclineBrendanBattle::
	setflag FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE
	msgbox LilycoveCity_Text_BrendanNoConfidence, MSGBOX_DEFAULT
	savebgm MUS_DUMMY
	fadedefaultbgm
	release
	end

LilycoveCity_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TREECKO, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_TORCHIC, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_LILYCOVE_MUDKIP, LilycoveCity_Text_MayDefeat
	goto LilycoveCity_EventScript_DefeatedMay
	end

LilycoveCity_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TREECKO, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TORCHIC, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_MUDKIP, LilycoveCity_Text_BrendanDefeat
	goto LilycoveCity_EventScript_DefeatedBrendan
	end

LilycoveCity_EventScript_DefeatedMay::
	msgbox LilycoveCity_Text_MayGoingBackToLittleroot, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_BADGE06_GET, LilycoveCity_EventScript_CheckFinalBadge
	call_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_MayCollectBadges
	call_if_eq VAR_RESULT, TRUE, LilycoveCity_EventScript_MayPokemonLeague
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_PICHU_DOLL
	goto LilycoveCity_EventScript_RivalFlyAway
	end

LilycoveCity_EventScript_CheckFinalBadge::
	goto_if_set FLAG_BADGE08_GET, LilycoveCity_EventScript_HasFinalBadge
	return

LilycoveCity_EventScript_HasFinalBadge::
	setvar VAR_RESULT, TRUE
	return

LilycoveCity_EventScript_MayCollectBadges::
	msgbox LilycoveCity_Text_MayYouGoingToCollectBadges, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_MayPokemonLeague::
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_MayBattleFrontier
	msgbox LilycoveCity_Text_MayYouGoingToPokemonLeague, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_MayBattleFrontier::
	msgbox LilycoveCity_Text_MayYouGoingToBattleFrontier, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DefeatedBrendan::
	msgbox LilycoveCity_Text_BrendanGoingBackToLittleroot, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_BADGE06_GET, LilycoveCity_EventScript_CheckFinalBadge
	call_if_eq VAR_RESULT, FALSE, LilycoveCity_EventScript_BrendanCollectBadges
	call_if_eq VAR_RESULT, TRUE, LilycoveCity_EventScript_BrendanPokemonLeague
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_SWABLU_DOLL
	goto LilycoveCity_EventScript_RivalFlyAway
	end

LilycoveCity_EventScript_BrendanCollectBadges::
	msgbox LilycoveCity_Text_BrendanYouGoingToCollectBadges, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_BrendanPokemonLeague::
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_BrendanBattleFrontier
	msgbox LilycoveCity_Text_BrendanYouGoingToPokemonLeague, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_BrendanBattleFrontier::
	msgbox LilycoveCity_Text_BrendanYouGoingToBattleFrontier, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_RivalFlyAway::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 50
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject VAR_LAST_TALKED
	waitfieldeffect FLDEFF_NPCFLY_OUT
	savebgm MUS_DUMMY
	fadedefaultbgm
	setflag FLAG_MET_RIVAL_LILYCOVE
	release
	end

LilycoveCity_EventScript_SchoolKidM::
	lock
	faceplayer
	msgbox LilycoveCity_Text_DoYouKnowAboutBerryBlender, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, LilycoveCity_EventScript_KnowAboutBerryBlender
	call_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DontKnowAboutBerryBlender
	release
	end

LilycoveCity_EventScript_KnowAboutBerryBlender::
	msgbox LilycoveCity_Text_FasterSpinBetterPokeblocks, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DontKnowAboutBerryBlender::
	msgbox LilycoveCity_Text_ExplainBerryBlender, MSGBOX_DEFAULT
	return

LilycoveCity_Text_MayShoppingLetsBattle:
	.string "{RIVAL}: Oh, hé?\n"
	.string "{PLAYER}{KUN}, toi aussi tu fais tes achats?\p"
	.string "J'ai acheté tout un tas de Poupees\n"
	.string "et de Posters.\p"
	.string "Bien sûr, j'ai aussi attrapé plein de\n"
	.string "Pokémon et je les entraîne \l"
	.string "correctement aussi.\p"
	.string "En fait, j'aimerais plutôt savoir si toi,\n"
	.string "{PLAYER}{KUN}, tu dresses bien tes Pokémon.\p"
	.string "Je vais me battre contre toi pour que\n"
	.string "tu me montres tes Pokémon, {PLAYER}{KUN}.$"

LilycoveCity_Text_MayNotRaisingPokemon:
	.string "{RIVAL}: Quoi? {PLAYER}{KUN}, tu n'avais\n"
	.string "pas dressé tes Pokémon?\p"
	.string "Ce n'est pas une très bonne\n"
	.string "performance pour un Dresseur…$"

LilycoveCity_Text_MayBattleMe:
	.string "{RIVAL}: Viens te battre que je puisse\n"
	.string "voir ce que valent tes Pokémon!$"

LilycoveCity_Text_MayWontBeBeaten:
	.string "{RIVAL}: Tes Pokémon ne pourront pas\n"
	.string "battre ceux que j'ai élevés, {PLAYER}{KUN}!$"

LilycoveCity_Text_MayDefeat:
	.string "… … … … … … … …\p"
	.string "Je me rappelle, {PLAYER}{KUN}, la fois où on\n"
	.string "a combattu sur la Route 103.\p"
	.string "Ce combat, {PLAYER}{KUN}, t'a permis de\n"
	.string "progresser, n'est-ce pas?$"

LilycoveCity_Text_MayGoingBackToLittleroot:
	.string "{RIVAL}: Je pense que je vais bientôt\n"
	.string "rentrer à Bourg-en-Vol.\p"
	.string "J'ai attrapé un bon nombre de Pokémon,\n"
	.string "et mon Pokédex se remplit, alors je vais\l"
	.string "montrer tout ça à mon papa.$"

LilycoveCity_Text_MayYouGoingToCollectBadges:
	.string "{PLAYER}{KUN}, que vas-tu faire?\p"
	.string "Rassembler tous les Badges et relever\n"
	.string "le défi de la Ligue Pokémon?\p"
	.string "{PLAYER}{KUN}, pendant que tu rassembles\n"
	.string "les Badges, je continue à remplir\l"
	.string "mon Pokédex. J'aurai fini avant toi!\p"
	.string "À plus tard!$"

LilycoveCity_Text_MayYouGoingToPokemonLeague:
	.string "{PLAYER}{KUN}, que vas-tu faire?\p"
	.string "Vas-tu relever le défi de la Ligue\n"
	.string "Pokémon?\p"
	.string "Ou vas-tu plutôt remplir ton\n"
	.string "Pokédex?\p"
	.string "Tu as peut-être gagné le combat, mais\n"
	.string "je complèterai mon Pokédex avant toi!\p"
	.string "À plus tard!$"

LilycoveCity_Text_MayYouGoingToBattleFrontier:
	.string "{PLAYER}{KUN}, que vas-tu faire?\p"
	.string "Vas-tu relever le défi de la Zone de\n"
	.string "Combat?\p"
	.string "Ou vas-tu plutôt remplir ton\n"
	.string "Pokédex?\p"
	.string "Tu as peut-être gagné le combat, mais\n"
	.string "je complèterai mon Pokédex avant toi!\p"
	.string "À plus tard!$"

LilycoveCity_Text_BrendanShoppingLetsBattle:
	.string "{RIVAL}: Oh, hé, c'est {PLAYER}.\p"
	.string "Je fais une course pour mon papa.\n"
	.string "Non, je n'achète pas de Poupee.\p"
	.string "En tout cas, ça fait un bout d'temps.\p"
	.string "On se fait un petit combat pour voir\n"
	.string "qui a le mieux dressé ses Pokémon?$"

LilycoveCity_Text_BrendanNoConfidence:
	.string "{RIVAL}: Y a un problème?\n"
	.string "T'as pas confiance en toi?$"

LilycoveCity_Text_BrendanBattleMe:
	.string "{RIVAL}: Tu veux t'battre pour voir qui\n"
	.string "a le mieux dressé ses Pokémon?$"

LilycoveCity_Text_BrendanWontBeBeaten:
	.string "{RIVAL}: Ouh, mais tu sais que je ne\n"
	.string "vais pas perdre contre toi, {PLAYER}.$"

LilycoveCity_Text_BrendanDefeat:
	.string "Hum…\n"
	.string "T'as bien progressé.\p"
	.string "Je suis dégoûté! J'avais pourtant un\n"
	.string "avantage sur toi en tant que Dresseur.$"

LilycoveCity_Text_BrendanGoingBackToLittleroot:
	.string "{RIVAL}: Je…\n"
	.string "Je compte rentrer à Bourg-en-Vol.\p"
	.string "Tu sais, j'aide mon père à remplir son\n"
	.string "Pokédex. Il commence à être bien garni,\l"
	.string "alors je devrais aller lui montrer.$"

LilycoveCity_Text_BrendanYouGoingToCollectBadges:
	.string "{PLAYER}, que vas-tu faire?\p"
	.string "Rassembler tous les Badges et relever\n"
	.string "le défi de la Ligue Pokémon?\p"
	.string "Je vais peut-être faire ça aussi…\p"
	.string "Enfin, de toute façon, il faut tenir bon!$"

LilycoveCity_Text_BrendanYouGoingToPokemonLeague:
	.string "{PLAYER}, que vas-tu faire?\p"
	.string "Maintenant que tu es si robuste, tu vas\n"
	.string "relever le défi de la Ligue Pokémon?\p"
	.string "Hé, même moi, si j'entraînais un peu plus\n"
	.string "mes Pokémon, je pourrais être plus fort\l"
	.string "que toi, {PLAYER}.\p"
	.string "Enfin, de toute façon, il faut tenir bon!$"

LilycoveCity_Text_BrendanYouGoingToBattleFrontier:
	.string "{PLAYER}, que vas-tu faire?\p"
	.string "Maintenant que tu es si robuste, tu\n"
	.string "vas t'attaquer à la Zone de Combat?\p"
	.string "Ou est-ce que tu vas compléter\n"
	.string "ton Pokédex?\p"
	.string "Comme tu es un très bon Dresseur,\n"
	.string "tu devrais aller à la Zone de Combat.\p"
	.string "Hé, si j'entraînais un peu plus mes\n"
	.string "Pokémon, je serais plus fort que toi.\p"
	.string "J'irai peut-être à la Zone de Combat.\n"
	.string "Enfin, de toute façon, il faut tenir bon!$"

LilycoveCity_Text_MovedLootIntoHideoutToday:
	.string "Hum, hum, hum…\p"
	.string "Aujourd'hui, on a ramené un plus gros\n"
	.string "butin dans notre Planque secrète…\p"
	.string "Qu… Qui es-tu?!\n"
	.string "Je parlais tout seul!$"

LilycoveCity_Text_ChanceToDoBigThings:
	.string "Je suis juste un Sbire, alors je ne\n"
	.string "sais pas ce que le Chef pense…\p"
	.string "Mais en étant dans la Team Aqua, je\n"
	.string "vais réaliser de grandes choses.\p"
	.string "Qu… Qui es-tu?!\n"
	.string "Je parlais tout seul!$"

LilycoveCity_Text_DontGoNearCaveInCove:
	.string "Hé, toi!\p"
	.string "Ne va pas dans la caverne de la crique!\p"
	.string "Pourquoi? Mais parce que!\n"
	.string "Je suis adulte, tu n'as qu'à m'écouter!$"

LilycoveCity_Text_IfWorldBecomesOurs:
	.string "Si le monde entier nous appartient,\n"
	.string "à nous la Team Aqua, ce sera aussi un\l"
	.string "endroit plus agréable pour les Pokémon.$"

LilycoveCity_Text_WailmerLeapOutOfWater:
	.string "Là! Wailmer!\n"
	.string "Sortez de l'eau maintenant!$"

LilycoveCity_Text_GetLostMessingUpTraining:
	.string "Hum? Qu'est-ce que tu veux?\p"
	.string "Tu perturbes notre entraînement, alors\n"
	.string "tu pourrais pas déguerpir, par hasard?$"

LilycoveCity_Text_ContestHallInTown:
	.string "Il y a une Salle de Concours\n"
	.string "Pokémon dans cette ville.\p"
	.string "Ça veut dire qu'on peut y voir des\n"
	.string "Pokémon bien dressés venant\l"
	.string "des quatre coins du pays.\p"
	.string "Mon cœur déborde d'enthousiasme!$"

LilycoveCity_Text_StrangeCaveInCove:
	.string "Tu as vu cette étrange caverne dans la\n"
	.string "crique, au bout de la ville?$"

LilycoveCity_Text_GoingToMoveDeleterForHMs:
	.string "Je vais apprendre de nouvelles\n"
	.string "capacités à mon Pokémon pour\l"
	.string "qu'il participe à un Concours.\p"
	.string "Alors je vais aller voir l'Effaceur de \n"
	.string "capacités, pour qu'il lui fasse oublier\l"
	.string "certaines CS.$"

LilycoveCity_Text_ImFromKanto:
	.string "Je viens de Kanto.\p"
	.string "La région de Hoenn est très belle\n"
	.string "avec son eau et sa nature verdoyante.\p"
	.string "Hum? Attends une seconde…\p"
	.string "Y aurait-il des Pokémon rares qui\n"
	.string "ne vivent que dans cette zone?$"

LilycoveCity_Text_TeamAquaBeenTrainingWailmer:
	.string "La Team Aqua entraîne ses Wailmer\n"
	.string "dans la crique.\p"
	.string "Nous, les Marins, ça nous gêne! On ne\n"
	.string "peut pas aller en mer avec nos bateaux.$"

LilycoveCity_Text_SomeonePuntedTeamAquaOut:
	.string "Eh, t'es au courant?\p"
	.string "Quelqu'un a chassé la Team Aqua\n"
	.string "de la voie que nous empruntons!\p"
	.string "Les Wailmer ne sont plus dans la\n"
	.string "crique, alors on peut à nouveau sortir\l"
	.string "en mer.$"

LilycoveCity_Text_SomeoneStoleMyPokemon:
	.string "Je faisais une petite sieste sur la\n"
	.string "plage, bercée par le bruit des vagues…\p"
	.string "quand quelqu'un m'a volé mon Pokémon!\p"
	.string "Qui est le ravisseur?\n"
	.string "La Team Aqua? Est-ce la Team Aqua?$"

LilycoveCity_Text_MissingPokemonCameBack:
	.string "Le Pokémon qui me manquait…\n"
	.string "Il est revenu sans que j'm'en aperçoive!$"

LilycoveCity_Text_ImArtDealer:
	.string "Je suis Marchand d'art.\p"
	.string "J'achète et je vends des œuvres d'art,\n"
	.string "essentiellement des tableaux.\p"
	.string "J'ai entendu dire que le Musée, ici,\n"
	.string "exposait de magnifiques œuvres…$"

LilycoveCity_Text_SeaRemainsForeverYoung:
	.string "Même quand on vieillit et qu'on devient\n"
	.string "tout ridé, la mer semble toujours jeune \l"
	.string "grâce à l'éclat radieux de la vie…\p"
	.string "Oh, oh, oh…$"

LilycoveCity_Text_SixtyYearsAgoHusbandProposed:
	.string "Il y a soixante ans, mon mari m'a\n"
	.string "demandée en mariage ici.\l"
	.string "La mer est toujours aussi belle.\p"
	.string "Aaaaaaaaaaaah…$"

LilycoveCity_Text_TeamAquaRenovatedCavern:
	.string "Hum, tu as entendu parler de l'étrange\n"
	.string "caverne dans cette crique?\p"
	.string "Il s'agissait d'une cavité naturelle,\n"
	.string "mais c'était avant que la Team Aqua\l"
	.string "ne vienne la restaurer.\p"
	.string "Ils se présentent comme les “amoureux\n"
	.string "de la nature”!\p"
	.string "Mais il y a une grande différence entre\n"
	.string "ce qu'ils disent et ce qu'ils font!$"

LilycoveCity_Text_TeamAquaLotGoneForGood:
	.string "Cette caverne dans la crique…\p"
	.string "Je n'avais pas remarqué, mais elle\n"
	.string "est complètement vide maintenant.\p"
	.string "Ces vauriens de la Team Aqua, ils ont\n"
	.string "dû partir pour de bon.$"

LilycoveCity_Text_CitySign:
	.string "Nénucrique\p"
	.string "“Là où la terre s'arrête, là où la\n"
	.string "mer commence.”$"

LilycoveCity_Text_ContestHallSign:
	.string "Concours Pokémon\n"
	.string "“Participez aux Concours avec\l"
	.string "vos amis!”$"

LilycoveCity_Text_MotelSign:
	.string "Hotel Crique Crack\p"
	.string "“Souvenez-vous de nous comme les\n"
	.string "cracks de la crique.”$"

LilycoveCity_Text_MuseumSign:
	.string "Musee Nénucrique\p"
	.string "“Exposition de la collection de\n"
	.string "chefs-d'œuvre Pokémon.”$"

LilycoveCity_Text_MuseumSignPlayersExhibit:
	.string "Musee Nénucrique\p"
	.string "“Exposition de la collection\n"
	.string "Pokémon de {PLAYER}.”$"

LilycoveCity_Text_HarborSignUnderConstruction:
	.string "Embarcadère de Nénucrique\p"
	.string "“Le ferry le Marina est\n"
	.string "en construction à Poivressel.”\p"
	.string "“Il entrera bientôt en service.”$"

LilycoveCity_Text_HarborSign:
	.string "Embarcadère de Nénucrique\p"
	.string "“Profitez d'une merveilleuse\n"
	.string "croisière sur le Marina.”$"

LilycoveCity_Text_TrainerFanClubSign:
	.string "Fan Club des Dresseurs Pokémon\p"
	.string "Des noms de Dresseurs parsèment le\n"
	.string "panneau…$"

LilycoveCity_Text_DepartmentStoreSign:
	.string "Centre Commercial Nénucrique\p"
	.string "“Marchandises à profusion\n"
	.string "et débordement d'enthousiasme!”\p"
	.string "“L'endroit idéal pour trouver tout\n"
	.string "ce qu'il vous faut!”$"

LilycoveCity_Text_MoveDeletersHouseSign:
	.string "Maison de l'Effaceur de capacités\p"
	.string "“Toutes les capacités de Pokémon\n"
	.string "non désirées sont oubliées!”$"

LilycoveCity_Text_DoYouKnowAboutBerryBlender:
	.string "Tu connais cet appareil appelé\n"
	.string "Mixeur?$"

LilycoveCity_Text_FasterSpinBetterPokeblocks:
	.string "Il faut s'y mettre à plusieurs pour que\n"
	.string "ça tourne plus vite.\p"
	.string "J'ai entendu dire que plus ça tourne\n"
	.string "vite, meilleurs sont les {POKEBLOCK}S.$"

LilycoveCity_Text_ExplainBerryBlender:
	.string "On l'utilise pour fabriquer une sorte de\n"
	.string "bonbon appelé {POKEBLOCK}.\p"
	.string "Si tu donnes un bon {POKEBLOCK} à un\n"
	.string "Pokémon, sa condition va s'améliorer.$"

LilycoveCity_Text_HeardTowerCalledSkyPillar:
	.string "J'ai entendu dire qu'il y aurait une tour\n"
	.string "au-delà de la mer.\p"
	.string "Je crois qu'on l'appelle le Pilier\n"
	.string "Céleste.$"

LilycoveCity_Text_SawTallTowerOnRoute131:
	.string "J'ai vu cette tour immense quelque\n"
	.string "part près du Chenal 131.\p"
	.string "Est-ce possible?$"

LilycoveCity_Text_JustArrivedAndSawRarePokemon:
	.string "On vient juste d'arriver ici pour passer\n"
	.string "notre lune de miel.\p"
	.string "Et on a vu un Pokémon du type Dragon\n"
	.string "voler très haut dans le ciel.\p"
	.string "Il y a vraiment des Pokémon comme ça\n"
	.string "à Hoenn?$"

LilycoveCity_Text_HoneymoonVowToSeeRarePokemon:
	.string "Pour notre lune de miel, on a l'intention\n"
	.string "de voir autant de Pokémon que possible.\p"
	.string "Alors imagine un peu ce qu'on a pu\n"
	.string "ressentir en voyant ce Pokémon rare.\p"
	.string "Il n'y a pas de mots pour l'expliquer!$"
