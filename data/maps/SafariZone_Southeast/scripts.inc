.set LOCALID_MANTYKEMAN, 7

SafariZone_Southeast_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	map_script MAP_SCRIPT_ON_TRANSITION, EncounterTable
	.byte 0

SafariZone_Southeast_GliscorEvo::
	msgbox SafariZone_Southeast_GliscorEvo_Text, MSGBOX_NPC
	end

SafariZone_Southeast_GliscorEvo_Text:
	.string "J'adore les Pokémon de Sinnoh!\p"
	.string "Il me faut un Scorplane pour\n"
	.string "obtenir un Scorvol!\p"
	.string "Il n'évolue que la nuit, comme\n"
	.string "Farfuret et Cornèbre.$"

SafariZone_Southeast_MantykeEvo::
	msgbox SafariZone_Southeast_MantykeEvo_Text, MSGBOX_SIGN
	waitmessage
	msgbox SafariZone_Southeast_MantykeEvo_Text2, MSGBOX_NPC
	applymovement LOCALID_MANTYKEMAN, SafariZone_Southeast_MantykeEvoMoves
	waitmovement 0
	end

SafariZone_Southeast_MantykeEvoMoves:
	face_right
	step_end

SafariZone_Southeast_MantykeEvo_Text:
	.string "OH!$"

SafariZone_Southeast_MantykeEvo_Text2:
	.string "Tu as vu ça?\p"
	.string "Ce Babimanta essayait d'évoluer,\n"
	.string "alors il utilisait Vibraqua!\l"
	.string "La nature est belle!$"

@ Event scripts for SafariZone_Southeast are in SafariZone_South/scripts.inc
