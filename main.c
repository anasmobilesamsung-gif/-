#include <genesis.h>
#include "resources.h"

/* ============================================================
 * رقية ومملكة القلم السحري - Demo 4
 * (موسيقى بأسلوب Swordigo + العوالم الـ 8 والزعماء حسب القصة)
 *
 * Controls:
 *   LEFT / RIGHT : حركة رقية
 *   B            : قفز + قفزة مزدوجة في الهواء (Double Jump)
 *   C            : ضربة السيف (Sword Slash)
 *   A            : تعويذة القلم السحري (Magic Bolt)
 *   START        : فتح / إغلاق متجر القرية (أو إعادة اللعب)
 * ============================================================ */

#define GROUND_Y          132
#define ENEMY_GROUND_Y    148
#define BOSS_GROUND_Y     132
#define PLAYER_SCREEN_X   120

#define GRAVITY           FIX16(0.42)
#define JUMP_FORCE        FIX16(-7.6)
#define DOUBLE_JUMP_FORCE FIX16(-6.8)
#define HURT_HOP_FORCE    FIX16(-4.2)
#define BOSS_JUMP_FORCE   FIX16(-7.0)

#define MAX_HP_CAP        8
#define START_MAX_HP      5
#define MAX_MP            100
#define MAGIC_COST        25
#define MAX_SWORD_LV      8
#define NUM_WORLDS        8
#define KILLS_FOR_BOSS    2
#define SHOP_ITEMS        4

/* --- معرفات المسارات الموسيقية والمؤثرات الصوتية (PSG) --- */
#define TRACK_EXPLORE     0
#define TRACK_BOSS        1
#define TRACK_SHOP        2
#define TRACK_VICTORY     3

#define SFX_NONE          0
#define SFX_SWORD         1
#define SFX_MAGIC         2
#define SFX_JUMP          3
#define SFX_HIT           4
#define SFX_HURT          5
#define SFX_BUY           6
#define SFX_BOSS_ROAR     7

/* ترددات النغمات الموسيقية بالهرتز (Hz) لمحرك موسيقى Swordigo */
#define N_REST 0
#define N_A2   110
#define N_B2   123
#define N_C3   131
#define N_D3   147
#define N_E3   165
#define N_F3   175
#define N_G3   196
#define N_A3   220
#define N_Bb3  233
#define N_B3   247
#define N_C4   262
#define N_D4   294
#define N_E4   330
#define N_F4   349
#define N_Fs4  370
#define N_G4   392
#define N_A4   440
#define N_Bb4  466
#define N_B4   494
#define N_C5   523
#define N_D5   587
#define N_E5   659
#define N_F5   698
#define N_G5   784
#define N_A5   880

/* --- لحن المغامرة الاستكشافية (بأسلوب Swordigo - سلم D Minor البطولي) --- */
static const u16 exploreLead[32] = {
    N_D4, N_REST, N_A4, N_G4, N_F4, N_E4, N_D4, N_F4,
    N_G4, N_A4,   N_Bb4,N_A4, N_G4, N_REST, N_E4, N_G4,
    N_A4, N_REST, N_D5, N_C5, N_Bb4,N_A4, N_G4, N_F4,
    N_E4, N_G4,   N_F4, N_E4, N_D4, N_REST, N_A3, N_REST
};
static const u16 exploreHarm[32] = {
    N_F3, N_A3, N_D4, N_A3, N_F3, N_A3, N_D4, N_A3,
    N_G3, N_Bb3,N_D4, N_Bb3,N_E3, N_G3, N_C4, N_G3,
    N_F3, N_A3, N_D4, N_A3, N_G3, N_Bb3,N_D4, N_Bb3,
    N_E3, N_A3, N_C4, N_A3, N_D3, N_F3, N_A3, N_F3
};
static const u16 exploreBass[32] = {
    N_D3, N_D3, N_A2, N_D3, N_D3, N_D3, N_A2, N_D3,
    N_G3, N_G3, N_D3, N_G3, N_C3, N_C3, N_G3, N_C3,
    N_F3, N_F3, N_C3, N_F3, N_G3, N_G3, N_D3, N_G3,
    N_A2, N_A2, N_E3, N_A2, N_D3, N_A2, N_D3, N_REST
};

/* --- لحن قتال الزعماء الحماسي (إيقاع أسرع ومليء بالتوتر) --- */
static const u16 bossLead[32] = {
    N_E4, N_E4, N_F4, N_E4, N_G4, N_F4, N_E4, N_D4,
    N_E4, N_B4, N_A4, N_G4, N_F4, N_E4, N_D4, N_B3,
    N_E4, N_E4, N_G4, N_A4, N_B4, N_C5, N_B4, N_A4,
    N_G4, N_F4, N_E4, N_D4, N_E4, N_REST, N_B4, N_E5
};
static const u16 bossHarm[32] = {
    N_B3, N_E4, N_B3, N_E4, N_C4, N_G4, N_C4, N_G4,
    N_B3, N_E4, N_D4, N_B3, N_A3, N_C4, N_B3, N_G3,
    N_B3, N_E4, N_B3, N_E4, N_D4, N_G4, N_D4, N_G4,
    N_C4, N_E4, N_B3, N_D4, N_E4, N_B3, N_E4, N_B3
};
static const u16 bossBass[32] = {
    N_E3, N_E3, N_B2, N_E3, N_C3, N_C3, N_G3, N_C3,
    N_E3, N_E3, N_D3, N_D3, N_C3, N_C3, N_B2, N_B2,
    N_E3, N_E3, N_B2, N_E3, N_G3, N_G3, N_D3, N_G3,
    N_C3, N_C3, N_B2, N_B2, N_E3, N_B2, N_E3, N_E3
};

/* --- لحن القرية والمتجر الهادئ --- */
static const u16 shopLead[16] = {
    N_F4, N_A4, N_C5, N_A4, N_G4, N_Bb4, N_A4, N_F4,
    N_D4, N_F4, N_A4, N_G4, N_E4, N_G4,  N_F4, N_REST
};
static const u16 shopBass[16] = {
    N_F3, N_C3, N_F3, N_C3, N_G3, N_C3, N_F3, N_C3,
    N_D3, N_A2, N_G3, N_C3, N_C3, N_G3, N_F3, N_C3
};

