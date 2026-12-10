// Function: je_game_0068e840
// Address:  0x0068e840 (807 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:02:16.541Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e840
/*
 * Notes:
 * Implements CFlyerEntityPool::CFlyerEntityPool (0x0068e840, 807 bytes), the default constructor for the fixed-capacity entity and particle pool manager used by the Jade Empire Flyer minigame subsystem.
 * 
 * Parameters & Key Struct Layout:
 * - this (CFlyerEntityPool*, total size >= 0x20994 bytes): holds 18 statically-sized member object arrays, each immediately followed by a 4-byte active element counter, plus 8 trailing pool/stage integer counters at +0x20974..+0x20990:
 *   1. m_aEnemySmall[30] (0x168 B each, +0x00000), m_nEnemySmallCount (+0x02a30)
 *   2. m_aProjBasic[70] (0xf4 B each, +0x02a34), m_nProjBasicCount (+0x06cec)
 *   3. m_aProjHeavy[70] (0x118 B each, +0x06cf0), m_nProjHeavyCount (+0x0b980)
 *   4. m_aEnemyMedium[30] (0x178 B each, +0x0b984), m_nEnemyMediumCount (+0x0e594)
 *   5. m_aEnemyLarge[3] (0x168 B each, +0x0e598), m_nEnemyLargeCount (+0x0e9d0)
 *   6. m_aBoss[1] (0x1a4 B each, +0x0e9d4), m_nBossCount (+0x0eb78)
 *   7. m_aTurret[5] (0x164 B each, +0x0eb7c), m_nTurretCount (+0x0f270)
 *   8. m_aObstacle[30] (0x158 B each, +0x0f274), m_nObstacleCount (+0x11ac4)
 *   9. m_aHazard[10] (0x138 B each, +0x11ac8), m_nHazardCount (+0x126f8)
 *   10. m_aExplSmall[50] (0xf4 B each, +0x126fc), m_nExplSmallCount (+0x156a4)
 *   11. m_aExplLarge[20] (0x11c B each, +0x156a8), m_nExplLargeCount (+0x16cd8)
 *   12. m_aSpark[30] (0xf4 B each, +0x16cdc), m_nSparkCount (+0x18974)
 *   13. m_aTrail[20] (0xe0 B each, +0x18978), m_nTrailCount (+0x19af8)
 *   14. m_aPowerup[10] (0xdc B each, +0x19afc), m_nPowerupCount (+0x1a394)
 *   15. m_aDebris[50] (0x104 B each, +0x1a398), m_nDebrisCount (+0x1d660)
 *   16. m_aCloud[30] (0xf4 B each, +0x1d664), m_nCloudCount (+0x1f2fc)
 *   17. m_aPickup[20] (0xdc B each, +0x1f300), m_nPickupCount (+0x20430)
 *   18. m_aBanner[5] (0x10c B each, +0x20434), m_nBannerCount (+0x20970)
 * 
 * Algorithm & Side Effects:
 * - Constructs all 18 member arrays in declaration order via MSVC's __ehvec_ctor (0x6b2876), advancing the C++ SEH unwind state from 0 through 16 so partial construction unwinds earlier arrays cleanly on exception.
 * - Zero-initializes all 18 pool counters and 8 trailing state counters using edi = 0, then restores fs:[0] and returns this in eax.
 * 
 * Compiler Codegen Notes:
 * - Declaring m_aBoss as a 1-element array (CFlyerBossEntity m_aBoss[1]) triggers __ehvec_ctor with count=1 identically to the binary; preserving exact member layout and counter zeroing order produces a 1-shot 186/186 exact match.
 */

struct CFlyerEnemySmall {
    unsigned char m_data[0x168];
    CFlyerEnemySmall();
    ~CFlyerEnemySmall();
};

struct CFlyerProjectileBasic {
    unsigned char m_data[0xf4];
    CFlyerProjectileBasic();
    ~CFlyerProjectileBasic();
};

struct CFlyerProjectileHeavy {
    unsigned char m_data[0x118];
    CFlyerProjectileHeavy();
    ~CFlyerProjectileHeavy();
};

struct CFlyerEnemyMedium {
    unsigned char m_data[0x178];
    CFlyerEnemyMedium();
    ~CFlyerEnemyMedium();
};

struct CFlyerEnemyLarge {
    unsigned char m_data[0x168];
    CFlyerEnemyLarge();
    ~CFlyerEnemyLarge();
};

struct CFlyerBossEntity {
    unsigned char m_data[0x1a4];
    CFlyerBossEntity();
    ~CFlyerBossEntity();
};

struct CFlyerTurretEntity {
    unsigned char m_data[0x164];
    CFlyerTurretEntity();
    ~CFlyerTurretEntity();
};

struct CFlyerObstacleEntity {
    unsigned char m_data[0x158];
    CFlyerObstacleEntity();
    ~CFlyerObstacleEntity();
};

struct CFlyerHazardEntity {
    unsigned char m_data[0x138];
    CFlyerHazardEntity();
    ~CFlyerHazardEntity();
};

struct CFlyerExplosionSmall {
    unsigned char m_data[0xf4];
    CFlyerExplosionSmall();
    ~CFlyerExplosionSmall();
};

struct CFlyerExplosionLarge {
    unsigned char m_data[0x11c];
    CFlyerExplosionLarge();
    ~CFlyerExplosionLarge();
};

