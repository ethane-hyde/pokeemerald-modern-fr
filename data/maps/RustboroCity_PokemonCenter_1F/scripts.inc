.set LOCALID_NURSE, 1

RustboroCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

RustboroCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_RUSTBORO_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

RustboroCity_PokemonCenter_1F_ProbopassEvo::
	msgbox RustboroCity_PokemonCenter_1F_ProbopassEvo_Text, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_ProbopassEvo_Text:
	.string "Tarinor évolue et devient de type\n"
	.string "Roche et Acier.\p"
	.string "Pour évoluer, il doit se trouver\n"
	.string "près d'un champ magnétique puissant.\p"
	.string "Ces lieux sont rares à Hoenn, alors\n"
	.string "des scientifiques ont trouvé une\l"
	.string "autre solution: faire tenir une\l"
	.string "Pierrefoudre à Tarinor renforce\l"
	.string "assez son champ magnétique pour\l"
	.string "déclencher l'évolution!\p"
	.string "Je me demande de quoi sont faites\n"
	.string "les Pierrefoudres…$"

RustboroCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

RustboroCity_PokemonCenter_1F_EventScript_Man::
	msgbox RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Boy::
	msgbox RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Girl::
	msgbox RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities:
	.string "Mon Pokémon est Naïf et celui de mon\n"
	.string "ami est Jovial. C'est leur nature.\p"
	.string "C'est fascinant de voir comme les\n"
	.string "Pokémon ont leur caractère!$"

RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon:
	.string "Tout comme chez les hommes, il existe\n"
	.string "des Pokémon mâles et femelles.\p"
	.string "Mais la différence entre les deux sexes\n"
	.string "ne saute pas aux yeux.$"

RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor:
	.string "L'homme de la maison voisine m'a donné\n"
	.string "une CS!\p"
	.string "Je l'ai apprise à mon Pokémon pour\n"
	.string "qu'il Coupe les petits arbres.$"

