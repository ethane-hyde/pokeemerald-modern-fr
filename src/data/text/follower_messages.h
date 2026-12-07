extern const u8 EventScript_FollowerIsShivering[];
extern const u8 EventScript_FollowerNostalgia[];
extern const u8 EventScript_FollowerHopping[];
extern const u8 EventScript_FollowerJumpOnPlayer[];
extern const u8 EventScript_FollowerCuddling[];
extern const u8 EventScript_FollowerShiverCuddling[];
extern const u8 EventScript_FollowerGetCloser[];
extern const u8 EventScript_FollowerPokingPlayer[];
extern const u8 EventScript_FollowerLookAround[];
extern const u8 EventScript_FollowerLookAway[];
extern const u8 EventScript_FollowerLookAwayBark[];
extern const u8 EventScript_FollowerLookAwayPoke[];
extern const u8 EventScript_FollowerPokeGround[];
extern const u8 EventScript_FollowerStartled[];
extern const u8 EventScript_FollowerFastHopping[];
extern const u8 EventScript_FollowerDizzy[];
extern const u8 EventScript_FollowerLookAroundScared[];
extern const u8 EventScript_FollowerDance[];
extern const u8 EventScript_FollowerLookUp[];

// 'Generic', unconditional happy messages
static const u8 sHappyMsg00[] = _("{STR_VAR_1} vous donne des petits\ncoups sur le ventre.");
static const u8 sHappyMsg01[] = _("{STR_VAR_1} est content, mais timide.");
static const u8 sHappyMsg02[] = _("{STR_VAR_1} vous suit joyeusement.");
static const u8 sHappyMsg03[] = _("{STR_VAR_1} est très calme.");
static const u8 sHappyMsg04[] = _("{STR_VAR_1} a l'air ravi de marcher\navec vous!");
static const u8 sHappyMsg05[] = _("{STR_VAR_1} respire la santé.");
static const u8 sHappyMsg06[] = _("{STR_VAR_1} a l'air très heureux.");
static const u8 sHappyMsg07[] = _("{STR_VAR_1} redouble d'efforts.");
static const u8 sHappyMsg08[] = _("{STR_VAR_1} hume les odeurs qui\nflottent dans l'air.");
static const u8 sHappyMsg09[] = _("{STR_VAR_1} saute de joie!");
static const u8 sHappyMsg10[] = _("{STR_VAR_1} est toujours en pleine\nforme!");
static const u8 sHappyMsg11[] = _("Votre Pokémon a senti une odeur\nde fumée.");
static const u8 sHappyMsg12[] = _("{STR_VAR_1} vous tapote le ventre.");
static const u8 sHappyMsg13[] = _("Votre Pokémon s'étire et se\ndétend.");
static const u8 sHappyMsg14[] = _("{STR_VAR_1} a l'air de vouloir\nouvrir la marche!");
static const u8 sHappyMsg15[] = _("{STR_VAR_1} fait de son mieux pour\nvous suivre.");
static const u8 sHappyMsg16[] = _("{STR_VAR_1} se blottit joyeusement\ncontre vous!");
static const u8 sHappyMsg17[] = _("{STR_VAR_1} déborde de vie!");
static const u8 sHappyMsg18[] = _("{STR_VAR_1} a l'air très heureux!");
static const u8 sHappyMsg19[] = _("{STR_VAR_1} est si heureux qu'il ne\ntient pas en place!");
static const u8 sHappyMsg20[] = _("{STR_VAR_1} hoche lentement la tête.");
static const u8 sHappyMsg21[] = _("{STR_VAR_1} est plein d'entrain!");
static const u8 sHappyMsg22[] = _("{STR_VAR_1} se promène en écoutant\nles différents bruits alentour.");
static const u8 sHappyMsg23[] = _("{STR_VAR_1} a l'air très intéressé.");
static const u8 sHappyMsg24[] = _("{STR_VAR_1} se force tant bien que\nmal à continuer.");
static const u8 sHappyMsg25[] = _("{STR_VAR_1} vous lance un regard\nradieux!");
static const u8 sHappyMsg26[] = _("{STR_VAR_1} vous regarde d'un air\njoyeux et vous sourit.");
static const u8 sHappyMsg27[] = _("Votre Pokémon sent le parfum des\nfleurs.");
static const u8 sHappyMsg28[] = _("{STR_VAR_1} a l'air très content de\nvous voir!");
static const u8 sHappyMsg29[] = _("{STR_VAR_1} se tourne vers vous et\nsourit de toutes ses dents.");
static const u8 sHappyMsg30[] = _("{STR_VAR_1} vient se blottir contre\nvous, tout content!");
// Conditional messages begin here, index 31
static const u8 sHappyMsg31[] = _("Votre Pokémon semble ravi de ce\nbeau temps.");
static const u8 sHappyMsg32[] = _("{STR_VAR_1} est très calme et sûr\nde lui!");

