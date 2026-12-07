Route117_PokemonDayCare_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route117_PokemonDayCare_OnTransition
	.byte 0

Route117_PokemonDayCare_OnTransition:
	setflag FLAG_LANDMARK_POKEMON_DAYCARE
	end

Route117_PokemonDayCare_Incense::
	msgbox Route117_PokemonDayCare_Incense_Text, MSGBOX_NPC
	end

Route117_PokemonDayCare_Incense_Text:
	.string "Certains Pokémon ne s'obtiennent\n"
	.string "qu'en les faisant naître avec un\l"
	.string "Encens tenu. Il en existe 2 sortes.\p"
	.string "Combien peut-on en obtenir ainsi?\n"
	.string "Pour l'instant, 9 Pokémon différents\l"
	.string "peuvent naître grâce à l'Encens.$"
