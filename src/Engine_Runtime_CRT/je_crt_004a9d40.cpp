// Function: je_crt_004a9d40
// Address:  0x004a9d40 (1340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:10.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a9d40
/*
 * Notes:
 * Jade Empire: Special Edition per-frame update method `PlaceableObject::sub_004a9d40` (VA 0x004A9D40, 1340 bytes, 343 instructions, `__thiscall` with 0 stack args, `Engine_Runtime_CRT.cpp`). After invoking `BaseUpdate()` (`je_game_004d81f0`), it drives seven distinct object subsystems in sequence: (1) Periodic animation trigger (`+0x534` active flag, `+0x538` float accumulator): once the timer exceeds threshold, calls `PlayAnim` (`je_anim_004a95f0`), clears `+0x534` if it returns 1, and resets `+0x538` to 0.0f; otherwise adds frame delta time `[g_pTimeManager+0x20]`. (2) Interactive highlight glow pulsing (`+0x51c` and `+0x508` enable flags, `+0x520` RGB `Vec3`, `+0x52c` direction +1/-1): when enabled, not in cutscene (`[g_pGameApp->m_pWorld+0x1ec] <= 0` unsigned), bit 2 of flags `+0x04` is clear, and player state `+0x588 == 0`, advances RGB uniformly via chained x87 `fst`/`fst`/`fstp` stores, updates model node `0xff` color (vtable `+0x0c` -> `GetAlpha` `+0x118` and `SetColor` `+0x110`), and bounces direction at min/max bounds. Otherwise decays glow toward 0.0f, clamping to zero and resetting direction to +1 when negative. (3) Conditional visual effect lifecycle (`+0x470` flag, `+0x28c != 2`, player stat `+0x998` slot `0x10 > 0`, handle `+0x5a0`): spawns an effect via `SpawnVisualEffect` (`je_game_00503e20`) with an in-place constructed 16-byte `ResRef` (`je_res_00656c00`), position copy `+0x44`, args `(0, -2)`, and zero offset `Vec3`, or destroys `+0x5a0` via `DestroyVisualEffect` (`je_crt_00503cd0`) when inactive. (4) Delayed object spawner (`+0x518` float countdown initialized/reset to `-1.0f`, `+0x458` list with `+0x45c` count): MSVC 2003 optimizes `m_fSpawnTimer != -1.0f` into an integer `cmp` against `0xBF800000` reusing `ebp` for the reset store; when timer expires and count > 0, allocates `new SpawnObj88()` (0x88 bytes via `je_crt_006b27aa`, constructor `je_crt_004581c0`), which introduces the `/EHsc` `fs:0` SEH unwinding frame (`state 0` around construction), then calls `Init` (`je_crt_00458570`) and `Activate` (`je_crt_00458e50`). (5) Player-facing tracking (`+0x598`): computes `player->m_vPos - m_transform.m_vPos`, updates transform facing (`+0x40`, `je_game_00418670`), and pushes orientation (`+0x50`) to `m_model` vtable `+0x38`. (6) Fade-out removal (`+0x3e0`): when node `0xff` alpha equals 0.0f (`fucompp` + `test ah, 0x44; jp`), resets `[+0x4fc]` (`je_anim_004fd830`), removes object ID `&[+0x08]` from world (`je_game_00461740`), and clears `+0x3e0`. (7) Post-update hook: if byte `[+0x514] != 0` and `(m_nFlags & 4) != 0`, invokes virtual method `vfn_b8` (`[vtable+0xb8]`). Using inline `GetModel()` in the glow-decay branch prevents MSVC from hoisting the vtable load across the `< 0.0f` clamp, while inline `GetStats()` and `GetDeltaTime()` match `lea ecx, [eax+0x998]` and `fsubr` scheduling for an exact 343/343 byte-accurate match.
 */

