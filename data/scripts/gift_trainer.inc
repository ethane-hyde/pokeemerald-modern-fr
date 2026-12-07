MysteryGiftScript_VisitingTrainer::
	setvaddress MysteryGiftScript_VisitingTrainer
	special ValidateEReaderTrainer
	vgoto_if_eq VAR_RESULT, 0, MysteryGiftScript_VisitingTrainerArrived
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerInstructions
	waitmessage
	waitbuttonpress
	release
	end

MysteryGiftScript_VisitingTrainerArrived:
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerArrived
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftVisitingTrainerInstructions:
	.string "Merci d'utiliser le système\n"
	.string "Cadeau Myst.\p"
	.string "En tenant la Carte Miracle,\n"
	.string "vous pouvez effectuer des\p"
	.string "sondages dans les Boutiques\n"
	.string "Pokémon.\p"
	.string "Utilisez ces sondages pour inviter\n"
	.string "des Dresseurs à Atalanopolis.\p"
	.string "Laissez-moi vous donner un mot\n"
	.string "de passe secret:\p"
	.string "“Donne-moi\n"
	.string "un combat”\p"
	.string "Écrivez ça sur un sondage et\n"
	.string "envoyez-le au Système de\p"
	.string "Communication sans fil.$"

sText_MysteryGiftVisitingTrainerArrived:
	.string "Merci d'utiliser le système\n"
	.string "Cadeau Myst.\p"
	.string "Un Dresseur arrivé à Atalanopolis\n"
	.string "vous cherche.\p"
	.string "On espère que vous apprecierez\n"
	.string "le combat contre ce Dresseur.\p"
	.string "Vous pouvez inviter des Dresseurs\n"
	.string "en entrant le mot de passe.\p"
	.string "Essayez de trouver des mots de\n"
	.string "passe qui pourraient fonctionner.$"