/* --- لحن النصر واستعادة مملكة القلم السحري --- */
static const u16 victoryLead[16] = {
    N_D4, N_Fs4, N_A4, N_D5, N_A4, N_B4, N_D5, N_E5,
    N_D5, N_B4,  N_A4, N_Fs4,N_G4, N_A4, N_D5, N_REST
};

/* --- بيانات العوالم الـ 8 والزعماء بحسب قصة «رقية ومملكة القلم السحري» --- */
typedef struct {
    const char* worldName;
    const char* bossName;
    s16         bossMaxHp;
    u8          bossSpeed;
    u8          orbCooldown;
    u16         rewardGold;
    u16         rewardXp;
    u8          tintR; /* نسبة تعديل الأحمر (4 = عادي) */
    u8          tintG; /* نسبة تعديل الأخضر (4 = عادي) */
    u8          tintB; /* نسبة تعديل الأزرق (4 = عادي) */
} WorldInfo;

static const WorldInfo worlds[NUM_WORLDS] = {
    { "W1:ENCHANTED FOREST", "INK ROOT TITAN", 24,  1, 95,  35,  60, 4, 4, 4 },
    { "W2:CRYSTAL CAVERN",   "CRYSTAL GOLEM",  34,  1, 80,  45,  75, 2, 4, 6 },
    { "W3:GOLDEN SANDS",     "SAND SCORPION",  44,  2, 75,  55,  90, 6, 5, 2 },
    { "W4:FROZEN INK LAKE",  "FROST WRAITH",   54,  2, 65,  65, 100, 3, 5, 7 },
    { "W5:ASH VOLCANO",      "ASH WYVERN",     66,  2, 60,  80, 120, 7, 3, 2 },
    { "W6:SKY SKETCH CITY",  "SKY KNIGHT",     78,  2, 55,  95, 140, 4, 5, 6 },
    { "W7:SHADOW LABYRINTH", "ERASER MAGE",    92,  2, 48, 110, 160, 4, 2, 6 },
    { "W8:MAGIC PEN CASTLE", "INK KING",      115,  2, 42, 200, 250, 6, 2, 4 }
};

/* --- متغيرات الصوت والموسيقى --- */
static u8  currentTrack = TRACK_EXPLORE;
static u8  musicStep    = 0;
static u8  musicTick    = 0;
static u8  sfxType      = SFX_NONE;
static u8  sfxTimer     = 0;

/* --- متغيرات العالم والقصة --- */
static u8   currentWorld  = 0; /* 0..7 */
static u8   worldKills    = 0;
static u16  bannerTimer   = 0;
static const char* bannerText = "";
static bool gameVictory   = FALSE;

/* --- حالة البطلة رقية --- */
static fix16 playerY       = FIX16(GROUND_Y);
static fix16 velY          = FIX16(0);
static bool  onGround      = TRUE;
static u8    jumpCount     = 0;
static u8    maxJumps      = 2;
static bool  facingRight   = TRUE;

static u8    attackTimer   = 0;
static bool  swordHitDone  = FALSE;
static u8    invulnTimer   = 0;
static s8    playerKnockX  = 0;

static u8    playerHp      = START_MAX_HP;
static u8    playerMaxHp   = START_MAX_HP;
static u8    playerMp      = MAX_MP;
static u8    mpRegenTick   = 0;
static u8    playerLevel   = 1;
static u16   playerXp      = 0;
static u16   playerGold    = 0;
static u8    swordLevel    = 1;
static bool  gameOver      = FALSE;

/* --- حالة المتجر --- */
static bool  shopOpen      = FALSE;
static u8    shopCursor    = 0;
static const char* shopMsg = "UP/DN:SELECT  C/B:BUY  START:EXIT";

/* --- تعويذة البطلة (زر A) --- */
static bool  magicActive   = FALSE;
static s16   magicWorldX   = 0;
static s16   magicY        = 0;
static s8    magicDir      = 1;
static u8    magicLife     = 0;

/* --- العدو العادي في المرحلة --- */
static bool  enemyAlive        = TRUE;
static s16   enemyWorldX       = 350;
static s16   enemyPatrolMin    = 250;
static s16   enemyPatrolMax    = 450;
static s8    enemyDir          = -1;
static s8    enemyKnockX       = 0;
static s16   enemyHp           = 6;
static s16   enemyMaxHp        = 6;
static u8    enemyHurtTimer    = 0;
static u16   enemyRespawnTimer = 0;

/* --- زعيم العالم الحالي (Boss) --- */
static bool  bossActive      = FALSE;
static s16   bossWorldX      = 0;
static fix16 bossY           = FIX16(BOSS_GROUND_Y);
static fix16 bossVelY        = FIX16(0);
static bool  bossOnGround    = TRUE;
static s8    bossDir         = -1;
static s8    bossKnockX      = 0;
static s16   bossHp          = 24;
static s16   bossMaxHp       = 24;
static u8    bossHurtTimer   = 0;
static u8    bossJumpTimer   = 90;
static u8    bossOrbTimer    = 80;

/* --- قذيفة الزعيم السحرية --- */
static bool  bossOrbActive   = FALSE;
static s16   bossOrbWorldX   = 0;
static s16   bossOrbY        = 0;
static s8    bossOrbDir      = -1;
static u8    bossOrbLife     = 0;

/* --- الكاميرا والتمرير 2.5D --- */
static s16   camX = 0;
static s16   scrollA[28];
static s16   scrollB[28];

/* --- السبرايت --- */
static Sprite* sprRuqayyah = NULL;
static Sprite* sprEnemy    = NULL;
static Sprite* sprBoss     = NULL;
static Sprite* sprMagic    = NULL;
static Sprite* sprBossOrb  = NULL;
static bool    hudDirty    = TRUE;

/* ============================================================
 * محرك الصوت والموسيقى (Swordigo Style PSG Chiptune + SFX)
 * ============================================================ */
static void playSfx(u8 type) {
    sfxType = type;
    if (type == SFX_SWORD)          sfxTimer = 8;
    else if (type == SFX_MAGIC)     sfxTimer = 10;
    else if (type == SFX_JUMP)      sfxTimer = 7;
    else if (type == SFX_HIT)       sfxTimer = 9;
    else if (type == SFX_HURT)      sfxTimer = 14;
    else if (type == SFX_BUY)       sfxTimer = 12;
    else if (type == SFX_BOSS_ROAR) sfxTimer = 24;
}

