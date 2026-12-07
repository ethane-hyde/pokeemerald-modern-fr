#include "global.h"
#include "data.h"
#include "event_scripts.h"
#include "follower_helper.h"
#include "overworld.h"
#include "constants/battle.h"
#include "constants/metatile_behaviors.h"
#include "constants/pokemon.h"
#include "constants/region_map_sections.h"
#include "constants/songs.h"
#include "constants/weather.h"

#define TYPE_NOT_TYPE1 NUMBER_OF_MON_TYPES

// difficult conditional messages follow
static const u8 sCondMsg00[] = _("{STR_VAR_1} danse joyeusement.");
static const u8 sCondMsg01[] = _("{STR_VAR_1} danse avec grâce.");
static const u8* const sCelebiTexts[] = {sCondMsg00, sCondMsg01, NULL};
static const u8 sCondMsg02[] = _("{STR_VAR_1} crache du feu en\ncriant.");
static const u8 sCondMsg03[] = _("{STR_VAR_1} produit de grandes\nflammes!");
static const u8 sCondMsg04[] = _("{STR_VAR_1} crache du feu!");
static const u8 sCondMsg05[] = _("{STR_VAR_1} souffle des flammes avec\nvigueur!");
static const u8* const sFireTexts[] = {sCondMsg02, sCondMsg03, sCondMsg04, sCondMsg05, NULL};
static const u8 sCondMsg06[] = _("{STR_VAR_1} regarde fixement la\nLigue Pokémon.");
static const u8 sCondMsg07[] = _("Votre Pokémon fixe intensément le\nsommet de la montagne.");
static const u8 sCondMsg08[] = _("Snif snif, ça sent bon!");
static const u8 sCondMsg09[] = _("Votre Pokémon parcourt nerveusement\nles étagères du regard.");
static const u8 sCondMsg10[] = _("{STR_VAR_1} fixe attentivement les\nétagères.");
static const u8* const sShopTexts[] = {sCondMsg09, sCondMsg10, NULL};
static const u8 sCondMsg11[] = _("{STR_VAR_1} se concentre, le regard\nperçant!");
static const u8 sCondMsg12[] = _("{STR_VAR_1} semble très intéressé\npar les vélos.");
static const u8 sCondMsg13[] = _("{STR_VAR_1} a l'air de vouloir\ntoucher les machines!");
static const u8 sCondMsg14[] = _("{STR_VAR_1} se balance au rythme\ndu bateau!");
static const u8 sCondMsg15[] = _("{STR_VAR_1} danse au gré du roulis\ndu navire.");
static const u8 sCondMsg16[] = _("{STR_VAR_1} ne veut pas encore\ndescendre du bateau!");
static const u8* const sBoatTexts[] = {sCondMsg14, sCondMsg15, sCondMsg16, NULL};
static const u8 sCondMsg17[] = _("{STR_VAR_1} écoute le bruit des\nmachines.");
static const u8* const sMachineTexts[] = {sCondMsg13, sCondMsg17, NULL};
static const u8 sCondMsg18[] = _("Ouah! Votre Pokémon a soudain fait\ngicler de l'eau!");
static const u8 sCondMsg19[] = _("Votre Pokémon fait voler du sable\ndans les airs!");
static const u8 sCondMsg20[] = _("{STR_VAR_1} s'amuse à arracher des\nbrins d'herbe.");
static const u8 sCondMsg21[] = _("Votre Pokémon regarde joyeusement\nvos empreintes de pas!");
static const u8 sCondMsg22[] = _("{STR_VAR_1} est nerveux et se sent\nun peu à l'étroit.");
static const u8 sCondMsg23[] = _("{STR_VAR_1} se méfie de cet espace\nconfiné!");
static const u8* const sElevatorTexts[] = {sCondMsg22, sCondMsg23, NULL};
static const u8 sCondMsg24[] = _("Un vent glacial souffle soudain!");
static const u8 sCondMsg25[] = _("Votre Pokémon a failli glisser et\ntomber!");
static const u8 sCondMsg26[] = _("Votre Pokémon semble surpris en\ntouchant la glace.");
static const u8* const sColdTexts[] = {sCondMsg24, sCondMsg25, sCondMsg26, NULL};
static const u8 sCondMsg27[] = _("Votre Pokémon a un pétale de fleur\nsur le visage!");
static const u8 sCondMsg28[] = _("{STR_VAR_1} grogne doucement.");
static const u8 sCondMsg29[] = _("{STR_VAR_1} tremble de peur.");
static const u8 sCondMsg30[] = _("{STR_VAR_1} semble triste…");
static const u8* const sFearTexts[] = {sCondMsg29, sCondMsg30, NULL};
static const u8 sCondMsg31[] = _("{STR_VAR_1} s'abrite de la pluie\ndans les hautes herbes.");
static const u8 sCondMsg32[] = _("{STR_VAR_1} semble avoir très froid.");
static const u8 sCondMsg33[] = _("{STR_VAR_1} contemple la mer.");
static const u8 sCondMsg34[] = _("Votre Pokémon fixe intensément la\nmer!");
static const u8 sCondMsg35[] = _("{STR_VAR_1} regarde la mer\ndéchaînée.");
static const u8* const sSeaTexts[] = {sCondMsg33, sCondMsg34, sCondMsg35, NULL};
static const u8 sCondMsg36[] = _("{STR_VAR_1} écoute le bruit de la\ncascade.");
static const u8 sCondMsg37[] = _("{STR_VAR_1} a l'air ravi qu'il\npleuve!");
static const u8 sCondMsg38[] = _("{STR_VAR_1} contemple son reflet\ndans l'eau.");
static const u8 sCondMsg39[] = _("{STR_VAR_1} semble se détendre en\nécoutant le bruissement des feuilles…");
static const u8 sCondMsg40[] = _("{STR_VAR_1} ronge la glace.");
static const u8 sCondMsg41[] = _("{STR_VAR_1} touche la glace.");
static const u8* const sIceTexts[] = {sCondMsg26, sCondMsg40, sCondMsg41, NULL};
static const u8 sCondMsg42[] = _("{STR_VAR_1} semble souffrir de sa\nbrûlure!");
static const u8 sCondMsg43[] = _("{STR_VAR_1} est content d'être\ndehors!");
static const u8 sCondMsg44[] = _("{STR_VAR_1} lève les yeux vers le\nciel.");
static const u8* const sDayTexts[] = {sCondMsg43, sCondMsg44, NULL};
static const u8 sCondMsg45[] = _("Votre Pokémon contemple le ciel\nnocturne, fasciné!");
static const u8 sCondMsg46[] = _("Votre Pokémon admire joyeusement le\nmagnifique ciel étoilé!");
static const u8* const sNightTexts[] = {sCondMsg45, sCondMsg46, NULL};
static const u8 sCondMsg50[] = _("{STR_VAR_1} est perturbé par cette\nmétéo anormale!");