struct CFlyerSparkEffect {
    unsigned char m_data[0xf4];
    CFlyerSparkEffect();
    ~CFlyerSparkEffect();
};

struct CFlyerTrailEffect {
    unsigned char m_data[0xe0];
    CFlyerTrailEffect();
    ~CFlyerTrailEffect();
};

struct CFlyerPowerupEntity {
    unsigned char m_data[0xdc];
    CFlyerPowerupEntity();
    ~CFlyerPowerupEntity();
};

struct CFlyerDebrisEntity {
    unsigned char m_data[0x104];
    CFlyerDebrisEntity();
    ~CFlyerDebrisEntity();
};

struct CFlyerCloudEffect {
    unsigned char m_data[0xf4];
    CFlyerCloudEffect();
    ~CFlyerCloudEffect();
};

struct CFlyerPickupEffect {
    unsigned char m_data[0xdc];
    CFlyerPickupEffect();
    ~CFlyerPickupEffect();
};

struct CFlyerBannerEffect {
    unsigned char m_data[0x10c];
    CFlyerBannerEffect();
    ~CFlyerBannerEffect();
};

struct CFlyerEntityPool {
    CFlyerEnemySmall m_aEnemySmall[0x1e];           // +0x00000
    int32_t m_nEnemySmallCount;                     // +0x02a30
    CFlyerProjectileBasic m_aProjBasic[0x46];       // +0x02a34
    int32_t m_nProjBasicCount;                      // +0x06cec
    CFlyerProjectileHeavy m_aProjHeavy[0x46];       // +0x06cf0
    int32_t m_nProjHeavyCount;                      // +0x0b980
    CFlyerEnemyMedium m_aEnemyMedium[0x1e];         // +0x0b984
    int32_t m_nEnemyMediumCount;                    // +0x0e594
    CFlyerEnemyLarge m_aEnemyLarge[0x03];           // +0x0e598
    int32_t m_nEnemyLargeCount;                     // +0x0e9d0
    CFlyerBossEntity m_aBoss[0x01];                 // +0x0e9d4
    int32_t m_nBossCount;                           // +0x0eb78
    CFlyerTurretEntity m_aTurret[0x05];             // +0x0eb7c
    int32_t m_nTurretCount;                         // +0x0f270
    CFlyerObstacleEntity m_aObstacle[0x1e];         // +0x0f274
    int32_t m_nObstacleCount;                       // +0x11ac4
    CFlyerHazardEntity m_aHazard[0x0a];             // +0x11ac8
    int32_t m_nHazardCount;                         // +0x126f8
    CFlyerExplosionSmall m_aExplSmall[0x32];        // +0x126fc
    int32_t m_nExplSmallCount;                      // +0x156a4
    CFlyerExplosionLarge m_aExplLarge[0x14];        // +0x156a8
    int32_t m_nExplLargeCount;                      // +0x16cd8
    CFlyerSparkEffect m_aSpark[0x1e];               // +0x16cdc
    int32_t m_nSparkCount;                          // +0x18974
    CFlyerTrailEffect m_aTrail[0x14];               // +0x18978
    int32_t m_nTrailCount;                          // +0x19af8
    CFlyerPowerupEntity m_aPowerup[0x0a];           // +0x19afc
    int32_t m_nPowerupCount;                        // +0x1a394
    CFlyerDebrisEntity m_aDebris[0x32];             // +0x1a398
    int32_t m_nDebrisCount;                         // +0x1d660
    CFlyerCloudEffect m_aCloud[0x1e];               // +0x1d664
    int32_t m_nCloudCount;                          // +0x1f2fc
    CFlyerPickupEffect m_aPickup[0x14];             // +0x1f300
    int32_t m_nPickupCount;                         // +0x20430
    CFlyerBannerEffect m_aBanner[0x05];             // +0x20434
    int32_t m_nBannerCount;                         // +0x20970
    int32_t m_nActiveProjectiles;                   // +0x20974
    int32_t m_nActiveEnemies;                       // +0x20978
    int32_t m_nActiveEffects;                       // +0x2097c
    int32_t m_nActiveHazards;                       // +0x20980
    int32_t m_nWaveCounter;                         // +0x20984
    int32_t m_nScoreTotal;                          // +0x20988
    int32_t m_nComboCount;                          // +0x2098c
    int32_t m_nStageFlags;                          // +0x20990

    CFlyerEntityPool();
};

CFlyerEntityPool::CFlyerEntityPool() {
    m_nPowerupCount = 0;
    m_nEnemySmallCount = 0;
    m_nEnemyMediumCount = 0;
    m_nEnemyLargeCount = 0;
    m_nBossCount = 0;
    m_nTurretCount = 0;
    m_nProjBasicCount = 0;
    m_nProjHeavyCount = 0;
    m_nObstacleCount = 0;
    m_nHazardCount = 0;
    m_nExplSmallCount = 0;
    m_nSparkCount = 0;
    m_nExplLargeCount = 0;
    m_nTrailCount = 0;
    m_nBannerCount = 0;
    m_nWaveCounter = 0;
    m_nScoreTotal = 0;
    m_nComboCount = 0;
    m_nStageFlags = 0;
    m_nDebrisCount = 0;
    m_nCloudCount = 0;
    m_nActiveProjectiles = 0;
    m_nActiveEnemies = 0;
    m_nPickupCount = 0;
    m_nActiveEffects = 0;
    m_nActiveHazards = 0;
}
