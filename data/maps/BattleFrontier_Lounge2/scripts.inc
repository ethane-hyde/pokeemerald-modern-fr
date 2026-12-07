BattleFrontier_Lounge2_MapScripts::
	.byte 0

@ This NPC gives hints about a random facility or battle mode.
@ For battle modes he gives generic advice
@ For facilities, depending on how far the player has progressed he will say either
@    The name of the Frontier Brain there
@    The type and description of the 3 pokemon they use in their silver battle
@    The type and description of the 3 pokemon they use in their gold battle
BattleFrontier_Lounge2_EventScript_FrontierManiac::
	lock
	faceplayer
	goto_if_set FLAG_MET_BATTLE_FRONTIER_MANIAC, BattleFrontier_Lounge2_EventScript_AlreadyMetManiac
	setflag FLAG_MET_BATTLE_FRONTIER_MANIAC
	msgbox BattleFrontier_Lounge2_Text_FrontierManiacIntro, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge2_EventScript_GiveAdvice
	end

BattleFrontier_Lounge2_EventScript_AlreadyMetManiac::
	msgbox BattleFrontier_Lounge2_Text_SwingByForTheLatestWord, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge2_EventScript_GiveAdvice
	end

BattleFrontier_Lounge2_EventScript_GiveAdvice::
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_SINGLES, BattleFrontier_Lounge2_EventScript_BufferSingle
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_DOUBLES, BattleFrontier_Lounge2_EventScript_BufferDouble
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_MULTIS, BattleFrontier_Lounge2_EventScript_BufferMulti
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_LINK, BattleFrontier_Lounge2_EventScript_BufferMultiLink
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_DOME, BattleFrontier_Lounge2_EventScript_BufferBattleDome
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_FACTORY, BattleFrontier_Lounge2_EventScript_BufferBattleFactory
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_PALACE, BattleFrontier_Lounge2_EventScript_BufferBattlePalace
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_ARENA, BattleFrontier_Lounge2_EventScript_BufferBattleArena
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_PIKE, BattleFrontier_Lounge2_EventScript_BufferBattlePike
	call_if_eq VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_PYRAMID, BattleFrontier_Lounge2_EventScript_BufferBattlePyramid
@ <= FRONTIER_MANIAC_TOWER_LINK is any Battle Tower mode
	call_if_le VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_TOWER_LINK, BattleFrontier_Lounge2_EventScript_BattleTowerNews
@ >= FRONTIER_MANIAC_DOME is any facility other than Battle Tower
	call_if_ge VAR_FRONTIER_MANIAC_FACILITY, FRONTIER_MANIAC_DOME, BattleFrontier_Lounge2_EventScript_FacilityNews
	special ShowFrontierManiacMessage
	waitmessage
	waitbuttonpress
	release
	end

BattleFrontier_Lounge2_EventScript_BattleTowerNews::
	msgbox BattleFrontier_Lounge2_Text_BattleTowerIsHottest, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge2_EventScript_FacilityNews::
	msgbox BattleFrontier_Lounge2_Text_FacilityIsHottest, MSGBOX_DEFAULT
	return

BattleFrontier_Lounge2_EventScript_BufferSingle::
	bufferstdstring STR_VAR_1, STDSTRING_SINGLE
	return

BattleFrontier_Lounge2_EventScript_BufferDouble::
	bufferstdstring STR_VAR_1, STDSTRING_DOUBLE
	return

BattleFrontier_Lounge2_EventScript_BufferMulti::
	bufferstdstring STR_VAR_1, STDSTRING_MULTI
	return

BattleFrontier_Lounge2_EventScript_BufferMultiLink::
	bufferstdstring STR_VAR_1, STDSTRING_MULTI_LINK
	return

BattleFrontier_Lounge2_EventScript_BufferBattleDome::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_DOME
	return

BattleFrontier_Lounge2_EventScript_BufferBattleFactory::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_FACTORY
	return

BattleFrontier_Lounge2_EventScript_BufferBattlePalace::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_PALACE
	return

BattleFrontier_Lounge2_EventScript_BufferBattleArena::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_ARENA
	return

BattleFrontier_Lounge2_EventScript_BufferBattlePike::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_PIKE
	return

