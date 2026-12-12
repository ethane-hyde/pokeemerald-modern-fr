.set LOCALID_A, 3
.set LOCALID_B, 3
.set LOCALID_C, 3
.set LOCALID_D, 4
.set LOCALID_E, 2
.set LOCALID_F, 4
.set LOCALID_G, 14
.set LOCALID_H, 6
.set LOCALID_I, 7
.set LOCALID_J, 2
.set LOCALID_K, 3
.set LOCALID_L, 3
.set LOCALID_M, 9
.set LOCALID_N, 4
.set LOCALID_O, 3
.set LOCALID_P, 11
.set LOCALID_Q, 8
.set LOCALID_R, 10
.set LOCALID_S, 2
.set LOCALID_T, 12
.set LOCALID_U, 3
.set LOCALID_V, 4
.set LOCALID_W, 6
.set LOCALID_X, 3
.set LOCALID_Y, 6
.set LOCALID_Z, 9
.set LOCALID_EM, 1
.set LOCALID_QM, 2
@…
@‘
@’

@A

U_A_Sign::
	lockall
	msgbox U_A_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x26A, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_A_Check_Flag
	end

U_Show_A_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_A
	end

U_Show_A::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_A, U_Show_A_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_A_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_A_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_A, Went_Away_U_A_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x26A
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_A_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_A_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_A_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_A_Text:
	.string "Des magazines Pokémon!\n"
	.string "Nos amis les Pokémon…\p"
	.string "Manuel Pokémon…\n"
	.string "Adorables Pokémon…\p"
	.string "Les 28 formes de Zarbi…\n"
	.string "La première est le A.$"

U_A_Text_Found:
	.string "Une étrange créature est apparue.\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi A!\p"
	.string "Zarbi A est retourné dans sa grotte.$"

@B

U_B_Sign::
	lockall
	msgbox U_B_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x26B, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_B_Check_Flag
	end

U_Show_B_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_B
	end

U_Show_B::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_A, U_Show_B_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_B_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_B_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_B, Went_Away_U_B_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x26B
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_B_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_B_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_B_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_B_Text:
	.string "Ce vase a l'air de valoir cher…\n"
	.string "Vous jetez un œil à l'intérieur…\p"
	.string "Il contient un mot. Voici ce qu'il dit:\p"
	.string "“Seuls, il ne se passe rien.\n"
	.string "Mais à deux ou plus, on dit\l"
	.string "qu'un étrange pouvoir apparaît.”$"

U_B_Text_Found:
	.string "Une étrange créature est apparue.\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi B!\p"
	.string "Zarbi B est retourné dans sa grotte.$"

@C

U_C_Sign::
	lockall
	msgbox U_C_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x26C, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_C_Check_Flag
	end

U_Show_C_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_C
	end

U_Show_C::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_C, U_Show_C_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_C_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_C_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_C, Went_Away_U_C_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x26C
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_C_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_C_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_C_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_C_Text:
	.string "Il y a un mot sur le frigo.\n"
	.string "Voici ce qu'il dit:\p"
	.string "Au commencement était le Verbe,\n"
	.string "et le Verbe était auprès de Dieu,\l"
	.string "et le Verbe était Dieu.\p"
	.string "Il y a aussi un gâteau au chocolat\n"
	.string "en forme de C à l'intérieur.$"

U_C_Text_Found:
	.string "Le gâteau au chocolat a bougé!\n"
	.string "C'était en fait un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi C!\p"
	.string "Zarbi C est retourné dans sa grotte.$"

@D

U_D_Sign::
	lockall
	msgbox U_D_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x26D, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_D_Check_Flag
	end

U_Show_D_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_D
	end

U_Show_D::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_D, U_Show_D_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_D_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_D_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_D, Went_Away_U_D_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x26D
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_D_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_D_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_D_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_D_Text:
	.string "Un journal intime vieux de plusieurs\n"
	.string "années. Il est presque illisible, mais\l"
	.string "quelques pages se déchiffrent.\p"
	.string "“L'une parle d'une étrange créature\n"
	.string "en forme de lettre, capable de\l"
	.string "voyager entre les dimensions.”$"

U_D_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "le journal. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi D!\p"
	.string "Zarbi D est retourné dans sa grotte.$"

@E

U_E_Sign::
	lockall
	msgbox U_E_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x26E, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_E_Check_Flag
	end

U_Show_E_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_E
	end