static void setMusicTrack(u8 track) {
    if (currentTrack != track) {
        currentTrack = track;
        musicStep = 0;
        musicTick = 0;
    }
}

static void updateMusicAndSfx(void) {
    /* 1) معالجة المؤثرات الصوتية على قناة الضجيج (Channel 3) */
    if (sfxTimer > 0) {
        sfxTimer--;
        if (sfxType == SFX_SWORD) {
            PSG_setNoise(PSG_NOISE_TYPE_WHITE, PSG_NOISE_FREQ_CLOCK2);
            PSG_setEnvelope(3, 4 + (8 - sfxTimer));
        } else if (sfxType == SFX_MAGIC) {
            PSG_setNoise(PSG_NOISE_TYPE_PERIODIC, PSG_NOISE_FREQ_CLOCK2);
            PSG_setEnvelope(3, 3 + (10 - sfxTimer));
        } else if (sfxType == SFX_JUMP) {
            PSG_setNoise(PSG_NOISE_TYPE_PERIODIC, PSG_NOISE_FREQ_CLOCK2);
            PSG_setEnvelope(3, 6 + (7 - sfxTimer));
        } else if (sfxType == SFX_HIT) {
            PSG_setNoise(PSG_NOISE_TYPE_WHITE, PSG_NOISE_FREQ_CLOCK4);
            PSG_setEnvelope(3, 2 + (9 - sfxTimer));
        } else if (sfxType == SFX_HURT) {
            PSG_setNoise(PSG_NOISE_TYPE_WHITE, PSG_NOISE_FREQ_CLOCK8);
            PSG_setEnvelope(3, 1 + ((14 - sfxTimer) >> 1));
        } else if (sfxType == SFX_BUY) {
            PSG_setNoise(PSG_NOISE_TYPE_PERIODIC, PSG_NOISE_FREQ_CLOCK2);
            PSG_setEnvelope(3, 4 + (12 - sfxTimer));
        } else if (sfxType == SFX_BOSS_ROAR) {
            PSG_setNoise(PSG_NOISE_TYPE_WHITE, PSG_NOISE_FREQ_CLOCK8);
            PSG_setEnvelope(3, 1 + ((24 - sfxTimer) >> 2));
        }
        if (sfxTimer == 0) {
            PSG_setEnvelope(3, PSG_ENVELOPE_MIN);
            sfxType = SFX_NONE;
        }
    }

    /* 2) تشغيل الموسيقى الخلفية على القنوات 0 و 1 و 2 */
    u8 tempo = 11;
    if (currentTrack == TRACK_BOSS)         tempo = 8;
    else if (currentTrack == TRACK_SHOP)    tempo = 15;
    else if (currentTrack == TRACK_VICTORY) tempo = 12;

    if (musicTick == 0) {
        u16 fLead = N_REST;
        u16 fHarm = N_REST;
        u16 fBass = N_REST;

        if (currentTrack == TRACK_EXPLORE) {
            fLead = exploreLead[musicStep & 31];
            fHarm = exploreHarm[musicStep & 31];
            fBass = exploreBass[musicStep & 31];
            musicStep = (musicStep + 1) & 31;
        } else if (currentTrack == TRACK_BOSS) {
            fLead = bossLead[musicStep & 31];
            fHarm = bossHarm[musicStep & 31];
            fBass = bossBass[musicStep & 31];
            musicStep = (musicStep + 1) & 31;
        } else if (currentTrack == TRACK_SHOP) {
            fLead = shopLead[musicStep & 15];
            fHarm = N_REST;
            fBass = shopBass[musicStep & 15];
            musicStep = (musicStep + 1) & 15;
        } else {
            fLead = victoryLead[musicStep & 15];
            fHarm = (fLead > 0) ? (fLead >> 1) : N_REST;
            fBass = N_D3;
            musicStep = (musicStep + 1) & 15;
        }

        if (fLead > 0) {
            PSG_setFrequency(0, fLead);
            PSG_setEnvelope(0, 5);
        } else {
            PSG_setEnvelope(0, PSG_ENVELOPE_MIN);
        }

        if (fHarm > 0) {
            PSG_setFrequency(1, fHarm);
            PSG_setEnvelope(1, 9);
        } else {
            PSG_setEnvelope(1, PSG_ENVELOPE_MIN);
        }

        if (fBass > 0) {
            PSG_setFrequency(2, fBass);
            PSG_setEnvelope(2, 7);
        } else {
            PSG_setEnvelope(2, PSG_ENVELOPE_MIN);
        }
    } else if (musicTick == (tempo - 2)) {
        /* خفض بسيط قبل النغمة التالية لإعطاء إيقاع واضح مثل Swordigo */
        PSG_setEnvelope(0, 10);
    }

    musicTick++;
    if (musicTick >= tempo) musicTick = 0;
}

/* ============================================================
 * تلوين العوالم الثمانية ديناميكياً على VDP سيجا
 * ============================================================ */
static u16 tintColor9bit(u16 col, u8 tr, u8 tg, u8 tb) {
    u16 r = (col >> 1) & 7;
    u16 g = (col >> 5) & 7;
    u16 b = (col >> 9) & 7;

    r = (r * tr) >> 2; if (r > 7) r = 7;
    g = (g * tg) >> 2; if (g > 7) g = 7;
    b = (b * tb) >> 2; if (b > 7) b = 7;

    return (u16)((b << 9) | (g << 5) | (r << 1));
}

static void applyWorldPalette(u8 wIdx) {
    u16 bgPal[16];
    u16 fgPal[16];
    const WorldInfo* w = &worlds[wIdx];

    for (u8 i = 0; i < 16; i++) {
        bgPal[i] = tintColor9bit(bg_forest.palette->data[i], w->tintR, w->tintG, w->tintB);
        fgPal[i] = tintColor9bit(fg_ground.palette->data[i], w->tintR, w->tintG, w->tintB);
    }
    PAL_setPalette(PAL0, bgPal, DMA);
    PAL_setPalette(PAL1, fgPal, DMA);
}

