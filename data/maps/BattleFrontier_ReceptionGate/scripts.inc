.set LOCALID_GREETER, 1
.set LOCALID_GUIDE, 2
.set LOCALID_SCOTT, 4

BattleFrontier_ReceptionGate_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_ReceptionGate_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_ReceptionGate_OnTransition
	.byte 0

BattleFrontier_ReceptionGate_OnTransition:
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	end

BattleFrontier_ReceptionGate_OnFrame:
	map_script_2 VAR_HAS_ENTERED_BATTLE_FRONTIER, 0, BattleFrontier_ReceptionGate_EventScript_FirstTimeEntering
	.2byte 0

BattleFrontier_ReceptionGate_EventScript_FirstTimeEntering::
	lockall
	setvar VAR_HAS_ENTERED_BATTLE_FRONTIER, 1
	playse SE_PIN
	applymovement LOCALID_GREETER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GREETER, Common_Movement_Delay48
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_FirstTimeHereThisWay, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, BattleFrontier_ReceptionGate_Movement_PlayerApproachCounter
	waitmovement 0
	goto BattleFrontier_ReceptionGate_EventScript_ScottScene
	end

BattleFrontier_ReceptionGate_EventScript_ScottScene::
	msgbox BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_IssueFrontierPass, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass
	waitfanfare
	waitmessage
	msgbox BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass, MSGBOX_DEFAULT
	setflag FLAG_SYS_FRONTIER_PASS
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_IfItIsntPlayerYouCame, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GREETER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_GUIDE, Common_Movement_WalkInPlaceFasterUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_GREETER, Common_Movement_ExclamationMark
	applymovement LOCALID_GUIDE, Common_Movement_ExclamationMark
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_OhMrScottGoodDay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GREETER, BattleFrontier_ReceptionGate_Movement_GreeterFaceScott
	applymovement LOCALID_GUIDE, BattleFrontier_ReceptionGate_Movement_FacilityGuideFaceScott
	applymovement OBJ_EVENT_ID_PLAYER, BattleFrontier_ReceptionGate_Movement_PlayerFaceScott
	applymovement LOCALID_SCOTT, BattleFrontier_ReceptionGate_Movement_ScottEnter
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_ScottGreatToSeeYouHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SCOTT, BattleFrontier_ReceptionGate_Movement_ScottExit
	waitmovement 0
	removeobject LOCALID_SCOTT
	releaseall
	end

BattleFrontier_ReceptionGate_Movement_PlayerApproachCounter:
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

BattleFrontier_ReceptionGate_Movement_PlayerFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

@ Unused
BattleFrontier_ReceptionGate_Movement_WalkDown:
	walk_down
	walk_down
	step_end

BattleFrontier_ReceptionGate_Movement_ScottEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

BattleFrontier_ReceptionGate_Movement_ScottExit:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleFrontier_ReceptionGate_Movement_GreeterFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

BattleFrontier_ReceptionGate_Movement_FacilityGuideFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

BattleFrontier_ReceptionGate_EventScript_Greeter::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_FacilityGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToFacilities, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhich2
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BF_RECEPTIONIST
	special ShowScrollableMultichoice
	waitstate
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_BattleTower
	case 1, BattleFrontier_ReceptionGate_EventScript_BattleDome
	case 2, BattleFrontier_ReceptionGate_EventScript_BattlePalace
	case 3, BattleFrontier_ReceptionGate_EventScript_BattleArena
	case 4, BattleFrontier_ReceptionGate_EventScript_BattleFactory
	case 5, BattleFrontier_ReceptionGate_EventScript_BattlePike
	case 6, BattleFrontier_ReceptionGate_EventScript_BattlePyramid
	case 7, BattleFrontier_ReceptionGate_EventScript_RankingHall
	case 8, BattleFrontier_ReceptionGate_EventScript_ExchangeCorner
	case 9, BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide
	end

BattleFrontier_ReceptionGate_EventScript_BattleTower::
	msgbox BattleFrontier_ReceptionGate_Text_BattleTowerInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleDome::
	msgbox BattleFrontier_ReceptionGate_Text_BattleDomeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePalace::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePalaceInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleArena::
	msgbox BattleFrontier_ReceptionGate_Text_BattleArenaInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleFactory::
	msgbox BattleFrontier_ReceptionGate_Text_BattleFactoryInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePike::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePikeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePyramid::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePyramidInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_RankingHall::
	msgbox BattleFrontier_ReceptionGate_Text_RankingHallInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExchangeCorner::
	msgbox BattleFrontier_ReceptionGate_Text_ExchangeCornerInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_RulesGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToRules, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhat
	waitmessage
	multichoice 15, 0, MULTI_FRONTIER_RULES, FALSE
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_LevelMode
	case 1, BattleFrontier_ReceptionGate_EventScript_Level50
	case 2, BattleFrontier_ReceptionGate_EventScript_OpenLevel
	case 3, BattleFrontier_ReceptionGate_EventScript_MonEntry
	case 4, BattleFrontier_ReceptionGate_EventScript_HoldItems
	case 5, BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide
	end