const struct FollowerMsgInfo gFollowerHappyMessages[] = {
    {sHappyMsg00, EventScript_FollowerPokingPlayer},
    {sHappyMsg01}, {sHappyMsg02}, {sHappyMsg03}, {sHappyMsg04}, {sHappyMsg05}, {sHappyMsg06}, {sHappyMsg07},
    {sHappyMsg08, EventScript_FollowerLookAround},
    {sHappyMsg09, EventScript_FollowerHopping},
    {sHappyMsg10}, {sHappyMsg11},
    {sHappyMsg12, EventScript_FollowerPokingPlayer},
    {sHappyMsg13, EventScript_FollowerLookAround},
    {sHappyMsg14}, {sHappyMsg15},
    {sHappyMsg16, EventScript_FollowerCuddling},
    {sHappyMsg17}, {sHappyMsg18},
    {sHappyMsg19, EventScript_FollowerFastHopping},
    {sHappyMsg20}, {sHappyMsg21}, {sHappyMsg22}, {sHappyMsg23}, {sHappyMsg24}, {sHappyMsg25}, {sHappyMsg26}, {sHappyMsg27}, {sHappyMsg28}, {sHappyMsg29},
    {sHappyMsg30, EventScript_FollowerCuddling},
    {sHappyMsg31}, {sHappyMsg32},
};

// Unconditional neutral messages
static const u8 sNeutralMsg00[] = _("{STR_VAR_1} tapote le sol sans\nrelâche.");
static const u8 sNeutralMsg01[] = _("{STR_VAR_1} monte la garde.");
static const u8 sNeutralMsg02[] = _("{STR_VAR_1} fixe patiemment le\nvide.");
static const u8 sNeutralMsg03[] = _("{STR_VAR_1} vagabonde alentour.");
static const u8 sNeutralMsg04[] = _("Votre Pokémon bâille bruyamment!");
static const u8 sNeutralMsg05[] = _("Votre Pokémon regarde nerveusement\nautour de lui.");
static const u8 sNeutralMsg06[] = _("{STR_VAR_1} regarde par ici en\nsouriant.");
static const u8 sNeutralMsg07[] = _("{STR_VAR_1} regarde partout avec\nagitation.");
static const u8 sNeutralMsg08[] = _("{STR_VAR_1} pousse un cri de guerre.");
static const u8 sNeutralMsg09[] = _("{STR_VAR_1} exécute une danse\nmagnifique!");
static const u8 sNeutralMsg10[] = _("{STR_VAR_1} est très motivé.");
static const u8 sNeutralMsg11[] = _("{STR_VAR_1} fixe attentivement\nl'horizon.");
static const u8 sNeutralMsg12[] = _("{STR_VAR_1} fait le guet!");
static const u8 sNeutralMsg13[] = _("{STR_VAR_1} regarde au loin et se\nmet à aboyer!");