// See the struct definition in follower_helper.h for more info
const struct FollowerMsgInfoExtended gFollowerConditionalMessages[COND_MSG_COUNT] = {
    [COND_MSG_CELEBI] =
    {
    .text = (u8*)sCelebiTexts,
    .textSpread = 1,
    .script = EventScript_FollowerDance,
    .emotion = FOLLOWER_EMOTION_NEUTRAL,
    .conditions = {MATCH_SPECIES(SPECIES_CELEBI)},
    },
    [COND_MSG_FIRE] =
    {
    .text = (u8*)sFireTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_NEUTRAL,
    .conditions = {MATCH_TYPES(TYPE_FIRE, TYPE_FIRE)},
    },
    [COND_MSG_EVER_GRANDE] =
    {
    .text = sCondMsg06,
    .script = EventScript_FollowerFaceUp,
    .emotion = FOLLOWER_EMOTION_HAPPY,
    .conditions = {MATCH_MAP(EVER_GRANDE_CITY)},
    },
    [COND_MSG_ROUTE_112] =
    {
    .text = sCondMsg07,
    .emotion = FOLLOWER_EMOTION_HAPPY,
    .conditions = {MATCH_MAP(ROUTE112)},
    },
    [COND_MSG_DAY_CARE] =
    {
    .text = sCondMsg08,
    .script = EventScript_FollowerNostalgia,
    .emotion = FOLLOWER_EMOTION_NEUTRAL,
    .conditions = {MATCH_MAP(ROUTE117_POKEMON_DAY_CARE)},
    },
    [COND_MSG_MART] =
    {
    .text = (u8*)sShopTexts,
    .textSpread = 1,
    .script = EventScript_FollowerLookAround,
    .emotion = FOLLOWER_EMOTION_NEUTRAL,
    .conditions = {MATCH_MUSIC(MUS_POKE_MART)},
    },
    [COND_MSG_VICTORY_ROAD] =
    {
    .text = sCondMsg11,
    .emotion = FOLLOWER_EMOTION_PENSIVE,
    .conditions = {MATCH_MUSIC(MUS_VICTORY_ROAD)},
    },
    [COND_MSG_BIKE_SHOP] =
    {
    .text = sCondMsg12,
    .emotion = FOLLOWER_EMOTION_PENSIVE,
    .conditions = {MATCH_MAP(MAUVILLE_CITY_BIKE_SHOP)},
    },
    [COND_MSG_MACHINES] =
    {
    .text = (u8*)sMachineTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .orFlag = 1, // match any of these maps
    .conditions = {
        MATCH_MAP(NEW_MAUVILLE_INSIDE),
        MATCH_MAP(SLATEPORT_CITY_STERNS_SHIPYARD_1F),
        MATCH_MAP(SLATEPORT_CITY_STERNS_SHIPYARD_2F),
    }
    },
    [COND_MSG_SAILING] =
    {
    .text = (u8*)sBoatTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .script = EventScript_FollowerLookAround,
    .conditions = {MATCH_MUSIC(MUS_SAILING)},
    },
    [COND_MSG_PUDDLE] =
    {
    .text = sCondMsg18,
    .script = EventScript_FollowerHopping,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_ON_MB(MB_SHALLOW_WATER, MB_PUDDLE)},
    },
    [COND_MSG_SAND] =
    {
    .text = sCondMsg19,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_ON_MB(MB_SAND, MB_DEEP_SAND)},
    },
    [COND_MSG_GRASS] =
    {
    .text = sCondMsg20,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_ON_MB(MB_TALL_GRASS, MB_LONG_GRASS)},
    },
    [COND_MSG_FOOTPRINTS] =
    {
    .text = sCondMsg21,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_ON_MB(MB_SAND, MB_FOOTPRINTS)},
    },
    [COND_MSG_ELEVATOR] =
    {
    .text = (u8*)sElevatorTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_SURPRISE,
    .conditions = {MATCH_MAP(LILYCOVE_CITY_DEPARTMENT_STORE_ELEVATOR)},
    },
    [COND_MSG_ICE_ROOM] =
    {
    .text = (u8*)sColdTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_SURPRISE,
    .conditions = {MATCH_MAP(SHOAL_CAVE_LOW_TIDE_ICE_ROOM)},
    },
    [COND_MSG_ROUTE_117] =
    {
    .text = sCondMsg27,
    .emotion = FOLLOWER_EMOTION_SURPRISE,
    .conditions = {MATCH_MAP(ROUTE117)},
    },
    [COND_MSG_DRAGON_GROWL] =
    {
    .text = sCondMsg28,
    .emotion = FOLLOWER_EMOTION_UPSET,
    .conditions = {
        MATCH_TYPES(TYPE_DRAGON, TYPE_DRAGON),
        MATCH_MAPSEC(MAPSEC_SKY_PILLAR),
    }
    },
    [COND_MSG_FEAR] =
    {
    .text = (u8*)sFearTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_UPSET,
    .conditions = {
        MATCH_NOT_TYPES(TYPE_GHOST, TYPE_GHOST),
        MATCH_MAPSEC(MAPSEC_MT_PYRE),
        MATCH_MUSIC(MUS_MT_PYRE),
    }
    },
    [COND_MSG_FIRE_RAIN] =
    {
    .text = sCondMsg31,
    .emotion = FOLLOWER_EMOTION_UPSET,
    .conditions = {
        MATCH_TYPES(TYPE_FIRE, TYPE_FIRE),
        MATCH_WEATHER(WEATHER_RAIN, WEATHER_RAIN_THUNDERSTORM),
    }
    },
    [COND_MSG_FROZEN] =
    {
    .text = sCondMsg32,
    .emotion = FOLLOWER_EMOTION_UPSET,
    .conditions = {
        MATCH_STATUS(STATUS1_FREEZE),
    }
    },
    [COND_MSG_SEASIDE] =
    {
    .text = (u8*)sSeaTexts,
    .textSpread = 1,
    .script = EventScript_FollowerFaceResult,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_NEAR_MB(MB_OCEAN_WATER, 5)},
    },
    [COND_MSG_WATERFALL] =
    {
    .text = sCondMsg36,
    .script = EventScript_FollowerFaceResult,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_NEAR_MB(MB_WATERFALL, 5)},
    },
    [COND_MSG_RAIN] =
    {
    .text = sCondMsg37,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {
        MATCH_NOT_TYPES(TYPE_FIRE, TYPE_FIRE),
        MATCH_WEATHER(WEATHER_RAIN, WEATHER_RAIN_THUNDERSTORM)
    }
    },
    [COND_MSG_REFLECTION] =
    {
    .text = sCondMsg38,
    .script = EventScript_FollowerFaceResult,
    .emotion = FOLLOWER_EMOTION_PENSIVE,
    .conditions = {MATCH_NEAR_MB(MB_POND_WATER, 1)},
    },
    [COND_MSG_LEAVES] =
    {
    .text = sCondMsg39,
    .emotion = FOLLOWER_EMOTION_PENSIVE,
    .conditions = {MATCH_MAPSEC(MAPSEC_PETALBURG_WOODS)},
    },
    [COND_MSG_ICE] =
    {
    .text = (u8*)sIceTexts,
    .textSpread = 1,
    .script = EventScript_FollowerFaceResult,
    .emotion = FOLLOWER_EMOTION_PENSIVE,
    .conditions = {MATCH_NEAR_MB(MB_ICE, 1)},
    },
    [COND_MSG_BURN] =
    {
    .text = sCondMsg42,
    .emotion = FOLLOWER_EMOTION_SAD,
    .conditions = {MATCH_STATUS(STATUS1_BURN)},
    },
    [COND_MSG_DAY] =
    {
    .text = (u8*)sDayTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_TIME_OF_DAY(TIME_OF_DAY_DAY)},
    },
    [COND_MSG_NIGHT] =
    {
    .text = (u8*)sNightTexts,
    .textSpread = 1,
    .emotion = FOLLOWER_EMOTION_MUSIC,
    .conditions = {MATCH_TIME_OF_DAY(TIME_OF_DAY_NIGHT)},
    },
    [COND_MSG_ABNORMAL_WEATHER] =
    {
    .text = sCondMsg50,
    .emotion = FOLLOWER_EMOTION_SURPRISE,
    .conditions = {
        MATCH_MUSIC(MUS_ABNORMAL_WEATHER),
        MATCH_NOT_SPECIES(SPECIES_KYOGRE),
        MATCH_NOT_SPECIES(SPECIES_GROUDON),
        MATCH_NOT_SPECIES(SPECIES_RAYQUAZA),
    }
    },
};

