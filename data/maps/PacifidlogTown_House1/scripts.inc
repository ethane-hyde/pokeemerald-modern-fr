PacifidlogTown_House1_MapScripts::
	.byte 0

PacifidlogTown_House1_EventScript_Man::
	msgbox PacifidlogTown_House1_Text_RegiStory, MSGBOX_NPC
	end

PacifidlogTown_House1_EventScript_Woman::
	msgbox PacifidlogTown_House1_Text_SixDotsOpenThreeDoors, MSGBOX_NPC
	end

PacifidlogTown_House1_Text_RegiStory:
	.string "Dans la région de Hoenn, il existe\n"
	.string "cinq Pokémon qui symbolisent la\l"
	.string "puissance de la roche, de la glace,\l"
	.string "de l'acier, de l'électricité et\l"
	.string "de l'énergie draconique.\p"
	.string "On raconte qu'ils se cachent au\n"
	.string "fond de grottes.\p"
	.string "C'est une histoire que j'ai entendue\n"
	.string "quand j'étais petit.$"

PacifidlogTown_House1_Text_SixDotsOpenThreeDoors:
	.string "“Six points ouvrent cinq portes.”\p"
	.string "Pépé disait souvent ça, mais je ne\n"
	.string "sais pas ce que ça veut dire.$"

