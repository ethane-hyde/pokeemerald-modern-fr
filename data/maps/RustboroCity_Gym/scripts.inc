RustboroCity_Gym_MapScripts::
	.byte 0

RustboroCity_Gym_EventScript_Roxanne::
	trainerbattle_single TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneIntro, RustboroCity_Gym_Text_RoxanneDefeat, RustboroCity_Gym_EventScript_RoxanneDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Gym_EventScript_RoxanneRematch
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, RustboroCity_Gym_EventScript_GiveRockTomb
	msgbox RustboroCity_Gym_Text_RoxannePostBattle, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneDefeated::
	message RustboroCity_Gym_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox RustboroCity_Gym_Text_StoneBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	goto RustboroCity_Gym_EventScript_GiveRockTomb
	end

RustboroCity_Gym_EventScript_GiveRockTomb::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	goto_if_set FLAG_FINITE_TMS, RustboroCity_Gym_EventScript_GiveRockTombFinite
	msgbox RustboroCity_Gym_Text_ExplainRockTombInfinite, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_GiveRockTombFinite::
	msgbox RustboroCity_Gym_Text_ExplainRockTomb MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneRematch::
	trainerbattle_rematch_double TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxannePreRematch, RustboroCity_Gym_Text_RoxanneRematchDefeat, RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons
	msgbox RustboroCity_Gym_Text_RoxannePostRematch, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Josh::
	trainerbattle_single TRAINER_JOSH, RustboroCity_Gym_Text_JoshIntro, RustboroCity_Gym_Text_JoshDefeat
	msgbox RustboroCity_Gym_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Tommy::
	trainerbattle_single TRAINER_TOMMY, RustboroCity_Gym_Text_TommyIntro, RustboroCity_Gym_Text_TommyDefeat
	msgbox RustboroCity_Gym_Text_TommyPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Marc::
	trainerbattle_single TRAINER_MARC, RustboroCity_Gym_Text_MarcIntro, RustboroCity_Gym_Text_MarcDefeat
	msgbox RustboroCity_Gym_Text_MarcPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, RustboroCity_Gym_EventScript_GymGuidePostVictory
	msgbox RustboroCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_GymGuidePostVictory::
	msgbox RustboroCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_GymStatueCertified::
	msgbox RustboroCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_GymStatue::
	msgbox RustboroCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_RegisterRoxanne::
	lockall
	pokenavcall RustboroCity_Gym_Text_RoxanneRegisterCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Gym_Text_RegisteredRoxanne, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_ROXANNE_MATCH_CALL
	clearflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	releaseall
	end

RustboroCity_Gym_Text_GymGuideAdvice:
	.string "Hé, ça va?\p"
	.string "Écoute!\n"
	.string "Tu veux devenir le Maître?\p"
	.string "Je n'suis pas Dresseur moi, mais je peux\n"
	.string "te donner des conseils pour gagner.\p"
	.string "Marché conclu! Nous viserons donc le\n"
	.string "titre de Maître Pokémon!\p"
	.string "Ton devoir en tant que Dresseur est\n"
	.string "de rassembler des Badges, c'est ça?\p"
	.string "Il s'agit d'une tâche difficile car les\n"
	.string "Champions sont très forts.\p"
	.string "Alors c'est là que j'interviens! Je suis\n"
	.string "là pour te donner de bons conseils!\p"
	.string "Roxanne, Champion D'Arène\n"
	.string "de cette ville, utilise des Pokémon\l"
	.string "du type Roche.\p"
	.string "Le type Roche se caractérise par sa\n"
	.string "résistance, mais il supporte mal les\l"
	.string "capacités des types Eau et Plante.\p"
	.string "Reviens me voir si tu arrives à battre\n"
	.string "le Champion D'Arène.\p"
	.string "Allez, vas-y!$"

RustboroCity_Gym_Text_GymGuidePostVictory:
	.string "Waouh! Quelle victoire époustouflante!\n"
	.string "Mes encouragements ont servi!\p"
	.string "Génial!\n"
	.string "Vérifie ta Carte Dresseur.\p"
	.string "Le Badge Roche, que tu as obtenu,\n"
	.string "doit y être enregistré correctement.\p"
	.string "Autrement dit…\p"
	.string "Tu as fait le premier pas vers le\n"
	.string "titre de Maître Pokémon!\p"
	.string "Tu peux en tirer de la satisfaction!$"

RustboroCity_Gym_Text_JoshIntro:
	.string "Ne prends pas les Dresseurs\n"
	.string "D'Arène à la légère!\l"
	.string "Tu vas voir pourquoi on est meilleurs!$"

RustboroCity_Gym_Text_JoshDefeat:
	.string "Tu as trop de force pour moi…$"

RustboroCity_Gym_Text_JoshPostBattle:
	.string "Tu n'as encore rien vu de l'étonnante\n"
	.string "puissance du type Roche!$"

RustboroCity_Gym_Text_TommyIntro:
	.string "Si tu ne réussis pas à me battre, tu\n"
	.string "n'auras aucune chance face à Roxanne!$"

RustboroCity_Gym_Text_TommyDefeat:
	.string "Waouh! Tu as un certain potentiel!$"

RustboroCity_Gym_Text_TommyPostBattle:
	.string "Roxanne est plus forte que moi\n"
	.string "à plusieurs égards.\p"
	.string "Tu ferais bien de te méfier!$"

RustboroCity_Gym_Text_MarcIntro:
	.string "Je sais qu'on est au milieu de la ville.\n"
	.string "Et alors?\p"
	.string "Mes Pokémon Roche ont besoin\n"
	.string "de place pour s'exprimer!$"

