CaveOfOrigin_UnusedRubySapphireMap1_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CaveOfOrigin_UnusedRubySapphireMap1_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, EncounterTable
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	.byte 0

CaveOfOrigin_UnusedRubySapphireMap1_OnLoad:
	call_if_unset FLAG_REGI_DOORS_OPENED, CaveOfOrigin_UnusedRubySapphireMap1_CloseRegiEntrance
	end

CaveOfOrigin_UnusedRubySapphireMap1_CloseRegiEntrance::
	setmetatile 14, 14, METATILE_General_RockWall_RockBase, TRUE
	setmetatile 14, 15, METATILE_General_RockWall_SandBase, TRUE
	return

CaveOfOrigin_UnusedRubySapphireMap1_Scientist1::
	msgbox CaveOfOrigin_UnusedRubySapphireMap1_Scientist1_Text, MSGBOX_NPC
	release
	end

CaveOfOrigin_UnusedRubySapphireMap1_Scientist2::
	msgbox CaveOfOrigin_UnusedRubySapphireMap1_Scientist2_Text, MSGBOX_NPC
	release
	end

CaveOfOrigin_UnusedRubySapphireMap1_Scientist3::
	msgbox CaveOfOrigin_UnusedRubySapphireMap1_Scientist3_Text, MSGBOX_NPC
	release
	end

CaveOfOrigin_UnusedRubySapphireMap1_Kirlia::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KIRLIA, CRY_MODE_NORMAL
	msgbox CaveOfOrigin_UnusedRubySapphireMap1_Kirlia_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CaveOfOrigin_UnusedRubySapphireMap1_Scientist1_Text:
	.string "J'ai déjà vu ce genre de formation\n"
	.string "rocheuse ailleurs, comme sur la\l"
	.string "Route 132.\p"
	.string "Que signifient ces formations?\p"
	.string "Je suis sûr qu'elles ont été faites\n"
	.string "par l'homme. Tu as une idée?$"

CaveOfOrigin_UnusedRubySapphireMap1_Scientist2_Text:
	.string "À chaque orage, des éclairs\n"
	.string "finissent par frapper cette petite\l"
	.string "île. C'est suspect, non?\p"
	.string "On pense qu'un Pokémon vit ici\n"
	.string "et ne se nourrit que d'éclairs.$"

CaveOfOrigin_UnusedRubySapphireMap1_Scientist3_Text:
	.string "Nous étudions un phénomène étrange\n"
	.string "qui se produit depuis quelques mois.\l"
	.string "Cette île est inhabitée, alors ce\l"
	.string "qui s'y passe est pour le moins\l"
	.string "mystérieux.\p"
	.string "Kiri cherche aussi des indices.\n"
	.string "Nous devons percer ce mystère.$"

CaveOfOrigin_UnusedRubySapphireMap1_Kirlia_Text:
	.string "Kiri: Kirli!$"