U_Show_E::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_E, U_Show_E_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_E_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_E_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_E, Went_Away_U_E_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x26E
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_E_Movement:
	walk_left
	walk_left
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_E_Movement:
	emote_exclamation_mark
	delay_8
	face_down
	step_end

Went_Away_U_E_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_E_Text:
	.string "Ce rocher…\p"
	.string "Il a quelque chose de particulier.\p"
	.string "Il est marqué de la lettre “E”.$"

U_E_Text_Found:
	.string "Un Pokémon a soudain surgi de\n"
	.string "derrière le rocher!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi E!\p"
	.string "Zarbi E est retourné dans sa grotte.$"

@F

U_F_Sign::
	lockall
	msgbox U_F_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x26F, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_F_Check_Flag
	end

U_Show_F_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_F
	end

U_Show_F::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_F, U_Show_F_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_F_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_F_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_F, Went_Away_U_F_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x26F
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_F_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_F_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_F_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_F_Text:
	.string "Le téléphone capte un signal, et une\n"
	.string "voix répète le même message en boucle.\p"
	.string "“Ils semblent communiquer entre eux\n"
	.string "par télépathie.\l"
	.string "Ils sont toujours collés aux murs.”\p"
	.string "Vous raccrochez le téléphone.$"

U_F_Text_Found:
	.string "Il y avait quelque chose collé\n"
	.string "derrière une affiche. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi F!\p"
	.string "Zarbi F est retourné dans sa grotte.$"

@G

U_G_Sign::
	lockall
	msgbox U_G_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x270, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_G_Check_Flag
	end

U_Show_G_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_G
	end

U_Show_G::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_G, U_Show_G_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_G_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_G_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_G, Went_Away_U_G_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x270
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_G_Movement:
	walk_down
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_G_Movement:
	emote_exclamation_mark
	delay_8
	face_down
	step_end

Went_Away_U_G_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_G_Text:
	.string "Il y a d'étranges inscriptions\n"
	.string "sur le mur.\p"
	.string "Ce qui est écrit n'a pas beaucoup\n"
	.string "de sens, mais vous distinguez\l"
	.string "la lettre “G”.$"

U_G_Text_Found:
	.string "Une créature a surgi du\n"
	.string "comptoir de gauche!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi G!\p"
	.string "Zarbi G est retourné dans sa grotte.$"

@H

U_H_Sign::
	lockall
	msgbox U_H_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x271, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_H_Check_Flag
	end

U_Show_H_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_H
	end

U_Show_H::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_H, U_Show_H_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_H_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_H_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_H, Went_Away_U_H_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x271
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_H_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_H_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_H_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_H_Text:
	.string "Ce tiroir a quelque chose\n"
	.string "de bizarre.\p"
	.string "Il porte un autocollant sur lequel\n"
	.string "est écrite la lettre “H”.$"

U_H_Text_Found:
	.string "Un Pokémon a surgi du tiroir!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi H!\p"
	.string "Zarbi H est retourné dans sa grotte.$"

@I

U_I_Sign::
	lockall
	msgbox U_I_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x272, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_I_Check_Flag
	end

U_Show_I_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_I
	end

U_Show_I::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_I, U_Show_I_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_I_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_I_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_I, Went_Away_U_I_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x272
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_I_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_I_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_I_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_I_Text:
	.string "Les étagères débordent de produits\n"
	.string "dérivés Pokémon en tout genre.\p"
	.string "Il y a même une peluche Pokémon\n"
	.string "en forme de I!$"

U_I_Text_Found:
	.string "La peluche était en fait un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi I!\p"
	.string "Zarbi I est retourné dans sa grotte.$"

@J

U_J_Sign::
	lockall
	msgbox U_J_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x273, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_J_Check_Flag
	end

U_Show_J_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_J
	end

U_Show_J::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_J, U_Show_J_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_J_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_J_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_J, Went_Away_U_J_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x273
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_J_Movement:
	walk_right
	walk_right
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_J_Movement:
	emote_exclamation_mark
	delay_8
	face_up
	step_end

Went_Away_U_J_Movement:
	set_invisible
	walk_left
	walk_left
	step_end

U_J_Text:
	.string "Il y a un post-it. Voici ce\n"
	.string "qu'il dit:\p"
	.string "“Avec leur forme d'écriture antique,\n"
	.string "on ignore qui, du langage ou d'eux,\l"
	.string "est apparu en premier.”$"