RustboroCity_Gym_Text_MarcDefeat:
	.string "Oh non, non!\n"
	.string "Tu sais te battre toi!$"

RustboroCity_Gym_Text_MarcPostBattle:
	.string "Je dois laisser la main à notre\n"
	.string "Champion.\p"
	.string "Malgré son jeune âge, elle a su choisir\n"
	.string "intelligemment les Pokémon Roche.$"

RustboroCity_Gym_Text_RoxanneIntro:
	.string "Salut! Je suis Roxanne, Champion\n"
	.string "de l'Arène Pokémon de Mérouville.\p"
	.string "Je suis devenue Champion pour\n"
	.string "appliquer dans les combats ce que\l"
	.string "j'ai appris à l'École de Dresseurs.\p"
	.string "Tu voudrais bien me montrer comment\n"
	.string "tu te bats, et avec quels Pokémon?$"

RustboroCity_Gym_Text_RoxanneDefeat:
	.string "Bon…\n"
	.string "J'ai perdu…\p"
	.string "Apparemment, j'ai encore bien\n"
	.string "des choses à apprendre…\p"
	.string "Je comprends.\p"
	.string "Les règles de la Ligue Pokémon\n"
	.string "stipulent que le Champion doit re-\l"
	.string "mettre ceci au Dresseur qui l'a battu.\p"
	.string "Alors accepte ce Badge Roche officiel\n"
	.string "de la Ligue Pokémon.$"

RustboroCity_Gym_Text_ReceivedStoneBadge:
	.string "{PLAYER} reçoit le Badge Roche\n"
	.string "de la part de Roxanne.$"

RustboroCity_Gym_Text_StoneBadgeInfoTakeThis:
	.string "Le Badge Roche augmente la puissance\n"
	.string "d'Attaque de tes Pokémon.\p"
	.string "Il leur permet d'utiliser l'attaque \n"
	.string "de la CS Coupe en dehors des combats.\p"
	.string "Accepte également ça!$"

RustboroCity_Gym_Text_ExplainRockTomb:
	.string "That Technical Machine, TM39,\n"
	.string "contains Rock Tomb.\p"
	.string "It not only inflicts damage by dropping\n"
	.string "rocks, it also lowers Speed.\p"
	.string "If you use a TM, it instantly teaches\n"
	.string "the move to a Pokémon.$"
	.string "Remember, a TM can be used only once,\n"
	.string "so think before you use it.$"

RustboroCity_Gym_Text_ExplainRockTombInfinite:
	.string "That Technical Machine, TM39,\n"
	.string "contains Rock Tomb.\p"
	.string "It not only inflicts damage by dropping\n"
	.string "rocks, it also lowers Speed.\p"
	.string "If you use a TM, it instantly teaches\n"
	.string "the move to a Pokémon.$"
	.string "A TM can be used as many times as you'd\n"
	.string "like, so please enjoy it.$"

RustboroCity_Gym_Text_RoxannePostBattle:
	.string "Puisque tu as tant de force, tu ferais\n"
	.string "bien de combattre d'autres Champions.\p"
	.string "En affrontant plein de Dresseurs, tu\n"
	.string "devrais apprendre beaucoup de choses.$"

RustboroCity_Gym_Text_GymStatue:
	.string "Arène Pokémon de Mérouville$"

RustboroCity_Gym_Text_GymStatueCertified:
	.string "Arène Pokémon de Mérouville\p"
	.string "Nouveau Dresseur Reconnu PAR Roxanne:\n"
	.string "{PLAYER}$"

RustboroCity_Gym_Text_RoxanneRegisterCall:
	.string "… … … … … …\n"
	.string "… … … … … Bip!\p"
	.string "Roxanne: C'est bien {PLAYER}?\n"
	.string "Ici Roxanne de Mérouville.\p"
	.string "J'ai appris de Bastien que tu\n"
	.string "progresses très rapidement en\l"
	.string "tant que Dresseur.\p"
	.string "Bon, je ferais mieux d'oublier que\n"
	.string "tu m'as battue.\p"
	.string "Mais je te promets d'améliorer\n"
	.string "mon Arène pour que tu puisses\l"
	.string "nous affronter de nouveau.\p"
	.string "J'espère t'y revoir très bientôt!\p"
	.string "… … … … … …\n"
	.string "… … … … … Clic!$"

RustboroCity_Gym_Text_RegisteredRoxanne:
	.string "Vous avez enregistré le Champion\n"
	.string "D'Arène Roxanne dans le PokéNav.$"

RustboroCity_Gym_Text_RoxannePreRematch:
	.string "Roxanne: Je suis ravie de te revoir!\p"
	.string "Je suis sûre que nous avons énormément\n"
	.string "progressé depuis notre dernière\l"
	.string "rencontre.\p"
	.string "Voyons voir à quel point!$"

RustboroCity_Gym_Text_RoxanneRematchDefeat:
	.string "Grr…\n"
	.string "Encore perdu…$"

RustboroCity_Gym_Text_RoxannePostRematch:
	.string "Roxanne: J'ai encore beaucoup à\n"
	.string "apprendre au sujet des Pokémon.\p"
	.string "Cette prise de conscience ne fait\n"
	.string "qu'attiser mon amour pour les combats!$"

RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons:
	.string "Roxanne: Je suis ravie de te revoir!\p"
	.string "Je suis sûre que nous avons énormément\n"
	.string "progressé depuis notre dernière\l"
	.string "rencontre.\p"
	.string "Voyons voir à quel point!\p"
	.string "Oh, mais…\n"
	.string "Tu n'as qu'un Pokémon avec toi?\p"
	.string "Reviens me voir avec au moins\n"
	.string "deux Pokémon, s'il te plaît.$"