BattleFrontier_Lounge2_EventScript_BufferBattlePyramid::
	bufferstdstring STR_VAR_1, STDSTRING_BATTLE_PYRAMID
	return

BattleFrontier_Lounge2_EventScript_Maniac1::
	lock
	msgbox BattleFrontier_Lounge2_Text_NewsGatheringPower, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge2_EventScript_Maniac2::
	lock
	msgbox BattleFrontier_Lounge2_Text_AmazingPowersOfObservation, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge2_EventScript_Maniac3::
	lock
	msgbox BattleFrontier_Lounge2_Text_AmazingPowerOfPersuasion, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge2_EventScript_TriathleteF::
	msgbox BattleFrontier_Lounge2_Text_ThisPlaceIsScaringMe, MSGBOX_NPC
	end

BattleFrontier_Lounge2_Text_FrontierManiacIntro::
	.string "Bonjour! Si tu veux des infos sur la\n"
	.string "Zone de Combat, tu es au bon endroit.\p"
	.string "Je suis en quelque sorte le Mordu de\n"
	.string "La Zone!\p"
	.string "Toi, tu es un Dresseur,\n"
	.string "n'est-ce pas?\p"
	.string "Je serais ravi de partager mes infos sur\n"
	.string "la Zone de Combat avec toi.$"

BattleFrontier_Lounge2_Text_SwingByForTheLatestWord::
	.string "Bonjour! Je parierais que tu es là\n"
	.string "pour me faire parler un peu!$"

@ Unused
BattleFrontier_Lounge2_Text_MyInformationsBeenUsefulRight::
	.string "Well? Well? Well?\p"
	.string "I'm sure my information's been\n"
	.string "seriously useful to you, right?$"

BattleFrontier_Lounge2_Text_FacilityIsHottest::
	.string "Voyons voir…\p"
	.string "L'endroit le plus en vue en ce moment…\n"
	.string "{STR_VAR_1}, sans hésitation.$"

BattleFrontier_Lounge2_Text_BattleTowerIsHottest::
	.string "Voyons voir…\p"
	.string "Le {STR_VAR_1} de la Tour de Combat\n"
	.string "est le meilleur du moment.$"

BattleFrontier_Lounge2_Text_SalonMaidenIsThere::
	.string "Je suis sûr que je vais t'apprendre\n"
	.string "quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est un mystérieux Dresseur surnommé\n"
	.string "l'as du Salon.$"

BattleFrontier_Lounge2_Text_SalonMaidenSilverMons::
	.string "As-tu affronté l'As du Salon?\p"
	.string "Elle utilise ces Pokémon quand elle veut\n"
	.string "se mettre à la hauteur de l'adversaire:\p"
	.string "Un Pokémon de type Psy,\n"
	.string "un Pokémon Volcan de type Feu\l"
	.string "et un Pokémon Pionceur de type Normal.$"

BattleFrontier_Lounge2_Text_SalonMaidenGoldMons::
	.string "As-tu affonté l'As du Salon\n"
	.string "quand elle est sérieuse?\p"
	.string "Quand elle se bat à fond, elle utilise\n"
	.string "les Pokémon suivants:\p"
	.string "Un Pokémon EON de type Dragon/Psy,\n"
	.string "un Pokémon Foudre de type Électrik\l"
	.string "et un Pokémon Pionceur de type Normal.$"

BattleFrontier_Lounge2_Text_DomeAceIsThere::
	.string "Je vais t'apprendre quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est l'extravagant Dresseur appelé la\n"
	.string "Star du Dôme.$"

BattleFrontier_Lounge2_Text_DomeAceSilverMons::
	.string "As-tu affronté la Star du Dôme?\p"
	.string "Quand il ne prend pas l'adversaire au\n"
	.string "sérieux, il utilise ces Pokémon:\p"
	.string "Un Pokémon Dragon du type Dragon/Vol,\n"
	.string "un Pokémon Poissonboue du type Eau/\l"
	.string "Sol et un Pokémon Flamme du type\l"
	.string "Feu/Vol.$"