#include "je_common.h"

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vec3 operator-(const Vec3 &a, const Vec3 &b) {
    return Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct ResRef {
    char m_resRef[16];
    ResRef(const char *name);
};

struct TimeManager {
    uint8_t pad00[0x20];
    float m_fDeltaTime;
    float GetDeltaTime() const { return m_fDeltaTime; }
};

struct StatBlock {
    uint32_t m_pad;
    int32_t GetStat(int32_t statId);
};

struct PlayerObject {
    uint8_t pad00[0x44];
    Vec3 m_vPos;
    uint8_t pad50[0x538];
    int32_t m_nField588;
    uint8_t pad58C[0x40c];
    StatBlock m_stats;
    StatBlock *GetStats() { return &m_stats; }
};

struct GameWorld {
    uint8_t pad00[0x1ec];
    uint32_t m_uCutsceneMode;

    PlayerObject *GetPlayer();
    void RemoveObject(uint32_t *objectId);
};

struct GameApp {
    uint8_t pad00[0xa0];
    GameWorld *m_pWorld;
};

struct ModelNode {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8(); virtual void vfn_cc();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8(); virtual void vfn_dc();
    virtual void vfn_e0(); virtual void vfn_e4(); virtual void vfn_e8(); virtual void vfn_ec();
    virtual void vfn_f0(); virtual void vfn_f4(); virtual void vfn_f8(); virtual void vfn_fc();
    virtual void vfn_100(); virtual void vfn_104(); virtual void vfn_108(); virtual void vfn_10c();
    virtual void SetColor(Vec3 color, float alpha, int32_t flag);
    virtual void vfn_114();
    virtual float GetAlpha();
};

struct ModelObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual ModelNode *GetNode(int32_t index);
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void SetOrientation(Vec3 orient);
};

struct TransformBlock {
    uint32_t m_nHeader;
    Vec3 m_vPos;
    Vec3 m_vOrient;

    void SetFacing(const Vec3 &dir);
};

struct DataList458 {
    void *m_pData;
    int32_t m_nCount;
};

struct SubObj4FC {
    void Reset(int32_t flag);
};

struct SpawnObj88 {
    uint8_t m_pad[0x88];

    SpawnObj88();
    void Init(DataList458 *list, Vec3 *pos, Vec3 *orient);
    void Activate();
};

extern TimeManager *g_pTimeManager;
extern GameApp *g_pGameApp;
extern uint32_t g_nAnimParam;
extern const char g_szAnimName[];
extern const char g_szEffectResRef[];
extern float g_fTimerThreshold;
extern float g_fGlowStep;
extern float g_fGlowMax;
extern float g_fGlowMin;

void *SpawnVisualEffect(ResRef resRef, const Vec3 &pos, int32_t arg3, int32_t arg4, Vec3 offset);
void DestroyVisualEffect(void *effect, int32_t flag);

struct PlaceableObject {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4();
    virtual void OnFlag514Update();

    uint32_t m_nFlags;
    uint32_t m_nObjectId;
    uint8_t pad0C[0x34];
    TransformBlock m_transform;
    uint8_t pad5C[0x1d8];
    ModelObject m_model;
    uint8_t pad238[0x54];
    int32_t m_nState28C;
    uint8_t pad290[0x150];
    int32_t m_bFadingOut;
    uint8_t pad3E4[0x74];
    DataList458 m_list458;
    uint8_t pad460[0x10];
    int32_t m_nField470;
    uint8_t pad474[0x88];
    SubObj4FC *m_pSubObj4FC;
    uint8_t pad500[0x8];
    int32_t m_nField508;
    uint8_t pad50C[0x8];
    uint8_t m_bField514;
    uint8_t pad515[0x3];
    float m_fSpawnTimer;
    int32_t m_nField51C;
    Vec3 m_vGlowColor;
    int32_t m_nGlowDir;
    uint32_t pad530;
    int32_t m_nField534;
    float m_fAnimTimer;
    uint8_t pad53C[0x5c];
    int32_t m_nFacePlayer;
    uint32_t pad59C;
    void *m_pVisualEffect;

    ModelObject *GetModel() { return &m_model; }
    void BaseUpdate();
    int32_t PlayAnim(const char *name, uint32_t param, int32_t flag);
    void sub_004a9d40();
};