/* --- حسابات القوة والتصادم --- */
static s16 getSwordDamage(void) {
    return (s16)(2 + (swordLevel - 1) * 2);
}

static u16 getSwordUpgradeCost(void) {
    return (u16)(swordLevel * 20);
}

static s16 getMagicDamage(void) {
    return (s16)(3 + (playerLevel - 1) * 2);
}

static bool checkOverlap(s16 ax, s16 ay, s16 aw, s16 ah,
                         s16 bx, s16 by, s16 bw, s16 bh) {
    return (ax < bx + bw) && (ax + aw > bx) &&
           (ay < by + bh) && (ay + ah > by);
}

static void showBanner(const char* text, u16 duration) {
    bannerText = text;
    bannerTimer = duration;
    hudDirty = TRUE;
}

/* --- تحديث شريط الصحة والسحر واسم العالم والزعيم --- */
static void updateHUD(void) {
    char line1[42];
    char line2[42];
    char hpBar[MAX_HP_CAP + 1];
    char mpBar[6];

    for (u8 i = 0; i < playerMaxHp; i++) {
        hpBar[i] = (i < playerHp) ? '#' : '-';
    }
    hpBar[playerMaxHp] = '\0';

    u8 mpBars = playerMp / 20;
    for (u8 i = 0; i < 5; i++) {
        mpBar[i] = (i < mpBars) ? '*' : '.';
    }
    mpBar[5] = '\0';

    sprintf(line1, "HP:[%-8s] MP:[%s] W%u SW:%u     ",
            hpBar, mpBar, (u16)(currentWorld + 1), swordLevel);
    VDP_drawText(line1, 1, 0);

    if (gameVictory) {
        VDP_drawText(" KINGDOM SAVED! PRESS START TO PLAY ", 1, 1);
    } else if (gameOver) {
        VDP_drawText("  GAME OVER! PRESS START TO RETRY   ", 1, 1);
    } else if (shopOpen) {
        sprintf(line2, "GOLD:%3uG   LV:%u  [SHOP - START:EXIT]", playerGold, playerLevel);
        VDP_drawText(line2, 1, 1);
    } else if (bannerTimer > 0) {
        sprintf(line2, "%-38s", bannerText);
        VDP_drawText(line2, 1, 1);
    } else if (bossActive) {
        sprintf(line2, "BOSS:%-15s HP:%3d/%3d     ",
                worlds[currentWorld].bossName, bossHp, bossMaxHp);
        VDP_drawText(line2, 1, 1);
    } else {
        sprintf(line2, "G:%3u LV:%u %-24s",
                playerGold, playerLevel, worlds[currentWorld].worldName);
        VDP_drawText(line2, 1, 1);
    }

    hudDirty = FALSE;
}

/* --- استدعاء زعيم العالم الحالي --- */
static void spawnWorldBoss(void) {
    const WorldInfo* w = &worlds[currentWorld];
    bossActive = TRUE;
    bossMaxHp = w->bossMaxHp;
    bossHp = bossMaxHp;
    bossWorldX = camX + 300;
    bossY = FIX16(BOSS_GROUND_Y);
    bossVelY = FIX16(0);
    bossOnGround = TRUE;
    bossDir = -1;
    bossKnockX = 0;
    bossHurtTimer = 0;
    bossJumpTimer = 70;
    bossOrbTimer = w->orbCooldown;

    /* إخفاء العدو الصغير أثناء قتال الزعيم */
    enemyAlive = FALSE;
    SPR_setVisibility(sprEnemy, HIDDEN);
    SPR_setVisibility(sprBoss, VISIBLE);

    setMusicTrack(TRACK_BOSS);
    playSfx(SFX_BOSS_ROAR);
    showBanner("WARNING! WORLD BOSS APPEARS!", 120);
}

/* --- الانتقال إلى العالم التالي بعد هزيمة الزعيم --- */
static void advanceToNextWorld(void) {
    if (currentWorld + 1 >= NUM_WORLDS) {
        gameVictory = TRUE;
        setMusicTrack(TRACK_VICTORY);
        VDP_setWindowVPos(FALSE, 12);
        updateHUD();
        VDP_drawText("======================================", 1, 3);
        VDP_drawText("   RUQAYYAH & THE MAGIC PEN KINGDOM   ", 1, 5);
        VDP_drawText("    ALL 8 WORLDS & BOSSES CLEARED!    ", 1, 7);
        VDP_drawText("    THE MAGIC PEN KINGDOM IS FREE!    ", 1, 9);
        VDP_drawText("======================================", 1, 11);
        return;
    }

    currentWorld++;
    worldKills = 0;
    applyWorldPalette(currentWorld);

    /* تجهيز العدو الأول في العالم الجديد */
    enemyAlive = TRUE;
    enemyMaxHp = (s16)(6 + currentWorld * 3);
    enemyHp = enemyMaxHp;
    enemyWorldX = camX + 360;
    enemyPatrolMin = enemyWorldX - 100;
    enemyPatrolMax = enemyWorldX + 100;
    enemyDir = -1;
    enemyKnockX = 0;
    enemyHurtTimer = 0;

    setMusicTrack(TRACK_EXPLORE);
    showBanner(worlds[currentWorld].worldName, 140);
}

/* --- إلحاق الضرر بالعدو العادي --- */
static void damageEnemy(s16 dmg, s8 knockDir) {
    if (!enemyAlive) return;

    enemyHp -= dmg;
    enemyHurtTimer = 14;
    enemyKnockX = knockDir;
    playSfx(SFX_HIT);
    hudDirty = TRUE;

    if (enemyHp <= 0) {
        enemyAlive = FALSE;
        enemyHp = 0;
        SPR_setVisibility(sprEnemy, HIDDEN);

        playerXp += (u16)(25 + currentWorld * 5);
        playerGold += (u16)(15 + currentWorld * 3);
        if (playerXp >= 100) {
            playerXp -= 100;
            playerLevel++;
            if (playerMaxHp < MAX_HP_CAP) playerMaxHp++;
            playerHp = playerMaxHp;
            playerMp = MAX_MP;
        }

        worldKills++;
        if (worldKills >= KILLS_FOR_BOSS) {
            spawnWorldBoss();
        } else {
            enemyRespawnTimer = 120;
        }
        hudDirty = TRUE;
    }
}