BattleFrontier_ReceptionGate_EventScript_LevelMode::
	msgbox BattleFrontier_ReceptionGate_Text_LevelModeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_Level50::
	msgbox BattleFrontier_ReceptionGate_Text_Level50Info, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_OpenLevel::
	msgbox BattleFrontier_ReceptionGate_Text_OpenLevelInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_MonEntry::
	msgbox BattleFrontier_ReceptionGate_Text_MonEntryInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_HoldItems::
	msgbox BattleFrontier_ReceptionGate_Text_HoldItemsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_FrontierPassGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToFrontierPass, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhich1
	waitmessage
	multichoice 16, 4, MULTI_FRONTIER_PASS_INFO, FALSE
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_Symbols
	case 1, BattleFrontier_ReceptionGate_EventScript_RecordBattle
	case 2, BattleFrontier_ReceptionGate_EventScript_BattlePoints
	case 3, BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide
	end

BattleFrontier_ReceptionGate_EventScript_Symbols::
	msgbox BattleFrontier_ReceptionGate_Text_SymbolsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_RecordBattle::
	msgbox BattleFrontier_ReceptionGate_Text_RecordedBattleInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePoints::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePointsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_Text_FirstTimeHereThisWay:
	.string "C'est la première fois que vous venez?\n"
	.string "Par ici, s'il vous plaît!$"

BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier:
	.string "Bienvenue à la Zone de Combat!\n"
	.string "Le summum des combats de Pokémon!$"

BattleFrontier_ReceptionGate_Text_IssueFrontierPass:
	.string "Pour votre première visite, nous devons\n"
	.string "vous délivrer le Passe Zone.\p"
	.string "Vous pourrez l'utiliser dans toute la\n"
	.string "Zone de Combat.\p"
	.string "Tenez!$"

BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass:
	.string "{PLAYER} obtient\n"
	.string "le Passe Zone.$"

BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass:
	.string "{PLAYER} place la Carte de Dresseur\n"
	.string "dans le Passe Zone.$"

BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier:
	.string "Nous espérons que vous passerez un\n"
	.string "agréable moment à la Zone de Combat!$"

BattleFrontier_ReceptionGate_Text_IfItIsntPlayerYouCame:
	.string "???: Tiens, mais c'est {PLAYER}{KUN}!\n"
	.string "Content de te voir ici!$"

BattleFrontier_ReceptionGate_Text_OhMrScottGoodDay:
	.string "Guide: Oh! Scott!\n"
	.string "Quel plaisir de vous voir!$"

BattleFrontier_ReceptionGate_Text_ScottGreatToSeeYouHere:
	.string "Scott: Je suis très heureux de te\n"
	.string "voir ici!\p"
	.string "J'espère que tu prendras le temps\n"
	.string "de tout visiter.\p"
	.string "Naturellement, j'espère aussi que tu\n"
	.string "profiteras de l'essence même du combat.\p"
	.string "J'ai également une maison ici,\n"
	.string "n'hésite pas à me rendre visite.$"

BattleFrontier_ReceptionGate_Text_YourGuideToFacilities:
	.string "Je suis là pour vous guider parmi\n"
	.string "les installations de la Zone de Combat.$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhich2:
	.string "Sur quel bâtiment souhaitez-vous\n"
	.string "avoir des informations?$"

BattleFrontier_ReceptionGate_Text_BattleTowerInfo:
	.string "C'est la tour gigantesque considérée\n"
	.string "comme le symbole de la Zone de Combat.\p"
	.string "Il y a quatre types de Salles de\n"
	.string "Combat, pour les Combats Solo, DUO,\l"
	.string "Multi et Multi LINK.$"

BattleFrontier_ReceptionGate_Text_BattleDomeInfo:
	.string "Le Dôme de Combat est un grand\n"
	.string "bâtiment en forme d'œuf.\p"
	.string "Des Tournois de Combat y ont lieu.\p"
	.string "Les Tournois de Combat se jouent en\n"
	.string "Combats Solo ou DUO.$"

BattleFrontier_ReceptionGate_Text_BattlePalaceInfo:
	.string "Le Palace de Combat est le bâtiment\n"
	.string "rouge à droite dans la Zone de Combat.\p"
	.string "Il contient deux types de Halls de\n"
	.string "Combat, pour les Combats Solo et Duo.$"

BattleFrontier_ReceptionGate_Text_BattleArenaInfo:
	.string "Le Dojo de Combat se trouve à la\n"
	.string "droite du centre de la Zone de Combat.\p"
	.string "Des Tournois K.O. y ont lieu.$"

BattleFrontier_ReceptionGate_Text_BattleFactoryInfo:
	.string "L'Usine de Combat est le grand bâtiment\n"
	.string "tout près d'ici.\p"
	.string "On y propose le Combat Échange.\p"
	.string "Ce défi peut prendre la forme de\n"
	.string "Combats Solo ou de Combats DUO.$"

BattleFrontier_ReceptionGate_Text_BattlePikeInfo:
	.string "Le Reptile de Combat est le bâtiment\n"
	.string "qui a la forme d'un Pokémon, à la\l"
	.string "gauche du centre de la Zone de Combat.\p"
	.string "L'évènement appelé Combat Hasard\n"
	.string "y prend place.$"

