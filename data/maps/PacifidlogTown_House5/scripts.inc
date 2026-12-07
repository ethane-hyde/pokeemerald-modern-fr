PacifidlogTown_House5_MapScripts::
	.byte 0

PacifidlogTown_House5_EventScript_MirageIslandWatcher::
	lock
	faceplayer
	specialvar VAR_RESULT, IsMirageIslandPresent
	goto_if_eq VAR_RESULT, TRUE, PacifidlogTown_House5_EventScript_MirageIslandPresent
	msgbox PacifidlogTown_House5_Text_CantSeeMirageIslandToday, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House5_EventScript_MirageIslandPresent::
	msgbox PacifidlogTown_House5_Text_CanSeeMirageIslandToday, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House5_EventScript_Gentleman::
	msgbox PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather, MSGBOX_NPC
	end

PacifidlogTown_House5_Text_CantSeeMirageIslandToday:
	.string "Je n'vois pas l'Ile Mirage aujourd'hui…$"

PacifidlogTown_House5_Text_CanSeeMirageIslandToday:
	.string "Oh! Oh mon Dieu! On peut voir\n"
	.string "l'Ile Mirage aujourd'hui!$"

PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather:
	.string "L'Île Mirage…\p"
	.string "Elle doit apparaître et disparaître\n"
	.string "selon les conditions météo qui\l"
	.string "créent les mirages.\p"
	.string "Ou apparaît-elle et disparaît-elle\n"
	.string "vraiment?\p"
	.string "…\p"
	.string "Et si c'était un Pokémon qui faisait\n"
	.string "apparaître et disparaître l'île?\p"
	.string "Je suis sûr que c'est un Pokémon\n"
	.string "fabuleux.$"