BattleFrontier_Lounge2_Text_DomeAceGoldMons::
	.string "As-tu affronté la Star du Dôme\n"
	.string "quand il se bat sérieusement?\p"
	.string "Quand il veut faire preuve de stratégie,\n"
	.string "il utilise ces trois Pokémon:\p"
	.string "Un Pokémon EON de type Dragon/Psy,\n"
	.string "un Pokémon Poissonboue de type\l"
	.string "Eau/Sol et un Pokémon Pattefer\l"
	.string "de type Acier/Psy.$"

BattleFrontier_Lounge2_Text_FactoryHeadIsThere::
	.string "Je vais t'apprendre quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est l'étrange Dresseur appelé\n"
	.string "le Chef d'Usine.$"

BattleFrontier_Lounge2_Text_FactoryHeadSilverMons::
	.string "As-tu déjà affronté le Chef d'Usine?\p"
	.string "Tu sais… Au combat, il doit utiliser\n"
	.string "trois Pokémon de location.\p"
	.string "Il se bat dans les mêmes conditions que\n"
	.string "les autres, en fait.$"

BattleFrontier_Lounge2_Text_FactoryHeadGoldMons::
	.string "As-tu déjà affronté le Chef d'Usine\n"
	.string "quand il se bat sérieusement?\p"
	.string "Même quand il veut se battre à fond, il\n"
	.string "doit utiliser trois Pokémon de location.\p"
	.string "En fin de compte, il se bat dans les\n"
	.string "mêmes conditions que les autres.$"

BattleFrontier_Lounge2_Text_PikeQueenIsThere::
	.string "Je vais t'apprendre quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est le Dresseur effrayant appelé la\n"
	.string "Reine Venin.$"

BattleFrontier_Lounge2_Text_PikeQueenSilverMons::
	.string "Tu as déjà affronté la Reine Venin?\p"
	.string "Quand elle est de bonne humeur, elle\n"
	.string "utilise ces Pokémon:\p"
	.string "Un Pokémon Serpacroc de type Poison,\n"
	.string "un Pokémon Pourri de type\l"
	.string "Insecte/Roche et un Pokémon Tendre\l"
	.string "de type Eau.$"

BattleFrontier_Lounge2_Text_PikeQueenGoldMons::
	.string "Tu as déjà affronté la Reine Venin\n"
	.string "quand elle est énervée?\p"
	.string "Quand elle est vraiment agressive,\n"
	.string "elle utilise ces trois Pokémon:\p"
	.string "Un Pokémon Serpacroc de type Poison,\n"
	.string "Un Pokémon Serpenfer de type\l"
	.string "Acier/Sol et un Pokémon Terrifiant\l"
	.string "de type Eau/Vol.$"

BattleFrontier_Lounge2_Text_ArenaTycoonIsThere::
	.string "Je vais t'apprendre quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est le Dresseur pas mal appelé\n"
	.string "la Pro du Dojo.$"

BattleFrontier_Lounge2_Text_ArenaTycoonSilverMons::
	.string "As-tu déjà affronté la Pro du Dojo?\p"
	.string "Quand elle veut laisser une chance à\n"
	.string "l'adversaire, elle utilise ces Pokémon:\p"
	.string "Un Pokémon Unicorne de type Insecte/\n"
	.string "Combat, un Pokémon Lune de type\l"
	.string "Ténèbres et un Pokémon Exuvie\l"
	.string "de type Insecte/Spectre.$"

BattleFrontier_Lounge2_Text_ArenaTycoonGoldMons::
	.string "As-tu déjà affronté la Pro du Dojo?\p"
	.string "Si elle ne veut laisser aucune chance à\n"
	.string "l'adversaire, elle utilise ces Pokémon:\p"
	.string "Un Pokémon Lune de type Ténèbres,\n"
	.string "un Pokémon Ombre de type\l"
	.string "Spectre/Poison et un Pokémon\l"
	.string "Champignon de type Plante/Combat.$"

BattleFrontier_Lounge2_Text_PalaceMavenIsThere::
	.string "Je vais t'apprendre quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est ce Dresseur sinistre appelé\n"
	.string "le Capt. Palace.$"

BattleFrontier_Lounge2_Text_PalaceMavenSilverMons::
	.string "Tu as déjà affronté le Capt. Palace?\p"
	.string "S'il veut tester l'adversaire, il utilise\n"
	.string "ces Pokémon:\p"
	.string "Un Pokémon Chovsouris de type Poison/\n"
	.string "Vol, un Pokémon Fainéant de type\l"
	.string "Normal et un Pokémon Transport\l"
	.string "de type Eau/Glace.$"