const struct FollowerMsgInfo gFollowerNeutralMessages[] = {
    {sNeutralMsg00, EventScript_FollowerPokeGround},
    {sNeutralMsg01},
    {sNeutralMsg02, EventScript_FollowerLookAway},
    {sNeutralMsg03, EventScript_FollowerLookAround},
    {sNeutralMsg04},
    {sNeutralMsg05, EventScript_FollowerLookAround},
    {sNeutralMsg06}, {sNeutralMsg07}, {sNeutralMsg08},
    {sNeutralMsg09, EventScript_FollowerDance},
    {sNeutralMsg10},
    {sNeutralMsg11, EventScript_FollowerLookAway},
    {sNeutralMsg12},
    {sNeutralMsg13, EventScript_FollowerLookAwayBark},
};

// Unconditional sad messages
static const u8 sSadMsg00[] = _("{STR_VAR_1} a la tête qui tourne.");
static const u8 sSadMsg01[] = _("{STR_VAR_1} vous marche sur les\npieds!");
static const u8 sSadMsg02[] = _("{STR_VAR_1} semble un peu fatigué.");
// Conditional messages begin, index 3
static const u8 sSadMsg03[] = _("{STR_VAR_1} n'est pas content.");
static const u8 sSadMsg04[] = _("{STR_VAR_1} va tomber!\n");
static const u8 sSadMsg05[] = _("{STR_VAR_1} semble sur le point de\ns'effondrer!");
static const u8 sSadMsg06[] = _("{STR_VAR_1} fait de gros efforts\npour vous suivre…");
static const u8 sSadMsg07[] = _("{STR_VAR_1} est nerveux.");

const struct FollowerMsgInfo gFollowerSadMessages[] = {
    {sSadMsg00, EventScript_FollowerDizzy},
    {sSadMsg01}, {sSadMsg02},
    {sSadMsg03}, {sSadMsg04}, {sSadMsg05}, {sSadMsg06}, {sSadMsg07},
};

// Unconditional upset messages
static const u8 sUpsetMsg00[] = _("{STR_VAR_1} semble mécontent…");
static const u8 sUpsetMsg01[] = _("{STR_VAR_1} fait la tête.");
static const u8 sUpsetMsg02[] = _("…Votre Pokémon semble avoir un peu\nfroid.");
// Conditional messages, index 3
static const u8 sUpsetMsg03[] = _("{STR_VAR_1} s'abrite de la pluie\ndans les hautes herbes.");

const struct FollowerMsgInfo gFollowerUpsetMessages[] = {
    {sUpsetMsg00}, {sUpsetMsg01},
    {sUpsetMsg02, EventScript_FollowerIsShivering},
    {sUpsetMsg03},
};

// Unconditional angry messages
static const u8 sAngryMsg00[] = _("{STR_VAR_1} pousse un rugissement!");
static const u8 sAngryMsg01[] = _("{STR_VAR_1} prend un air\nfâché!");
static const u8 sAngryMsg02[] = _("{STR_VAR_1} semble en colère pour\nune raison inconnue.");
static const u8 sAngryMsg03[] = _("Votre Pokémon se détourne avec un\nair de défi.");
static const u8 sAngryMsg04[] = _("{STR_VAR_1} pousse un cri.");

const struct FollowerMsgInfo gFollowerAngryMessages[] = {
    {sAngryMsg00}, {sAngryMsg01}, {sAngryMsg02},
    {sAngryMsg03, EventScript_FollowerLookAway},
    {sAngryMsg04},
};