/* --- إلحاق الضرر بزعيم العالم --- */
static void damageBoss(s16 dmg, s8 knockDir) {
    if (!bossActive) return;

    bossHp -= dmg;
    bossHurtTimer = 14;
    bossKnockX = knockDir;
    playSfx(SFX_HIT);
    hudDirty = TRUE;

    if (bossHp <= 0) {
        const WorldInfo* w = &worlds[currentWorld];
        bossActive = FALSE;
        bossHp = 0;
        bossOrbActive = FALSE;
        SPR_setVisibility(sprBoss, HIDDEN);
        SPR_setVisibility(sprBossOrb, HIDDEN);

        playerGold += w->rewardGold;
        playerXp += w->rewardXp;
        while (playerXp >= 100) {
            playerXp -= 100;
            playerLevel++;
            if (playerMaxHp < MAX_HP_CAP) playerMaxHp++;
        }
        playerHp = playerMaxHp;
        playerMp = MAX_MP;

        playSfx(SFX_BUY);
        advanceToNextWorld();
        hudDirty = TRUE;
    }
}

/* --- متجر القرية (START) --- */
static void drawShopMenu(void) {
    char buf[42];

    VDP_drawText("======================================", 1, 2);
    VDP_drawText("      MAGIC PEN VILLAGE SHOP          ", 1, 3);
    VDP_drawText("--------------------------------------", 1, 4);

    if (swordLevel >= MAX_SWORD_LV) {
        sprintf(buf, "%c 1. SWORD UPGRADE  [MAX LV.%u]       ",
                (shopCursor == 0) ? '>' : ' ', swordLevel);
    } else {
        sprintf(buf, "%c 1. SWORD LV.%u->%u  (%uG, DMG:%d)   ",
                (shopCursor == 0) ? '>' : ' ',
                swordLevel, swordLevel + 1,
                getSwordUpgradeCost(), (int)(getSwordDamage() + 2));
    }
    VDP_drawText(buf, 1, 6);

    sprintf(buf, "%c 2. HEAL POTION    (10G, FULL HP/MP)",
            (shopCursor == 1) ? '>' : ' ');
    VDP_drawText(buf, 1, 7);

    if (playerMaxHp >= MAX_HP_CAP) {
        sprintf(buf, "%c 3. HEART CRYSTAL  [MAX HP %u]      ",
                (shopCursor == 2) ? '>' : ' ', playerMaxHp);
    } else {
        sprintf(buf, "%c 3. HEART CRYSTAL  (30G, MAX HP +1) ",
                (shopCursor == 2) ? '>' : ' ');
    }
    VDP_drawText(buf, 1, 8);

    sprintf(buf, "%c 4. EXIT SHOP                       ",
            (shopCursor == 3) ? '>' : ' ');
    VDP_drawText(buf, 1, 9);

    VDP_drawText("--------------------------------------", 1, 10);
    sprintf(buf, "%-38s", shopMsg);
    VDP_drawText(buf, 1, 11);
    VDP_drawText("======================================", 1, 12);
}

static void openShop(void) {
    shopOpen = TRUE;
    shopCursor = 0;
    shopMsg = "UP/DN:SELECT  C/B:BUY  START:EXIT";
    VDP_setWindowVPos(FALSE, 14);
    setMusicTrack(TRACK_SHOP);
    updateHUD();
    drawShopMenu();
}

static void closeShop(void) {
    shopOpen = FALSE;
    for (u8 r = 2; r < 14; r++) {
        VDP_drawText("                                      ", 1, r);
    }
    VDP_setWindowVPos(FALSE, 2);
    setMusicTrack(bossActive ? TRACK_BOSS : TRACK_EXPLORE);
    hudDirty = TRUE;
}

static void handleShopInput(u16 pressed) {
    bool redraw = FALSE;

    if (pressed & (BUTTON_START | BUTTON_A)) {
        closeShop();
        return;
    }

    if (pressed & BUTTON_UP) {
        shopCursor = (shopCursor == 0) ? (SHOP_ITEMS - 1) : (shopCursor - 1);
        redraw = TRUE;
    } else if (pressed & BUTTON_DOWN) {
        shopCursor = (shopCursor + 1) % SHOP_ITEMS;
        redraw = TRUE;
    }

    if (pressed & (BUTTON_B | BUTTON_C)) {
        if (shopCursor == 0) {
            if (swordLevel >= MAX_SWORD_LV) {
                shopMsg = "SWORD IS ALREADY AT MAX LEVEL!";
            } else {
                u16 cost = getSwordUpgradeCost();
                if (playerGold >= cost) {
                    playerGold -= cost;
                    swordLevel++;
                    playSfx(SFX_BUY);
                    shopMsg = "SWORD UPGRADED! STRONGER SLASH!";
                } else {
                    shopMsg = "NOT ENOUGH GOLD! DEFEAT ENEMIES.";
                }
            }
        } else if (shopCursor == 1) {
            if (playerHp >= playerMaxHp && playerMp >= MAX_MP) {
                shopMsg = "HP AND MP ARE ALREADY FULL!";
            } else if (playerGold >= 10) {
                playerGold -= 10;
                playerHp = playerMaxHp;
                playerMp = MAX_MP;
                playSfx(SFX_BUY);
                shopMsg = "DRANK POTION! HP & MP RESTORED!";
            } else {
                shopMsg = "NEED 10G FOR HEAL POTION!";
            }
        } else if (shopCursor == 2) {
            if (playerMaxHp >= MAX_HP_CAP) {
                shopMsg = "MAX HP LIMIT REACHED!";
            } else if (playerGold >= 30) {
                playerGold -= 30;
                playerMaxHp++;
                playerHp = playerMaxHp;
                playSfx(SFX_BUY);
                shopMsg = "MAX HP INCREASED BY +1!";
            } else {
                shopMsg = "NEED 30G FOR HEART CRYSTAL!";
            }
        } else if (shopCursor == 3) {
            closeShop();
            return;
        }
        redraw = TRUE;
    }

    if (redraw) {
        updateHUD();
        drawShopMenu();
    }
}