U_J_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "les cartons. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi J!\p"
	.string "Zarbi J est retourné dans sa grotte.$"

@K

U_K_Sign::
	lockall
	msgbox U_K_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x274, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_K_Check_Flag
	end

U_Show_K_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_K
	end

U_Show_K::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_K, U_Show_K_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_K_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_K_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_K, Went_Away_U_K_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x274
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_K_Movement:
	walk_left
	walk_left
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_K_Movement:
	emote_exclamation_mark
	delay_8
	face_down
	step_end

Went_Away_U_K_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_K_Text:
	.string "Le distributeur est presque vide.\n"
	.string "Il ne reste qu'une canette de café.\p"
	.string "On dirait que la canette bouge\n"
	.string "toute seule. Impossible…$"

U_K_Text_Found:
	.string "La canette de café a bougé!\n"
	.string "C'était un Pokémon depuis le début!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi K!\p"
	.string "Zarbi K est retourné dans sa grotte.$"

@L

U_L_Sign::
	lockall
	msgbox U_L_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x275, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_L_Check_Flag
	end

U_Show_L_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_L
	end

U_Show_L::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_L, U_Show_L_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_L_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_L_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_L, Went_Away_U_L_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x275
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_L_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_L_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_L_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_L_Text:
	.string "Ce tiroir a quelque chose\n"
	.string "de bizarre.\p"
	.string "Il porte une étiquette avec un\n"
	.string "dessin en forme de L.$"

U_L_Text_Found:
	.string "Un Pokémon a surgi du tiroir!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi L!\p"
	.string "Zarbi L est retourné dans sa grotte.$"

@M

U_M_Sign::
	lockall
	msgbox U_M_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x276, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_M_Check_Flag
	end

U_Show_M_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_M
	end

U_Show_M::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_M, U_Show_M_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_M_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_M_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_M, Went_Away_U_M_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x276
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_M_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_M_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_M_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_M_Text:
	.string "C'est rempli de livres en tout genre.\p"
	.string "Il y a un livre intéressant sur\n"
	.string "les écritures antiques.\p"
	.string "“Ils ont la forme d'une écriture\n"
	.string "antique. On ignore lequel des deux\l"
	.string "est apparu en premier. Les recherches\l"
	.string "se poursuivent, sans résultat.”$"

U_M_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "la bibliothèque. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi M!\p"
	.string "Zarbi M est retourné dans sa grotte.$"

@N

U_N_Sign::
	lockall
	msgbox U_N_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x277, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_N_Check_Flag
	end

U_Show_N_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_N
	end

U_Show_N::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_N, U_Show_N_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_N_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_N_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_N, Went_Away_U_N_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x277
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_N_Movement:
	walk_right
	walk_up
	walk_up
	walk_up
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_N_Movement:
	emote_exclamation_mark
	delay_8
	face_up
	step_end

Went_Away_U_N_Movement:
	set_invisible
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

U_N_Text:
	.string "Il y a un fruit à la forme étrange!\n"
	.string "On dirait la lettre “N”.$"

U_N_Text_Found:
	.string "Ce n'était pas un fruit!\n"
	.string "C'était un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi N!\p"
	.string "Zarbi N est retourné dans sa grotte.$"

@O

U_O_Sign::
	lockall
	msgbox U_O_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x278, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_O_Check_Flag
	end

U_Show_O_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_O
	end

U_Show_O::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_O, U_Show_O_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_O_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_O_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_O, Went_Away_U_O_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x278
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_O_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_O_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_O_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_O_Text:
	.string "Un texte est gravé sur\n"
	.string "cette pierre tombale:\p"
	.string "“Ils vivent en partie dans une\n"
	.string "dimension parallèle que les savants\l"
	.string "nomment le …….”\p"
	.string "La dernière phrase est illisible.\n"
	.string "Le texte continue:\p"
	.string "“Là-bas, objets et créatures ne sont\n"
	.string "pas faits de matière, mais d'idées.”$"

U_O_Text_Found:
	.string "Un Pokémon était derrière la tombe!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi O!\p"
	.string "Zarbi O est retourné dans sa grotte.$"

@P

U_P_Sign::
	lockall
	msgbox U_P_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x279, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_P_Check_Flag
	end

U_Show_P_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_P
	end