// Unconditional pensive messages
static const u8 sPensiveMsg00[] = _("{STR_VAR_1} fixe le sol sans\nbroncher.");
static const u8 sPensiveMsg01[] = _("{STR_VAR_1} inspecte les environs.");
static const u8 sPensiveMsg02[] = _("{STR_VAR_1} scrute le sol.");
static const u8 sPensiveMsg03[] = _("{STR_VAR_1} lutte tant bien que mal\ncontre le sommeil…");
static const u8 sPensiveMsg04[] = _("{STR_VAR_1} semble errer sans\nbut.");
static const u8 sPensiveMsg05[] = _("{STR_VAR_1} regarde autour de lui\nd'un air distrait.");
static const u8 sPensiveMsg06[] = _("{STR_VAR_1} bâille très bruyamment!");
static const u8 sPensiveMsg07[] = _("{STR_VAR_1} se détend tranquillement.");
static const u8 sPensiveMsg08[] = _("{STR_VAR_1} fixe votre visage sans\nciller.");
static const u8 sPensiveMsg09[] = _("{STR_VAR_1} vous dévisage\nattentivement.");
static const u8 sPensiveMsg10[] = _("{STR_VAR_1} concentre toute son\nattention sur vous.");
static const u8 sPensiveMsg11[] = _("{STR_VAR_1} contemple les\nprofondeurs.");
static const u8 sPensiveMsg12[] = _("{STR_VAR_1} renifle le sol.");
static const u8 sPensiveMsg13[] = _("Votre Pokémon fixe intensément le\nvide.");
static const u8 sPensiveMsg14[] = _("{STR_VAR_1} se concentre, le regard\nperçant!");
static const u8 sPensiveMsg15[] = _("{STR_VAR_1} se concentre.");
static const u8 sPensiveMsg16[] = _("{STR_VAR_1} se tourne vers vous et\nhoche la tête.");
static const u8 sPensiveMsg17[] = _("{STR_VAR_1} semble un peu nerveux…");
static const u8 sPensiveMsg18[] = _("{STR_VAR_1} regarde vos empreintes\nde pas.");
static const u8 sPensiveMsg19[] = _("{STR_VAR_1} vous regarde droit dans\nles yeux.");

const struct FollowerMsgInfo gFollowerPensiveMessages[] = {
    {sPensiveMsg00},
    {sPensiveMsg01, EventScript_FollowerLookAround},
    {sPensiveMsg02}, {sPensiveMsg03}, {sPensiveMsg04},
    {sPensiveMsg05, EventScript_FollowerLookAround},
    {sPensiveMsg06}, {sPensiveMsg07}, {sPensiveMsg08}, {sPensiveMsg09}, {sPensiveMsg10},
    {sPensiveMsg11, EventScript_FollowerLookAway},
    {sPensiveMsg12, EventScript_FollowerPokeGround},
    {sPensiveMsg13, EventScript_FollowerLookAway},
    {sPensiveMsg14}, {sPensiveMsg15}, {sPensiveMsg16}, {sPensiveMsg17}, {sPensiveMsg18}, {sPensiveMsg19},
};

// All 'love' messages are unconditional
static const u8 sLoveMsg00[] = _("{STR_VAR_1} se rapproche soudain\nde vous!");
static const u8 sLoveMsg01[] = _("{STR_VAR_1} a les joues qui\nrosissent!");
static const u8 sLoveMsg02[] = _("Oh! {STR_VAR_1} vous fait soudain\nun câlin!");
static const u8 sLoveMsg03[] = _("Oh! {STR_VAR_1} a soudain envie\nde jouer!");
static const u8 sLoveMsg04[] = _("{STR_VAR_1} se frotte contre vos\njambes!");
static const u8 sLoveMsg05[] = _("{STR_VAR_1} rougit.");
static const u8 sLoveMsg06[] = _("Ah! {STR_VAR_1} se blottit contre\nvous!");
static const u8 sLoveMsg07[] = _("{STR_VAR_1} vous regarde avec\nadoration!");
static const u8 sLoveMsg08[] = _("{STR_VAR_1} s'approche de vous.");
static const u8 sLoveMsg09[] = _("{STR_VAR_1} reste tout près de\nvos pieds.");