void PlaceableObject::sub_004a9d40() {
    BaseUpdate();

    if (m_nField534 != 0) {
        if (m_fAnimTimer > g_fTimerThreshold) {
            if (PlayAnim(g_szAnimName, g_nAnimParam, 0) == 1) {
                m_nField534 = 0;
            }
            m_fAnimTimer = 0.0f;
        } else {
            m_fAnimTimer += g_pTimeManager->m_fDeltaTime;
        }
    }

    if (m_nField51C != 0 &&
        m_nField508 != 0 &&
        g_pGameApp->m_pWorld->m_uCutsceneMode <= 0 &&
        (m_nFlags & 4) == 0 &&
        g_pGameApp->m_pWorld->GetPlayer()->m_nField588 == 0)
    {
        m_vGlowColor.y = m_vGlowColor.z = (m_vGlowColor.x += (float)m_nGlowDir * g_fGlowStep);
        m_model.GetNode(0xff)->SetColor(m_vGlowColor, m_model.GetNode(0xff)->GetAlpha(), 1);
        if (m_vGlowColor.x >= g_fGlowMax) {
            m_nGlowDir = -1;
        } else if (m_vGlowColor.x <= g_fGlowMin) {
            m_nGlowDir = 1;
        }
    } else if (m_vGlowColor.x > 0.0f) {
        m_vGlowColor.y = m_vGlowColor.z = (m_vGlowColor.x -= g_fGlowStep);
        if (m_vGlowColor.x >= 0.0f) {
            GetModel()->GetNode(0xff)->SetColor(m_vGlowColor, GetModel()->GetNode(0xff)->GetAlpha(), 1);
        } else {
            m_vGlowColor.x = 0.0f;
            m_vGlowColor.y = 0.0f;
            m_vGlowColor.z = 0.0f;
            GetModel()->GetNode(0xff)->SetColor(m_vGlowColor, GetModel()->GetNode(0xff)->GetAlpha(), 1);
            m_nGlowDir = 1;
        }
    }

    if (m_nField470 != 0 &&
        g_pGameApp->m_pWorld->m_uCutsceneMode <= 0 &&
        (m_nFlags & 4) == 0 &&
        g_pGameApp->m_pWorld->GetPlayer()->m_nField588 == 0 &&
        m_nState28C != 2 &&
        g_pGameApp->m_pWorld->GetPlayer()->GetStats()->GetStat(0x10) > 0)
    {
        if (m_pVisualEffect == 0) {
            Vec3 pos = m_transform.m_vPos;
            m_pVisualEffect = SpawnVisualEffect(g_szEffectResRef, pos, 0, -2, Vec3(0.0f, 0.0f, 0.0f));
        }
    } else if (m_pVisualEffect != 0) {
        DestroyVisualEffect(m_pVisualEffect, 0);
        m_pVisualEffect = 0;
    }

    if (m_fSpawnTimer != -1.0f) {
        m_fSpawnTimer -= g_pTimeManager->GetDeltaTime();
        if (m_fSpawnTimer <= 0.0f && m_list458.m_nCount > 0) {
            SpawnObj88 *obj = new SpawnObj88();
            obj->Init(&m_list458, &m_transform.m_vPos, &m_transform.m_vOrient);
            obj->Activate();
            m_fSpawnTimer = -1.0f;
        }
    }

    if (m_nFacePlayer != 0) {
        Vec3 diff = g_pGameApp->m_pWorld->GetPlayer()->m_vPos - m_transform.m_vPos;
        m_transform.SetFacing(diff);
        m_model.SetOrientation(m_transform.m_vOrient);
    }

    if (m_bFadingOut != 0) {
        if (m_model.GetNode(0xff)->GetAlpha() == 0.0f) {
            m_pSubObj4FC->Reset(0);
            g_pGameApp->m_pWorld->RemoveObject(&m_nObjectId);
            m_bFadingOut = 0;
        }
    }

    if (m_bField514 != 0 && (m_nFlags & 4) != 0) {
        OnFlag514Update();
    }
}
