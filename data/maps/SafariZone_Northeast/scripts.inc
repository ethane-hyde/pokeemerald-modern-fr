SafariZone_Northeast_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EncounterTable
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	.byte 0

SafariZone_Northeast_AmbipomEvo::
	msgbox SafariZone_Northeast_AmbipomEvo_Text, MSGBOX_NPC
	end

SafariZone_Northeast_AmbipomEvo_Text:
	.string "J'adore le Pokémon Capumain!\n"
	.string "Il est trop mignon!\p"
	.string "Tu savais qu'il peut évoluer?\p"
	.string "Fais-lui utiliser une capacité qui\n"
	.string "fait rire tout le monde, et il\l"
	.string "évoluera!\p"
	.string "Les Capumain sont adorables!$"

@ Event scripts for SafariZone_Northeast are in SafariZone_South/scripts.inc