const struct FollowerMsgInfo gFollowerLoveMessages[] = {
    {sLoveMsg00, EventScript_FollowerGetCloser},
    {sLoveMsg01},
    {sLoveMsg02, EventScript_FollowerCuddling},
    {sLoveMsg03},
    {sLoveMsg04, EventScript_FollowerCuddling},
    {sLoveMsg05},
    {sLoveMsg06, EventScript_FollowerCuddling},
    {sLoveMsg07},
    {sLoveMsg08, EventScript_FollowerGetCloser},
    {sLoveMsg09},
};

// Unconditional surprised messages
static const u8 sSurpriseMsg00[] = _("{STR_VAR_1} manque de perdre\nl'équilibre!");
static const u8 sSurpriseMsg01[] = _("{STR_VAR_1} vous est rentré dedans!");
static const u8 sSurpriseMsg02[] = _("{STR_VAR_1} ne semble pas encore\nhabitué à son nom.");
static const u8 sSurpriseMsg03[] = _("{STR_VAR_1} scrute le sol.");
static const u8 sSurpriseMsg04[] = _("Votre Pokémon trébuche et manque\nde tomber!");
static const u8 sSurpriseMsg05[] = _("{STR_VAR_1} sent quelque chose et\nse met à hurler!");
static const u8 sSurpriseMsg06[] = _("{STR_VAR_1} semble revigoré!");
static const u8 sSurpriseMsg07[] = _("{STR_VAR_1} se retourne soudain et\nse met à aboyer!");
static const u8 sSurpriseMsg08[] = _("{STR_VAR_1} se retourne soudain!");
static const u8 sSurpriseMsg09[] = _("Votre Pokémon est surpris que vous\nlui parliez tout à coup!");
static const u8 sSurpriseMsg10[] = _("Snif snif, ça sent vraiment très\nbon par ici!");
static const u8 sSurpriseMsg11[] = _("{STR_VAR_1} se sent revigoré.");
static const u8 sSurpriseMsg12[] = _("{STR_VAR_1} vacille et semble sur\nle point de tomber.");
static const u8 sSurpriseMsg13[] = _("{STR_VAR_1} manque de perdre\nl'équilibre.");
static const u8 sSurpriseMsg14[] = _("{STR_VAR_1} avance avec\nprécaution.");
static const u8 sSurpriseMsg15[] = _("{STR_VAR_1} est tendu et sur les\nnerfs.");
static const u8 sSurpriseMsg16[] = _("{STR_VAR_1} a senti quelque chose\nd'étrange et sursaute!");
static const u8 sSurpriseMsg17[] = _("{STR_VAR_1} a peur et se blottit\ncontre vous!");
static const u8 sSurpriseMsg18[] = _("{STR_VAR_1} ressent une présence\ninhabituelle…");
static const u8 sSurpriseMsg19[] = _("{STR_VAR_1} est tendu et sur les\nnerfs.");
// Conditional messages, index 20
static const u8 sSurpriseMsg20[] = _("{STR_VAR_1} semble très surpris\nqu'il pleuve!");

const struct FollowerMsgInfo gFollowerSurpriseMessages[] = {
    {sSurpriseMsg00},
    {sSurpriseMsg01, EventScript_FollowerPokingPlayer},
    {sSurpriseMsg02}, {sSurpriseMsg03}, {sSurpriseMsg04}, {sSurpriseMsg05}, {sSurpriseMsg06},
    {sSurpriseMsg07, EventScript_FollowerLookAwayBark},
    {sSurpriseMsg08, EventScript_FollowerLookAway},
    {sSurpriseMsg09},
    {sSurpriseMsg10, EventScript_FollowerLookAround},
    {sSurpriseMsg11}, {sSurpriseMsg12}, {sSurpriseMsg13}, {sSurpriseMsg14}, {sSurpriseMsg15}, {sSurpriseMsg16},
    {sSurpriseMsg17, EventScript_FollowerCuddling},
    {sSurpriseMsg18},
    {sSurpriseMsg19, EventScript_FollowerLookAround},
    {sSurpriseMsg20},
};