U_Show_P::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_P, U_Show_P_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_P_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_P_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_P, Went_Away_U_P_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x279
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_P_Movement:
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_P_Movement:
	emote_exclamation_mark
	delay_8
	face_DOWN
	step_end

Went_Away_U_P_Movement:
	set_invisible
	step_end

U_P_Text:
	.string "Il y a une petite plaque avec un texte:\p"
	.string "“D'antiques gravures sur pierre\n"
	.string "montrent des gens agenouillés devant\l"
	.string "des nuées tourbillonnantes de ces\l"
	.string "Pokémon. Les premières civilisations\l"
	.string "les vénéraient, ou les craignaient,\l"
	.string "comme des messagers.”$"

U_P_Text_Found:
	.string "Un Pokémon est soudain apparu!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi P!\p"
	.string "Zarbi P est retourné dans sa grotte.$"

@Q

U_Q_Sign::
	lockall
	msgbox U_Q_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x27A, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_Q_Check_Flag
	end

U_Show_Q_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_Q
	end

U_Show_Q::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_Q, U_Show_Q_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_Q_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_Q_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_Q, Went_Away_U_Q_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x27A
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_Q_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_Q_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_Q_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_Q_Text:
	.string "Il y a un livre de biologie écrit\n"
	.string "par un célèbre scientifique:\p"
	.string "“Au sommet de leur activité, les\n"
	.string "boussoles tournent sans fin, les\l"
	.string "horloges reculent ou sautent des\l"
	.string "minutes, les gravures changent de\l"
	.string "forme quand nul ne les regarde, et\l"
	.string "les murmures résonnent avec votre\l"
	.string "propre voix.”$"

U_Q_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "le meuble. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi Q!\p"
	.string "Zarbi Q est retourné dans sa grotte.$"

@R

U_R_Sign::
	lockall
	msgbox U_R_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x27B, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_R_Check_Flag
	end

U_Show_R_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_R
	end

U_Show_R::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_R, U_Show_R_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_R_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_R_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_R, Went_Away_U_R_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x27B
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_R_Movement:
	walk_right
	walk_right
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_R_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_R_Movement:
	set_invisible
	walk_up
	walk_up
	walk_up
	step_end

U_R_Text:
	.string "Il y a un morceau de charbon sur\n"
	.string "le meuble. Sa forme rappelle\l"
	.string "étrangement la lettre “R”.$"

U_R_Text_Found:
	.string "Ce n'était pas du charbon!\n"
	.string "C'était un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi R!\p"
	.string "Zarbi R est retourné dans sa grotte.$"

@S

U_S_Sign::
	lockall
	msgbox U_S_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x27C, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_S_Check_Flag
	end

U_Show_S_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_S
	end

U_Show_S::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_S, U_Show_S_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_S_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_S_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_S, Went_Away_U_S_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x27C
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_S_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_S_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_S_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_S_Text:
	.string "{CLEAR_TO 0x0a}Objet voulu{CLEAR_TO 0x82}Échange\n"
	.string "{CLEAR_TO 0x06}Tesson Rouge{CLEAR_TO 0x59}{LEFT_ARROW}{RIGHT_ARROW}{CLEAR_TO 0x7d}Pierre Feu{CLEAR_TO 0xc8}\p"
	.string "{CLEAR_TO 0x0a}Objet voulu{CLEAR_TO 0x82}Échange\n"
	.string "{CLEAR_TO 0x06}Tesson Jaune{CLEAR_TO 0x59}{LEFT_ARROW}{RIGHT_ARROW}{CLEAR_TO 0x74}Pierre Foudre{CLEAR_TO 0xc8}\p"
	.string "{CLEAR_TO 0x0a}Objet voulu{CLEAR_TO 0x82}Échange\n"
	.string "{CLEAR_TO 0x0a}Tesson Bleu{CLEAR_TO 0x59}{LEFT_ARROW}{RIGHT_ARROW}{CLEAR_TO 0x7d}Pierre Eau{CLEAR_TO 0xc8}\p"
	.string "{CLEAR_TO 0x0a}Objet voulu{CLEAR_TO 0x82}Échange\n"
	.string "{CLEAR_TO 0x09}Tesson Vert{CLEAR_TO 0x59}{LEFT_ARROW}{RIGHT_ARROW}{CLEAR_TO 0x75}Pierre Plante\p"
	.string "Il y a aussi une grosse lettre “S”.$"