/* --- إلحاق الضرر بالبطلة رقية --- */
static void hurtPlayer(s16 sourceWorldX) {
    if (invulnTimer > 0 || gameOver) return;

    if (playerHp > 0) playerHp--;
    invulnTimer = 60;
    playerKnockX = ((camX + PLAYER_SCREEN_X + 24) < sourceWorldX) ? -5 : 5;
    velY = HURT_HOP_FORCE;
    onGround = FALSE;
    jumpCount = 1;
    playSfx(SFX_HURT);
    hudDirty = TRUE;

    if (playerHp == 0) {
        gameOver = TRUE;
        SPR_setVisibility(sprRuqayyah, HIDDEN);
        hudDirty = TRUE;
    }
}

/* --- إعادة المحاولة في نفس العالم (أو بداية جديدة بعد النصر) --- */
static void resetGame(bool fullReset) {
    if (fullReset) {
        currentWorld = 0;
        playerLevel = 1;
        playerXp = 0;
        playerGold = 0;
        swordLevel = 1;
        playerMaxHp = START_MAX_HP;
        gameVictory = FALSE;
        for (u8 r = 2; r < 14; r++) {
            VDP_drawText("                                      ", 1, r);
        }
        VDP_setWindowVPos(FALSE, 2);
    }

    camX = 0;
    playerY = FIX16(GROUND_Y);
    velY = FIX16(0);
    onGround = TRUE;
    jumpCount = 0;
    facingRight = TRUE;
    attackTimer = 0;
    swordHitDone = FALSE;
    invulnTimer = 0;
    playerKnockX = 0;

    playerHp = playerMaxHp;
    playerMp = MAX_MP;
    gameOver = FALSE;
    worldKills = 0;

    magicActive = FALSE;
    SPR_setVisibility(sprMagic, HIDDEN);

    bossActive = FALSE;
    bossOrbActive = FALSE;
    SPR_setVisibility(sprBoss, HIDDEN);
    SPR_setVisibility(sprBossOrb, HIDDEN);

    enemyAlive = TRUE;
    enemyMaxHp = (s16)(6 + currentWorld * 3);
    enemyHp = enemyMaxHp;
    enemyWorldX = 350;
    enemyPatrolMin = 250;
    enemyPatrolMax = 450;
    enemyDir = -1;
    enemyKnockX = 0;
    enemyHurtTimer = 0;
    enemyRespawnTimer = 0;

    applyWorldPalette(currentWorld);
    SPR_setVisibility(sprRuqayyah, VISIBLE);
    setMusicTrack(TRACK_EXPLORE);
    showBanner(worlds[currentWorld].worldName, 120);
}

