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
	.string "Merci d'utiliser le système\nCadeau Myst.\pEn tenant la Carte Miracle,\nvous pouvez effectuer des\psondages dans les Boutiques\nPokémon.\pUtilisez ces sondages pour inviter\ndes Dresseurs à Atalanopolis.\pLaissez-moi vous donner un mot\nde passe secret:\p«Donne-Moi\nUn Combat»\pEcrivez ça sur un sondage et\nenvoyez-le au Système de\pCommunication Sans Fil.$"

sText_MysteryGiftVisitingTrainerArrived:
	.string "Merci d'utiliser le système\nCadeau Myst.\pUn Dresseur arrivé à Atalanopolis\nvous cherche.\pOn espère que vous apprecierez\nle combat contre ce Dresseur.\pVous pouvez inviter des Dresseurs\nen entrant le mot de passe.\pEssayez de trouver des mots de\npasse qui pourraient fonctionner.$"
