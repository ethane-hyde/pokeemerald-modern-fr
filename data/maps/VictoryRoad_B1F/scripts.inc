VictoryRoad_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	map_script MAP_SCRIPT_ON_TRANSITION, EncounterTable
	.byte 0

VictoryRoad_B1F_EventScript_Samuel::
	trainerbattle_single TRAINER_SAMUEL, VictoryRoad_B1F_Text_SamuelIntro, VictoryRoad_B1F_Text_SamuelDefeat
	msgbox VictoryRoad_B1F_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Shannon::
	trainerbattle_single TRAINER_SHANNON, VictoryRoad_B1F_Text_ShannonIntro, VictoryRoad_B1F_Text_ShannonDefeat
	msgbox VictoryRoad_B1F_Text_ShannonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Michelle::
	trainerbattle_single TRAINER_MICHELLE, VictoryRoad_B1F_Text_MichelleIntro, VictoryRoad_B1F_Text_MichelleDefeat
	msgbox VictoryRoad_B1F_Text_MichellePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Mitchell::
	trainerbattle_single TRAINER_MITCHELL, VictoryRoad_B1F_Text_MitchellIntro, VictoryRoad_B1F_Text_MitchellDefeat
	msgbox VictoryRoad_B1F_Text_MitchellPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Halle::
	trainerbattle_single TRAINER_HALLE, VictoryRoad_B1F_Text_HalleIntro, VictoryRoad_B1F_Text_HalleDefeat
	msgbox VictoryRoad_B1F_Text_HallePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_Text_SamuelIntro:
	.string "Penser que je me rapproche de\n"
	.string "la Ligue Pokémon…\p"
	.string "J'ai le trac…$"

VictoryRoad_B1F_Text_SamuelDefeat:
	.string "Je n'ai rien pu faire…$"

VictoryRoad_B1F_Text_SamuelPostBattle:
	.string "La Ligue Pokémon s'éloigne à nouveau…\n"
	.string "Quelle déception…$"

VictoryRoad_B1F_Text_ShannonIntro:
	.string "Pour réussir à parcourir le chemin qui\n"
	.string "te mènera à la Ligue Pokémon, il te\l"
	.string "faudra avoir la confiance de tes\l"
	.string "Pokémon.$"

VictoryRoad_B1F_Text_ShannonDefeat:
	.string "Votre relation est basée sur une\n"
	.string "solide confiance.$"

VictoryRoad_B1F_Text_ShannonPostBattle:
	.string "Comme les Pokémon et les Dresseurs\n"
	.string "sont toujours ensemble, leur confiance\l"
	.string "mutuelle grandit.$"

VictoryRoad_B1F_Text_MichelleIntro:
	.string "Ce n'est pas encore là. Ce n'est qu'une\n"
	.string "étape sur la route de la Ligue Pokémon.$"

VictoryRoad_B1F_Text_MichelleDefeat:
	.string "C'est en ce sens qu'il faut aller!$"

VictoryRoad_B1F_Text_MichellePostBattle:
	.string "Tu vas te débrouiller, c'est sûr!\n"
	.string "Tes Pokémon ont tous envie d'y aller!$"

VictoryRoad_B1F_Text_MitchellIntro:
	.string "Mes Pokémon me font penser\n"
	.string "aux étoiles!$"

VictoryRoad_B1F_Text_MitchellDefeat:
	.string "Je n'avais encore jamais rencontré\n"
	.string "quelqu'un comme toi!$"

VictoryRoad_B1F_Text_MitchellPostBattle:
	.string "Même quand tu ne te bats pas, j'arrive\n"
	.string "à sentir une grande force émanant\l"
	.string "de tes Pokémon et toi…$"

VictoryRoad_B1F_Text_HalleIntro:
	.string "OK, pas besoin de t'énerver!\n"
	.string "Relax, ça va bien se passer!$"

VictoryRoad_B1F_Text_HalleDefeat:
	.string "Ouah!\n"
	.string "Formidable!$"

VictoryRoad_B1F_Text_HallePostBattle:
	.string "C'est bien la Route Victoire.\p"
	.string "Mais ce n'est pas si différent de la\n"
	.string "route que tu as déjà empruntée.\p"
	.string "Essaie de profiter du reste du\n"
	.string "chemin à parcourir!$"

