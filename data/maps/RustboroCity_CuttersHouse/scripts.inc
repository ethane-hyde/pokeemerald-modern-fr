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
	.string "That Hidden Machine, or HM for\n"
	.string "short, is Cut.\p"
	.string "An HM move is one that can be used\n"
	.string "by Pokémon outside of battle.\p"
	.string "Any Pokémon that can learn Cut can\n"
	.string "chop down thin trees if the Trainer\l"
	.string "has earned the Stone Badge.\p"
	.string "And the best thing is that you don't\n"
	.string "have to teach the move. It just works.$"

RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
	.string "Quand ils ont agrandi Mérouville,\n"
	.string "mon papa les a aidés.\p"
	.string "Il a fait utiliser Coupe à son Pokémon\n"
	.string "pour qu'il déboise le terrain.$"