BattleFrontier_Lounge2_Text_PalaceMavenGoldMons::
	.string "Tu as déjà combattu le Capt. Palace?\p"
	.string "Quand il se bat à fond, il utilise ces\n"
	.string "Pokémon:\p"
	.string "Un Pokémon Legendaire de type Feu,\n"
	.string "un Pokémon Fainéant de type Normal\l"
	.string "et un Pokémon Aurore de type Eau.$"

BattleFrontier_Lounge2_Text_PyramidKingIsThere::
	.string "Je vais t'apprendre quelque chose!\p"
	.string "Un des super Dresseurs que Scott\n"
	.string "appelle les Meneurs de Zone est ici.\p"
	.string "C'est ce Dresseur intrépide appelé\n"
	.string "le Roi Pyramide.$"

BattleFrontier_Lounge2_Text_PyramidKingSilverMons::
	.string "As-tu déjà affronté le Roi Pyramide?\p"
	.string "Quand il veut évaluer l'adversaire,\n"
	.string "il utilise ces Pokémon:\p"
	.string "Un Pokémon PIC Rocheux de type Roche,\n"
	.string "un Pokémon Iceberg de type Glace\l"
	.string "et un Pokémon Fer de type Acier.$"

BattleFrontier_Lounge2_Text_PyramidKingGoldMons::
	.string "As-tu déjà affronté le Roi Pyramide\n"
	.string "quand il se bat pour de bon?\p"
	.string "Quand il est gonflé à bloc, il utilise\n"
	.string "ces Pokémon:\p"
	.string "Un Pokémon Glaciaire de type\n"
	.string "Glace/Vol, un Pokémon Electrique\l"
	.string "de type Électrik/Vol et un Pokémon\l"
	.string "Flamme de type Feu/Vol.$"

BattleFrontier_Lounge2_Text_DoubleBattleAdvice1::
	.string "Oui, il y a plein d'endroits où faire des\n"
	.string "Combats Duo.\p"
	.string "Mais il vaut mieux commencer par les\n"
	.string "Salles DE Combat DUO de la\l"
	.string "Tour de Combat!\p"
	.string "C'est là que tu apprendras ce qu'est un\n"
	.string "Combat DUO dans la Zone de Combat.$"

BattleFrontier_Lounge2_Text_DoubleBattleAdvice2::
	.string "Fais bien attention à toi.\p"
	.string "Il paraît que certains Dresseurs\n"
	.string "développent des stratégies spéciales\l"
	.string "pour les Combats Duo.$"

BattleFrontier_Lounge2_Text_DoubleBattleAdvice3::
	.string "Quand tu y maîtriseras les Combats Duo,\n"
	.string "tu pourrais essayer d'en faire ailleurs.$"

BattleFrontier_Lounge2_Text_MultiBattleAdvice::
	.string "Toutes sortes de Dresseurs se\n"
	.string "trouvent dans le Salon de Combat.\p"
	.string "Il se peut que tu rencontres des amis\n"
	.string "ou encore des fans! Ouvre les yeux!$"

BattleFrontier_Lounge2_Text_LinkMultiBattleAdvice::
	.string "Si tu es avec un ami, dirige-toi vers\n"
	.string "la Salle DE Combat Multi LINK.\p"
	.string "Si ton ami est fort, les adversaires\n"
	.string "seront certainement de taille!$"

BattleFrontier_Lounge2_Text_NewsGatheringPower::
	.string "Quelle capacité de synthèse!\n"
	.string "Mon mentor est le meilleur!$"

BattleFrontier_Lounge2_Text_AmazingPowersOfObservation::
	.string "Quel talent d'observation!\n"
	.string "Mon mentor est le meilleur!$"

BattleFrontier_Lounge2_Text_AmazingPowerOfPersuasion::
	.string "Quelle force de persuasion!\n"
	.string "Mon mentor est le meilleur!$"

BattleFrontier_Lounge2_Text_ThisPlaceIsScaringMe::
	.string "C'est quoi, cet endroit?\n"
	.string "J'ai un peu peur…$"