U_S_Text_Found:
	.string "Hein? Il y a quelque chose derrière\n"
	.string "l'affiche. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi S!\p"
	.string "Zarbi S est retourné dans sa grotte.$"

@T

U_T_Sign::
	lockall
	msgbox U_T_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x27D, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_T_Check_Flag
	end

U_Show_T_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_T
	end

U_Show_T::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_T, U_Show_T_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_T_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_T_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_T, Went_Away_U_T_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x27D
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_T_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_T_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_T_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_T_Text:
	.string "Il y a quelque chose à l'écran:\p"
	.string "“Une formation rare, appelée la\n"
	.string "Spirale Œil, n'a été vue que deux fois.\l"
	.string "Les témoins décrivent une sensation\l"
	.string "de chute sans fin vers l'intérieur,\l"
	.string "puis un réveil dans un lieu un peu\l"
	.string "faux, aux couleurs plus ternes, où\l"
	.string "les ombres s'attardent trop.”$"

U_T_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "la machine. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi T!\p"
	.string "Zarbi T est retourné dans sa grotte.$"

@U

U_U_Sign::
	lockall
	msgbox U_U_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x27E, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_U_Check_Flag
	end

U_Show_U_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_U
	end

U_Show_U::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_U, U_Show_U_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_U_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_U_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_U, Went_Away_U_U_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x27E
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_U_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_U_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_U_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_U_Text:
	.string "Cette maquette de bateau est\n"
	.string "incroyable!\p"
	.string "Elle a la forme de la lettre “U”.$"

U_U_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "la maquette. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi U!\p"
	.string "Zarbi U est retourné dans sa grotte.$"

@V

U_V_Sign::
	lockall
	msgbox U_V_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x27F, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_V_Check_Flag
	end

U_Show_V_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_V
	end

U_Show_V::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_V, U_Show_V_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_V_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_V_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_V, Went_Away_U_V_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x27F
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_V_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_V_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_V_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_V_Text:
	.string "Ce tiroir a quelque chose\n"
	.string "de bizarre.\p"
	.string "Il y a un “V” écrit dessus.$"

U_V_Text_Found:
	.string "Un Pokémon a surgi du tiroir!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi V!\p"
	.string "Zarbi V est retourné dans sa grotte.$"

@W

U_W_Sign::
	lockall
	msgbox U_W_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x280, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_W_Check_Flag
	end

U_Show_W_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_W
	end

U_Show_W::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_W, U_Show_W_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_W_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_W_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_W, Went_Away_U_W_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x280
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_W_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_W_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_W_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_W_Text:
	.string "Des magazines Pokémon!\n"
	.string "Nos amis les Pokémon…\p"
	.string "Manuel Pokémon…\n"
	.string "Adorables Pokémon…\p"
	.string "Les formes étranges de Zarbi…$"

U_W_Text_Found:
	.string "Une étrange créature est apparue.\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi W!\p"
	.string "Zarbi W est retourné dans sa grotte.$"

@X

U_X_Sign::
	lockall
	msgbox U_X_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x281, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_X_Check_Flag
	end

U_Show_X_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_X
	end

U_Show_X::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_X, U_Show_X_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_X_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_X_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_X, Went_Away_U_X_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x281
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_X_Movement:
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_X_Movement:
	emote_exclamation_mark
	delay_8
	face_up
	step_end

Went_Away_U_X_Movement:
	set_invisible
	step_end

U_X_Text:
	.string "Ce rocher…\p"
	.string "Il est marqué d'un “X”.$"

U_X_Text_Found:
	.string "Un Pokémon a soudain surgi de\n"
	.string "derrière le rocher!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi X!\p"
	.string "Zarbi X est retourné dans sa grotte.$"

@Y

U_Y_Sign::
	lockall
	msgbox U_Y_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x282, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_Y_Check_Flag
	end

U_Show_Y_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_Y
	end

U_Show_Y::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_Y, U_Show_Y_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_Y_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_Y_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_Y, Went_Away_U_Y_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x282
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_Y_Movement:
	walk_up
	walk_up
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_Y_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_Y_Movement:
	set_invisible
	walk_down
	walk_down
	step_end

U_Y_Text:
	.string "Les feuilles de l'arbre bougent\n"
	.string "doucement, alors qu'il n'y a\l"
	.string "pas un souffle d'air.$"

