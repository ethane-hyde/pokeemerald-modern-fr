MysteryGiftScript_OldSeaMap::
	setvaddress MysteryGiftScript_OldSeaMap
	lock
	faceplayer
	vgoto_if_set FLAG_RECEIVED_OLD_SEA_MAP, OldSeaMap_Obtained
	vgoto_if_set FLAG_CAUGHT_MEW, OldSeaMap_Obtained
	checkitem ITEM_OLD_SEA_MAP
	vgoto_if_eq VAR_RESULT, TRUE, OldSeaMap_Obtained
	vmessage sText_MysteryGiftOldSeaMapForYou
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_OLD_SEA_MAP
	vgoto_if_eq VAR_RESULT, FALSE, OldSeaMap_NoBagSpace
	giveitem ITEM_OLD_SEA_MAP
	setflag FLAG_ENABLE_SHIP_FARAWAY_ISLAND
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	vmessage sText_MysteryGiftOldSeaMapUseAtPort
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_NoBagSpace:
	vmessage sText_MysteryGiftOldSeaMapBagFull
	waitmessage
	waitbuttonpress
	release
	end

OldSeaMap_Obtained:
	vmessage sText_MysteryGiftOldSeaMapThankYou
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftOldSeaMapForYou:
	.string "Merci d'utiliser le système\n"
	.string "Cadeau Myst.\p"
	.string "Vous devez être {PLAYER}.\n"
	.string "Il y a une Vieillecarte pour vous.$"

sText_MysteryGiftOldSeaMapUseAtPort:
	.string "Elle peut être utilisée au port de\n"
	.string "Nénucrique.\p"
	.string "Essayez-la pour voir de quoi \n"
	.string "il s'agit.$"

sText_MysteryGiftOldSeaMapThankYou:
	.string "Merci d'utiliser le système\n"
	.string "Cadeau Myst.$"

sText_MysteryGiftOldSeaMapBagFull:
	.string "Oh, je regrette, {PLAYER}. La Poche\n"
	.string "Obj. Rares du Sac est pleine.\p"
	.string "Faites de la place dans votre Sac\n"
	.string "et revenez me voir.$"
