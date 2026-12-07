LavaridgeTown_House_MapScripts::
	.byte 0

LavaridgeTown_House_EventScript_OldMan::
	msgbox LavaridgeTown_House_Text_WifeWarmingEggInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_House_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox LavaridgeTown_House_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LavaridgeTown_House_Text_WifeWarmingEggInHotSprings:
	.string "Ma femme tente de faire éclore un Œuf\n"
	.string "dans les sources chaudes. Elle\l"
	.string "vient de me le dire.\p"
	.string "Elle a laissé deux Pokémon à la Pension.\n"
	.string "Et ils ont découvert cet Œuf!$"

LavaridgeTown_House_Text_Zigzagoon:
	.string "Zigzaton: Zigzaaa!$"