U_Y_Text_Found:
	.string "Il y avait autre chose derrière\n"
	.string "l'arbre. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi Y!\p"
	.string "Zarbi Y est retourné dans sa grotte.$"

@Z

U_Z_Sign::
	lockall
	msgbox U_Z_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x283, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_Z_Check_Flag
	end

U_Show_Z_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_Z
	end

U_Show_Z::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_Z, U_Show_Z_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_Z_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_Z_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_Z, Went_Away_U_Z_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x283
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_Z_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_Z_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_Z_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_Z_Text:
	.string "Sur la boîte, en grosses lettres rouges:\n"
	.string "{COLOR RED}“Ne pas ouvrir! Danger!”$"

U_Z_Text_Found:
	.string "La curiosité a été la plus forte!\p"
	.string "Une fois la boîte ouverte, quelque\n"
	.string "chose en a bondi. Un Pokémon!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi Z!\p"
	.string "Zarbi Z est retourné dans sa grotte.$"

@EM

U_EM_Sign::
	lockall
	msgbox U_EM_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x284, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_EM_Check_Flag
	end

U_Show_EM_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_EM
	end

U_Show_EM::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_EM, U_Show_EM_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_EM_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_EM_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EM, Went_Away_U_EM_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x284
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_EM_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_EM_Movement:
	emote_exclamation_mark
	delay_8
	face_right
	step_end

Went_Away_U_EM_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_EM_Text:
	.string "Il y a des inscriptions sur le mur.\n"
	.string "Elles disent:\p"
	.string "“Cette salle est un miroir!”$"

U_EM_Text_Found:
	.string "Un Pokémon est soudain apparu!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi “!”!\p"
	.string "Zarbi “!” est retourné dans sa grotte.$"

@QM

U_QM_Sign::
	lockall
	msgbox U_QM_Text, MSGBOX_SIGN
	closemessage
	goto_if_set FLAG_UNUSED_0x285, Test_Event_Check_U_Remaining
	goto_if_set FLAG_COLLECTED_ALL_GOLD_SYMBOLS, U_Show_QM_Check_Flag
	end

U_Show_QM_Check_Flag::
	goto_if_set FLAG_UNOWN_CHAMBER_OPEN, U_Show_QM
	end

U_Show_QM::
	callnative RemoveFollowingPokemon
	applymovement LOCALID_QM, U_Show_QM_Movement
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Show_Player_U_QM_Movement
	waitmovement 0
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox U_QM_Text_Found, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_QM, Went_Away_U_QM_Movement
	waitmovement 0
	subvar VAR_TEST, 1
	setflag FLAG_UNUSED_0x285
	callnative UpdateFollowingPokemon
	goto_if_eq VAR_TEST, 0, Test_Event_All_U_Found
	goto Test_Event_Check_U_Remaining
	releaseall
	end

U_Show_QM_Movement:
	walk_down
	walk_down
	set_visible
	jump_in_place_down
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	step_end

Show_Player_U_QM_Movement:
	emote_exclamation_mark
	delay_8
	face_left
	step_end

Went_Away_U_QM_Movement:
	set_invisible
	walk_up
	walk_up
	step_end

U_QM_Text:
	.string "Il y a des inscriptions sur le mur.\n"
	.string "Elles disent:\p"
	.string "“Cette salle est un miroir?”$"

U_QM_Text_Found:
	.string "Un Pokémon est soudain apparu!\p"
	.string "{COLOR BLUE}Vous avez trouvé Zarbi “?”!\p"
	.string "Zarbi “?” est retourné dans sa grotte.$"

@COMMON SCRIPTS

Test_Event_Check_End::
	releaseall
	end

Test_Event_Check_U_Remaining::
	fadedefaultbgm
	buffernumberstring STR_VAR_1, VAR_TEST
	msgbox Test_Event_Check_U_Remaining_Text, MSGBOX_DEFAULT
	closemessage
	return

Test_Event_Check_U_Remaining_Text:
	.string "{COLOR RED}Il reste {STR_VAR_1} Zarbi à trouver.$"

Test_Event_All_U_Found::
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
	waitmoncry
	msgbox Test_Event_All_U_Found_Text, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_TEST_DONE
	releaseall
	end

Test_Event_All_U_Found_Text:
	.string "{COLOR RED}Vous avez trouvé toutes les formes\n"
	.string "de Zarbi!\p"
	.string "Ce serait une bonne idée d'aller voir\n"
	.string "la salle des Zarbi.$"
