RustboroCity_CuttersHouse_MapScripts::
	.byte 0

RustboroCity_CuttersHouse_EventScript_Cutter::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_CUT, RustboroCity_CuttersHouse_EventScript_ExplainCut
	msgbox RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse, MSGBOX_DEFAULT
	giveitem ITEM_HM_CUT
	setflag FLAG_RECEIVED_HM_CUT
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_ExplainCut::
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_Lass::
	msgbox RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse:
	.string "Ton air déterminé…\n"
	.string "La souplesse de tes mouvements…\p"
	.string "Tes Pokémon bien entraînés…\n"
	.string "Tu es à l'évidence un Dresseur averti!\p"
	.string "Non, attends, ne dis rien!\n"
	.string "Je devine tout rien qu'à te voir.\p"
	.string "Je suis sûr que tu seras capable\n"
	.string "de faire bon usage de cette CS.\p"
	.string "Ne sois pas modeste ni timide!\n"
	.string "Allez, prends-la!$"

RustboroCity_CuttersHouse_Text_ExplainCut:
	.string "Cette Capsule Secrète, ou CS,\n"
	.string "c'est Coupe.\p"
	.string "Une CS, c'est une capacité qui peut\n"
	.string "être utilisée en dehors des combats.\p"
	.string "Tout Pokémon pouvant apprendre\n"
	.string "Coupe peut abattre les petits arbres\l"
	.string "si son Dresseur a le Badge Roche.\p"
	.string "Et le mieux, c'est qu'il n'est pas\n"
	.string "nécessaire de l'apprendre. Ça\l"
	.string "marche tout seul.$"

RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
	.string "Quand ils ont agrandi Mérouville,\n"
	.string "mon papa les a aidés.\p"
	.string "Il a fait utiliser Coupe à son Pokémon\n"
	.string "pour qu'il déboise le terrain.$"

