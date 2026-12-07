.set LOCALID_STEVEN, 1

MeteorFalls_StevensCave_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, EncounterTable
	map_script MAP_SCRIPT_ON_TRANSITION, EncounterTable
	.byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_STEVEN_REMATCH, MeteorFalls_StevensCave_EventScript_StevenRematch
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	setflag FLAG_SIDNEY_REMATCH
	setflag FLAG_PHOEBE_REMATCH
	setflag FLAG_GLACIA_REMATCH
	setflag FLAG_DRAKE_REMATCH
	setflag FLAG_WALLACE_REMATCH
	release
	end

MeteorFalls_StevensCave_EventScript_StevenRematch::
	waitse
	playse SE_PIN
	applymovement LOCALID_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst2, MSGBOX_DEFAULT
	getpartysize
	goto_if_eq VAR_RESULT, 1, MeteorFalls_StevensCave_EventScript_StevenRematch_ForceSingles
	setflag FLAG_SYS_SET_BATTLE_BGM
	setvar VAR_TEMP_F, MUS_HG_VS_CHAMPION
	trainerbattle_no_intro TRAINER_STEVEN_2_DOUBLE, MeteorFalls_StevensCave_Text_StevenDefeat2
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue2, MSGBOX_DEFAULT
	clearflag FLAG_STEVEN_REMATCH
	goto_if_unset FLAG_ARCEUS_EGG_GIVE MeteorFalls_StevensCave_EventScript_StevenArceusEvent
	release
	end

MeteorFalls_StevensCave_EventScript_StevenRematch_ForceSingles::
	setflag FLAG_SYS_SET_BATTLE_BGM
	setvar VAR_TEMP_F, MUS_HG_VS_CHAMPION
	trainerbattle_no_intro TRAINER_STEVEN_2_SINGLE, MeteorFalls_StevensCave_Text_StevenDefeat2
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue2, MSGBOX_DEFAULT
	clearflag FLAG_STEVEN_REMATCH
	goto_if_unset FLAG_ARCEUS_EGG_GIVE MeteorFalls_StevensCave_EventScript_StevenArceusEvent
	release
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_EventScript_StevenArceusEvent::
	msgbox MeteorFalls_StevensCave_Text_ArceusEvent1, MSGBOX_DEFAULT
	setflag FLAG_ARCEUS_EGG_GIVE
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_ARCEUS
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, MeteorFalls_StevensCave_EventScript_StevenArceusEventToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, MeteorFalls_StevensCave_EventScript_StevenArceusEventToPC
	release
	end

MeteorFalls_StevensCave_EventScript_StevenArceusEventToParty::
	call Common_EventScript_GetGiftMonPartySlot
	msgbox MeteorFalls_StevensCave_Text_ArceusEvent2, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_EventScript_StevenArceusEventToPC::
	call Common_EventScript_TransferredToPC
	msgbox MeteorFalls_StevensCave_Text_ArceusEvent2, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ArceusEvent1:
	.string "Et… je veux te donner quelque\n"
	.string "chose que j'ai trouvé en creusant.\p"
	.string "C'est un Œuf étrange.\p"
	.string "Je le porte depuis des semaines,\n"
	.string "mais il refuse d'éclore.\p"
	.string "Tu es un Dresseur plus fort que moi,\n"
	.string "alors tu arriveras peut-être à le\l"
	.string "faire éclore.$"

MeteorFalls_StevensCave_Text_ArceusEvent2:
	.string "Je me demande quel Pokémon pond\n"
	.string "ses Œufs entre les rochers avant\l"
	.string "de s'en aller…\p"
	.string "Un Pokémon ancien, peut-être?\p"
	.string "Hé hé… Qui sait…$"

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "Pierre: Oh, waouh, {PLAYER}{KUN}. Je suis\n"
	.string "surpris que tu aies su où me trouver.\p"
	.string "Est-ce que… tu me considères juste\n"
	.string "comme un maniaque du type Roche?\p"
	.string "Non, je ne pense pas…\p"
	.string "Nous nous sommes battus côte à côte\n"
	.string "au Centre Spatial d'Algatia.\p"
	.string "Tu dois savoir mieux que quiconque de\n"
	.string "quelle façon je me bats.\p"
	.string "OK, {PLAYER}{KUN}, si tu cherches un vrai défi,\n"
	.string "je suis ton homme!$"

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst2:
	.string "Pierre: Oh, salut, {PLAYER}{KUN}.\p"
	.string "Te revoilà. Marc m'a dit que tu\n"
	.string "l'avais de nouveau battu, lui et tout\l"
	.string "le Conseil 4. C'est incroyable!\p"
	.string "Moi aussi, je suis devenu plus fort.\n"
	.string "Tu veux bien m'offrir un vrai défi?\p"
	.string "Bien, {PLAYER}{KUN}, allons-y!$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "Toi… Je ne pensais pas que tu\n"
	.string "avais progressé à ce point…$"

MeteorFalls_StevensCave_Text_StevenDefeat2:
	.string "Toi…\n"
	.string "Plus personne ne peut te surpasser.$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "Pierre: En y repensant, j'ai eu ce\n"
	.string "pressentiment dès notre première\l"
	.string "rencontre à la Grotte Granite.\p"
	.string "Je pensais bien que tu finirais\n"
	.string "par devenir Maître.\p"
	.string "Mes prédictions se réalisent\n"
	.string "souvent.\p"
	.string "Et où vas-tu aller, maintenant?\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Hé hé, que dirais-tu de ça?\p"
	.string "Commence par affronter de nouveau\n"
	.string "le Conseil 4. Il paraît qu'ils sont\l"
	.string "bien plus forts. Qu'en penses-tu?$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue2:
	.string "Pierre: En y repensant, j'ai eu ce\n"
	.string "pressentiment dès notre première\l"
	.string "rencontre à la Grotte Granite.\p"
	.string "Je pensais bien que tu finirais\n"
	.string "par devenir plus fort que moi.\p"
	.string "Mes prédictions se réalisent\n"
	.string "souvent.\p"
	.string "Et où vas-tu aller, maintenant?\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Hé hé, même moi, je ne saurais\n"
	.string "pas te le dire.$"