// Unconditional curious messages
static const u8 sCuriousMsg00[] = _("Votre Pokémon cherche quelque chose\nen regardant partout.");
static const u8 sCuriousMsg01[] = _("Votre Pokémon ne regardait pas où il\nallait et vous est rentré dedans!");
static const u8 sCuriousMsg02[] = _("Snif, snif! Il y a quelque chose\npar ici?");
static const u8 sCuriousMsg03[] = _("{STR_VAR_1} s'amuse à faire rouler\nun caillou.");
static const u8 sCuriousMsg04[] = _("{STR_VAR_1} erre alentour à la\nrecherche de quelque chose.");
static const u8 sCuriousMsg05[] = _("{STR_VAR_1} vous renifle.");
static const u8 sCuriousMsg06[] = _("{STR_VAR_1} semble un peu\nhésitant…");

const struct FollowerMsgInfo gFollowerCuriousMessages[] = {
    {sCuriousMsg00, EventScript_FollowerLookAround},
    {sCuriousMsg01, EventScript_FollowerPokingPlayer},
    {sCuriousMsg02}, {sCuriousMsg03},
    {sCuriousMsg04, EventScript_FollowerLookAround},
    {sCuriousMsg05}, {sCuriousMsg06},
};

// Unconditional music messages
static const u8 sMusicMsg00[] = _("{STR_VAR_1} fait étalage de son\nagilité!");
static const u8 sMusicMsg01[] = _("{STR_VAR_1} gambade joyeusement!");
static const u8 sMusicMsg02[] = _("Oh! {STR_VAR_1} se met soudain à\ndanser de joie!");
static const u8 sMusicMsg03[] = _("{STR_VAR_1} vous suit d'un pas\nrégulier!");
static const u8 sMusicMsg04[] = _("{STR_VAR_1} a l'air de vouloir\njouer avec vous.");
static const u8 sMusicMsg05[] = _("{STR_VAR_1} sautille joyeusement.");
static const u8 sMusicMsg06[] = _("{STR_VAR_1} chante et fredonne.");
static const u8 sMusicMsg07[] = _("{STR_VAR_1} vous mordille les pieds!");
static const u8 sMusicMsg08[] = _("{STR_VAR_1} se retourne et vous\nregarde.");
static const u8 sMusicMsg09[] = _("{STR_VAR_1} se démène pour montrer\nsa grande puissance!");
static const u8 sMusicMsg10[] = _("Oh! {STR_VAR_1} danse soudain de\njoie!");
static const u8 sMusicMsg11[] = _("{STR_VAR_1} est d'humeur joyeuse!");
static const u8 sMusicMsg12[] = _("{STR_VAR_1} sautille partout,\ninsouciant!");
static const u8 sMusicMsg13[] = _("Votre Pokémon semble sentir une\nodeur familière et nostalgique…");
// Conditional music messages, index 14
static const u8 sMusicMsg14[] = _("{STR_VAR_1} est ravi qu'il pleuve.");

const struct FollowerMsgInfo gFollowerMusicMessages[] = {
    {sMusicMsg00, EventScript_FollowerLookAround},
    {sMusicMsg01},
    {sMusicMsg02, EventScript_FollowerDance},
    {sMusicMsg03},
    {sMusicMsg04, EventScript_FollowerHopping},
    {sMusicMsg05, EventScript_FollowerHopping},
    {sMusicMsg06}, {sMusicMsg07}, {sMusicMsg08}, {sMusicMsg09},
    {sMusicMsg10, EventScript_FollowerDance},
    {sMusicMsg11},
    {sMusicMsg12, EventScript_FollowerHopping},
    {sMusicMsg13, EventScript_FollowerNostalgia},
    {sMusicMsg14}
};


static const u8 sPoisonedMsg00[] = _("{STR_VAR_1} frissonne sous l'effet\ndu poison.");

const struct FollowerMsgInfo gFollowerPoisonedMessages[] = {
    {sPoisonedMsg00, EventScript_FollowerIsShivering},
};