// Pool of "unconditional" follower messages
const struct FollowerMessagePool gFollowerBasicMessages[FOLLOWER_EMOTION_LENGTH] = {
    [FOLLOWER_EMOTION_HAPPY] = {gFollowerHappyMessages, EventScript_FollowerGeneric, N_FOLLOWER_HAPPY_MESSAGES},
    [FOLLOWER_EMOTION_NEUTRAL] = {gFollowerNeutralMessages, EventScript_FollowerGeneric, N_FOLLOWER_NEUTRAL_MESSAGES},
    [FOLLOWER_EMOTION_SAD] = {gFollowerSadMessages, EventScript_FollowerGeneric, N_FOLLOWER_SAD_MESSAGES},
    [FOLLOWER_EMOTION_UPSET] = {gFollowerUpsetMessages, EventScript_FollowerGeneric, N_FOLLOWER_UPSET_MESSAGES},
    [FOLLOWER_EMOTION_ANGRY] = {gFollowerAngryMessages, EventScript_FollowerGeneric, N_FOLLOWER_ANGRY_MESSAGES},
    [FOLLOWER_EMOTION_PENSIVE] = {gFollowerPensiveMessages, EventScript_FollowerGeneric, N_FOLLOWER_PENSIVE_MESSAGES},
    [FOLLOWER_EMOTION_LOVE] = {gFollowerLoveMessages, EventScript_FollowerGeneric, N_FOLLOWER_LOVE_MESSAGES},
    [FOLLOWER_EMOTION_SURPRISE] = {gFollowerSurpriseMessages, EventScript_FollowerGeneric, N_FOLLOWER_SURPRISE_MESSAGES},
    [FOLLOWER_EMOTION_CURIOUS] = {gFollowerCuriousMessages, EventScript_FollowerGeneric, N_FOLLOWER_CURIOUS_MESSAGES},
    [FOLLOWER_EMOTION_MUSIC] = {gFollowerMusicMessages, EventScript_FollowerGeneric, N_FOLLOWER_MUSIC_MESSAGES},
    [FOLLOWER_EMOTION_POISONED] = {gFollowerPoisonedMessages, EventScript_FollowerGeneric, N_FOLLOWER_POISONED_MESSAGES},
};