int main() {
    VDP_setScreenWidth320();
    VDP_setScrollingMode(HSCROLL_TILE, VSCROLL_PLANE);

    VDP_setWindowVPos(FALSE, 2);
    VDP_setTextPlane(WINDOW);
    VDP_setTextPalette(PAL3);

    PSG_init();
    SPR_init();

    PAL_setPalette(PAL2, spr_ruqayyah.palette->data, DMA);
    PAL_setPalette(PAL3, spr_enemy.palette->data, DMA);
    applyWorldPalette(0);

    u16 ind = TILE_USER_INDEX;
    VDP_loadTileSet(bg_forest.tileset, ind, DMA);
    VDP_setTileMapEx(BG_B, bg_forest.tilemap,
                     TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, ind),
                     0, 0, 0, 0, 32, 28, CPU);
    VDP_setTileMapEx(BG_B, bg_forest.tilemap,
                     TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, ind),
                     32, 0, 0, 0, 32, 28, CPU);
    ind += bg_forest.tileset->numTile;

    VDP_loadTileSet(fg_ground.tileset, ind, DMA);
    for (u8 x = 0; x < 64; x += 8) {
        VDP_setTileMapEx(BG_A, fg_ground.tilemap,
                         TILE_ATTR_FULL(PAL1, TRUE, FALSE, FALSE, ind),
                         x, 22, 0, 0, 8, 6, CPU);
    }

    sprRuqayyah = SPR_addSprite(&spr_ruqayyah, PLAYER_SCREEN_X, GROUND_Y,
                                TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    SPR_setAnim(sprRuqayyah, 1);

    sprEnemy = SPR_addSprite(&spr_enemy, 320, ENEMY_GROUND_Y,
                             TILE_ATTR(PAL3, TRUE, FALSE, FALSE));
    SPR_setAnim(sprEnemy, 0);

    sprBoss = SPR_addSprite(&spr_boss, 320, BOSS_GROUND_Y,
                            TILE_ATTR(PAL3, TRUE, FALSE, FALSE));
    SPR_setAnim(sprBoss, 0);
    SPR_setVisibility(sprBoss, HIDDEN);

    sprMagic = SPR_addSprite(&spr_magic, 0, 0,
                             TILE_ATTR(PAL3, TRUE, FALSE, FALSE));
    SPR_setAnim(sprMagic, 0);
    SPR_setVisibility(sprMagic, HIDDEN);

    sprBossOrb = SPR_addSprite(&spr_magic, 0, 0,
                               TILE_ATTR(PAL3, TRUE, FALSE, FALSE));
    SPR_setAnim(sprBossOrb, 0);
    SPR_setVisibility(sprBossOrb, HIDDEN);

    showBanner(worlds[0].worldName, 120);
    updateHUD();

    u16 prevJoy = 0;
    while (1) {
        u16 joy = JOY_readJoypad(JOY_1);
        u16 pressed = joy & ~prevJoy;
        prevJoy = joy;

        updateMusicAndSfx();

        if (gameVictory) {
            if (pressed & BUTTON_START) resetGame(TRUE);
            SPR_update();
            SYS_doVBlankProcess();
            continue;
        }

        if (gameOver) {
            if (pressed & BUTTON_START) resetGame(FALSE);
            if (hudDirty) updateHUD();
            SPR_update();
            SYS_doVBlankProcess();
            continue;
        }

        if (shopOpen) {
            handleShopInput(pressed);
            SPR_update();
            SYS_doVBlankProcess();
            continue;
        }

        if (pressed & BUTTON_START) {
            openShop();
            SPR_update();
            SYS_doVBlankProcess();
            continue;
        }

        if (bannerTimer > 0) {
            bannerTimer--;
            if (bannerTimer == 0) hudDirty = TRUE;
        }

        /* --- 1) تحكم البطلة رقية --- */
        bool moving = FALSE;
        if (playerKnockX != 0) {
            camX += playerKnockX;
            if (playerKnockX > 0) playerKnockX--;
            else playerKnockX++;
        } else {
            if (joy & BUTTON_RIGHT) {
                camX += 2;
                facingRight = TRUE;
                moving = TRUE;
            } else if (joy & BUTTON_LEFT) {
                camX -= 2;
                facingRight = FALSE;
                moving = TRUE;
            }
        }

        if (pressed & BUTTON_B) {
            if (onGround) {
                velY = JUMP_FORCE;
                onGround = FALSE;
                jumpCount = 1;
                playSfx(SFX_JUMP);
            } else if (jumpCount < maxJumps) {
                velY = DOUBLE_JUMP_FORCE;
                jumpCount++;
                playSfx(SFX_JUMP);
            }
        }

        if ((pressed & BUTTON_C) && attackTimer == 0) {
            attackTimer = 18;
            swordHitDone = FALSE;
            playSfx(SFX_SWORD);
        }
        if (attackTimer > 0) attackTimer--;

        if ((pressed & BUTTON_A) && !magicActive && playerMp >= MAGIC_COST) {
            playerMp -= MAGIC_COST;
            magicActive = TRUE;
            magicDir = facingRight ? 1 : -1;
            magicWorldX = camX + PLAYER_SCREEN_X + (facingRight ? 40 : -8);
            magicY = fix16ToInt(playerY) + 18;
            magicLife = 55;
            SPR_setHFlip(sprMagic, !facingRight);
            SPR_setVisibility(sprMagic, VISIBLE);
            playSfx(SFX_MAGIC);
            hudDirty = TRUE;
        }

        if (playerMp < MAX_MP) {
            mpRegenTick++;
            if (mpRegenTick >= 8) {
                mpRegenTick = 0;
                playerMp++;
                if ((playerMp % 20) == 0 || playerMp == MAX_MP) hudDirty = TRUE;
            }
        }

        velY += GRAVITY;
        playerY += velY;
        if (fix16ToInt(playerY) >= GROUND_Y) {
            playerY = FIX16(GROUND_Y);
            velY = FIX16(0);
            onGround = TRUE;
            jumpCount = 0;
        }

        if (invulnTimer > 0) invulnTimer--;

        s16 py = fix16ToInt(playerY);
        s16 playerWorldX = camX + PLAYER_SCREEN_X;
        s16 sx = facingRight ? (playerWorldX + 32) : (playerWorldX - 20);
        s16 sy = py + 10;

        /* --- 2) تحديث تعويذة البطلة --- */
        if (magicActive) {
            magicWorldX += (magicDir * 5);
            magicLife--;
            s16 mScreenX = magicWorldX - camX;
            if (magicLife == 0 || mScreenX < -16 || mScreenX > 336) {
                magicActive = FALSE;
                SPR_setVisibility(sprMagic, HIDDEN);
            } else {
                SPR_setPosition(sprMagic, mScreenX, magicY);
            }
        }

        /* --- 3) تحديث العدو العادي (عند عدم وجود زعيم) --- */
        if (!bossActive) {
            if (enemyAlive) {
                if (enemyHurtTimer > 0) enemyHurtTimer--;

                if (enemyKnockX != 0) {
                    enemyWorldX += enemyKnockX;
                    if (enemyKnockX > 0) enemyKnockX--;
                    else enemyKnockX++;
                } else {
                    s16 dist = (playerWorldX + 24) - (enemyWorldX + 16);
                    if (dist > -130 && dist < 130) {
                        enemyDir = (dist >= 0) ? 1 : -1;
                        enemyWorldX += enemyDir;
                    } else {
                        enemyWorldX += enemyDir;
                        if (enemyWorldX <= enemyPatrolMin) enemyDir = 1;
                        else if (enemyWorldX >= enemyPatrolMax) enemyDir = -1;
                    }
                }

                s16 ex = enemyWorldX + 4;
                s16 ey = ENEMY_GROUND_Y + 6;

                if (attackTimer >= 4 && attackTimer <= 14 && !swordHitDone) {
                    if (checkOverlap(sx, sy, 36, 34, ex, ey, 24, 24)) {
                        swordHitDone = TRUE;
                        damageEnemy(getSwordDamage(), facingRight ? 6 : -6);
                    }
                }

                if (magicActive && enemyAlive) {
                    if (checkOverlap(magicWorldX, magicY, 16, 16, ex, ey, 24, 24)) {
                        magicActive = FALSE;
                        SPR_setVisibility(sprMagic, HIDDEN);
                        damageEnemy(getMagicDamage(), (magicDir > 0) ? 7 : -7);
                    }
                }

                if (enemyAlive && checkOverlap(playerWorldX + 12, py + 12, 24, 34, ex, ey, 24, 24)) {
                    hurtPlayer(enemyWorldX + 16);
                }

                if (enemyAlive) {
                    s16 eScreenX = enemyWorldX - camX;
                    if (eScreenX < -32 || eScreenX > 336) {
                        SPR_setVisibility(sprEnemy, HIDDEN);
                    } else {
                        bool blink = (enemyHurtTimer > 0) && ((enemyHurtTimer & 2) != 0);
                        SPR_setVisibility(sprEnemy, blink ? HIDDEN : VISIBLE);
                        SPR_setHFlip(sprEnemy, enemyDir < 0);
                        SPR_setPosition(sprEnemy, eScreenX, ENEMY_GROUND_Y);
                    }
                }
            } else {
                if (enemyRespawnTimer > 0) {
                    enemyRespawnTimer--;
                } else {
                    enemyAlive = TRUE;
                    enemyMaxHp = (s16)(6 + currentWorld * 3);
                    enemyHp = enemyMaxHp;
                    enemyWorldX = camX + 350;
                    enemyPatrolMin = enemyWorldX - 100;
                    enemyPatrolMax = enemyWorldX + 100;
                    enemyDir = -1;
                    enemyKnockX = 0;
                    enemyHurtTimer = 0;
                }
            }
        }

        /* --- 4) ذكاء وقتال زعيم العالم الحالي (Boss AI) --- */
        if (bossActive) {
            const WorldInfo* w = &worlds[currentWorld];
            bool enraged = (currentWorld == NUM_WORLDS - 1) && (bossHp <= (bossMaxHp >> 1));
            s8 spd = (s8)(w->bossSpeed + (enraged ? 1 : 0));

            if (bossHurtTimer > 0) bossHurtTimer--;

            if (bossKnockX != 0) {
                bossWorldX += bossKnockX;
                if (bossKnockX > 0) bossKnockX--;
                else bossKnockX++;
            } else {
                s16 dist = (playerWorldX + 24) - (bossWorldX + 24);
                bossDir = (dist >= 0) ? 1 : -1;
                if (dist > 28 || dist < -28) {
                    bossWorldX += (bossDir * spd);
                }
            }

            /* قفزات الزعيم الهجومية */
            if (bossOnGround) {
                if (bossJumpTimer > 0) {
                    bossJumpTimer--;
                } else {
                    bossVelY = BOSS_JUMP_FORCE;
                    bossOnGround = FALSE;
                    bossJumpTimer = enraged ? 55 : 85;
                }
            }
            bossVelY += GRAVITY;
            bossY += bossVelY;
            if (fix16ToInt(bossY) >= BOSS_GROUND_Y) {
                bossY = FIX16(BOSS_GROUND_Y);
                bossVelY = FIX16(0);
                bossOnGround = TRUE;
            }

            /* إطلاق قذائف الزعيم السحرية */
            if (!bossOrbActive) {
                if (bossOrbTimer > 0) {
                    bossOrbTimer--;
                } else {
                    bossOrbActive = TRUE;
                    bossOrbDir = bossDir;
                    bossOrbWorldX = bossWorldX + (bossDir > 0 ? 40 : -8);
                    bossOrbY = fix16ToInt(bossY) + 18;
                    bossOrbLife = 75;
                    bossOrbTimer = enraged ? 32 : w->orbCooldown;
                    SPR_setHFlip(sprBossOrb, bossOrbDir < 0);
                    SPR_setVisibility(sprBossOrb, VISIBLE);
                    playSfx(SFX_MAGIC);
                }
            }

            s16 by = fix16ToInt(bossY);
            s16 bx = bossWorldX + 8;

            /* سيف رقية ضد الزعيم */
            if (attackTimer >= 4 && attackTimer <= 14 && !swordHitDone) {
                if (checkOverlap(sx, sy, 36, 34, bx, by + 6, 32, 40)) {
                    swordHitDone = TRUE;
                    damageBoss(getSwordDamage(), facingRight ? 4 : -4);
                }
            }

            /* سحر رقية ضد الزعيم */
            if (magicActive && bossActive) {
                if (checkOverlap(magicWorldX, magicY, 16, 16, bx, by + 6, 32, 40)) {
                    magicActive = FALSE;
                    SPR_setVisibility(sprMagic, HIDDEN);
                    damageBoss(getMagicDamage(), (magicDir > 0) ? 5 : -5);
                }
            }

            /* اصطدام جسم الزعيم بالبطلة */
            if (bossActive && checkOverlap(playerWorldX + 12, py + 12, 24, 34, bx, by + 6, 32, 40)) {
                hurtPlayer(bossWorldX + 24);
            }

            if (bossActive) {
                s16 bScreenX = bossWorldX - camX;
                if (bScreenX < -48 || bScreenX > 350) {
                    SPR_setVisibility(sprBoss, HIDDEN);
                } else {
                    bool blink = (bossHurtTimer > 0) && ((bossHurtTimer & 2) != 0);
                    SPR_setVisibility(sprBoss, blink ? HIDDEN : VISIBLE);
                    SPR_setHFlip(sprBoss, bossDir < 0);
                    SPR_setPosition(sprBoss, bScreenX, by);
                }
            }
        }

        /* --- 5) تحديث قذيفة الزعيم السحرية --- */
        if (bossOrbActive) {
            bossOrbWorldX += (bossOrbDir * 4);
            bossOrbLife--;
            s16 oScreenX = bossOrbWorldX - camX;

            if (checkOverlap(playerWorldX + 12, py + 12, 24, 34, bossOrbWorldX, bossOrbY, 16, 16)) {
                bossOrbActive = FALSE;
                SPR_setVisibility(sprBossOrb, HIDDEN);
                hurtPlayer(bossOrbWorldX + 8);
            } else if (bossOrbLife == 0 || oScreenX < -16 || oScreenX > 336) {
                bossOrbActive = FALSE;
                SPR_setVisibility(sprBossOrb, HIDDEN);
            } else {
                SPR_setPosition(sprBossOrb, oScreenX, bossOrbY);
            }
        }

        /* --- 6) تحديث أنميشن ووميض البطلة رقية --- */
        SPR_setHFlip(sprRuqayyah, !facingRight);
        if (attackTimer > 0) {
            SPR_setAnimAndFrame(sprRuqayyah, 1, 4);
        } else if (!onGround) {
            SPR_setAnimAndFrame(sprRuqayyah, 1, (velY < 0) ? 1 : 2);
        } else if (moving) {
            SPR_setAnim(sprRuqayyah, 0);
        } else {
            SPR_setAnimAndFrame(sprRuqayyah, 1, 0);
        }

        if (!gameOver) {
            bool pBlink = (invulnTimer > 0) && ((invulnTimer & 4) != 0);
            SPR_setVisibility(sprRuqayyah, pBlink ? HIDDEN : VISIBLE);
            SPR_setPosition(sprRuqayyah, PLAYER_SCREEN_X, py);
        }

        /* --- 7) تمرير الخلفية 2.5D متعدد السرعات --- */
        for (u8 i = 0; i < 28; i++) {
            scrollA[i] = -camX;
            if (i < 8)       scrollB[i] = -(camX >> 3);
            else if (i < 13) scrollB[i] = -(camX >> 2);
            else if (i < 19) scrollB[i] = -(camX >> 1);
            else             scrollB[i] = -((camX * 3) >> 2);
        }
        VDP_setHorizontalScrollTile(BG_B, 0, scrollB, 28, CPU);
        VDP_setHorizontalScrollTile(BG_A, 0, scrollA, 28, CPU);

        if (hudDirty) updateHUD();

        SPR_update();
        SYS_doVBlankProcess();
    }

    return 0;
}