BattleFrontier_ReceptionGate_Text_BattlePyramidInfo:
	.string "La Pyramide de Combat est l'énorme\n"
	.string "pyramide.\p"
	.string "L'évènement appelé Combat Quête\n"
	.string "y a lieu.$"

BattleFrontier_ReceptionGate_Text_RankingHallInfo:
	.string "Le Hall de Classement se trouve près\n"
	.string "de la Tour de Combat.\p"
	.string "On peut y consulter les records des\n"
	.string "meilleurs Dresseurs s'étant battus\l"
	.string "dans la Zone de Combat.$"

BattleFrontier_ReceptionGate_Text_ExchangeCornerInfo:
	.string "Le Service D'Échange se trouve près\n"
	.string "de la Tour de Combat.\p"
	.string "Vous pouvez y échanger les Points de\n"
	.string "Combat obtenus dans la Zone de\l"
	.string "Combat contre des prix fabuleux.$"

BattleFrontier_ReceptionGate_Text_YourGuideToRules:
	.string "Je peux vous expliquer les règles de\n"
	.string "base communes aux défis des différents\l"
	.string "bâtiments de la Zone de Combat.$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhat:
	.string "Sur quel sujet désirez-vous obtenir\n"
	.string "des informations?$"

BattleFrontier_ReceptionGate_Text_LevelModeInfo:
	.string "All the challenges at the Battle\n"
	.string "Frontier's facilities come in\l"
	.string "two courses--Normal and Hard.$"

BattleFrontier_ReceptionGate_Text_Level50Info:
	.string "The Normal course is now open!\n"
	.string "All Pokémon will be set to Lv. 50.\p"
	.string "This course serves as the entry level\n"
	.string "for battles at the Battle Frontier.\p"
	.string "To begin, we hope you’ll challenge\n"
	.string "this course.$"

BattleFrontier_ReceptionGate_Text_OpenLevelInfo:
	.string "The Hard course is now open!\n"
	.string "All Pokémon will be set to Lv. 50.\p"
	.string "This course offers a greater challenge\n"
	.string "for experienced trainers.\p"
	.string "We encourage you to enter this course\n"
	.string "if you seek a true challenge!$"

BattleFrontier_ReceptionGate_Text_MonEntryInfo:
	.string "Presque tous les Pokémon peuvent\n"
	.string "relever les défis de tous les bâtiments.\p"
	.string "Les Œufs et certains Pokémon ne\n"
	.string "sont pas autorisés.\p"
	.string "Le nombre de Pokémon nécessaires pour\n"
	.string "participer varie selon l'endroit.\p"
	.string "Cependant, il est impossible d'inscrire\n"
	.string "deux Pokémon identiques.$"

BattleFrontier_ReceptionGate_Text_HoldItemsInfo:
	.string "Lorsque vous relevez un défi de la Zone\n"
	.string "De Combat, il ne faut pas que deux de\l"
	.string "vos Pokémon portent le même objet.\p"
	.string "Assurez-vous que les Pokémon que vous\n"
	.string "voulez inscrire à un défi portent tous\l"
	.string "des objets différents.$"

BattleFrontier_ReceptionGate_Text_YourGuideToFrontierPass:
	.string "Je peux tout vous expliquer sur le\n"
	.string "Passe Zone.$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhich1:
	.string "Sur quel sujet désirez-vous obtenir\n"
	.string "des informations?$"

BattleFrontier_ReceptionGate_Text_SymbolsInfo:
	.string "Il y a sept bâtiments dans la Zone de\n"
	.string "Combat où gagner des symboles.\p"
	.string "Les Dresseurs qui ont du succès\n"
	.string "peuvent se voir récompensés par des\l"
	.string "symboles.\p"
	.string "Pour obtenir un symbole, un Dresseur\n"
	.string "devra peut-être battre plusieurs\l"
	.string "Dresseurs à la suite et remporter un\l"
	.string "évènement plusieurs fois.\p"
	.string "Obtenir des symboles n'est pas facile.\n"
	.string "Je vous souhaite bonne chance!$"

BattleFrontier_ReceptionGate_Text_RecordedBattleInfo:
	.string "Il est possible d'enregistrer un combat\n"
	.string "sur votre Passe Zone.\p"
	.string "Vous pouvez par exemple enregistrer\n"
	.string "un combat contre un ou plusieurs amis.\p"
	.string "Vous pouvez également enregistrer un\n"
	.string "combat ayant eu lieu dans la Zone de\l"
	.string "Combat, sauf au Reptile DE\l"
	.string "Combat et dans la Pyramide de Combat.\p"
	.string "Vous pouvez décider d'enregistrer ou\n"
	.string "non à la fin du combat.$"

BattleFrontier_ReceptionGate_Text_BattlePointsInfo:
	.string "Les Points de Combat récompensent\n"
	.string "les Dresseurs qui font de beaux\l"
	.string "combats dans la Zone de Combat.\p"
	.string "Vous pouvez échanger vos Points de\n"
	.string "Combat contre des prix au Service\l"
	.string "D'Échange.$"

