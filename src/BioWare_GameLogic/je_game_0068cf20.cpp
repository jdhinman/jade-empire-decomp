// Function: je_game_0068cf20
// Address:  0x0068cf20 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:07:12.647Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068cf20
/*
 * Notes:
 * CMinigamePlayerCraft::CMinigamePlayerCraft (0x0068cf20, 116 B) in BioWare_GameLogic.cpp is the constructor for a flyer-minigame craft entity that inherits from CMinigameEntityBase (base constructor at 0x0068a1d0) and a non-virtual targeting state mixin, installs its vtable (0x00714588), and initializes its embedded flight state subobject.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CMinigamePlayerCraft* instance (returned in EAX).
 * - +0x000..+0x14f: CMinigameEntityBase (vptr + 0x14c bytes, initialized by 0x0068a1d0).
 * - +0x150..+0x167 (CTargetingMixin): zeroes +0x150, +0x154, +0x158, +0x160, +0x15c and sets +0x164 m_fMaxDistance = 1e9f (0x4e6e6b28).
 * - +0x000: installs derived vtable pointer 0x00714588.
 * - +0x168..+0x18f (CFlightState): zeroes +0x168, +0x16c, +0x170, +0x174, +0x178, +0x188 and sets +0x17c m_fBaseSpeed = 50.0f (0x42480000) and +0x18c m_fMaxSpeed = 72.0f (0x42900000).
 * 
 * Algorithm & Side Effects:
 * - Runs base CMinigameEntityBase::CMinigameEntityBase, initializes the targeting mixin fields (+0x150..+0x164), installs the derived vtable pointer at +0x00, initializes the embedded flight state fields (+0x168..+0x18c), and returns this.
 * 
 * Compiler Codegen & Modding Notes:
 * - Modeling +0x150..+0x164 as a non-polymorphic second base class (CTargetingMixin) and +0x168..+0x18c as an embedded member struct (CFlightState) places the derived vtable store immediately after +0x164 and before +0x168 across all 22 instructions.
 * - Modders tuning flyer-minigame craft handling can adjust the default 50.0f base speed (+0x17c) or 72.0f max speed (+0x18c) constants here.
 */

class CMinigameEntityBase {
public:
    unsigned char m_baseData[0x14c];

    CMinigameEntityBase();
    virtual ~CMinigameEntityBase();
};

struct CTargetingMixin {
    int m_nField150;
    int m_nField154;
    int m_nField158;
    int m_nField15c;
    int m_nField160;
    float m_fMaxDistance;

    CTargetingMixin() {
        m_nField150 = 0;
        m_nField154 = 0;
        m_nField158 = 0;
        m_nField160 = 0;
        m_nField15c = 0;
        m_fMaxDistance = 1000000000.0f;
    }
};

struct CFlightState {
    int m_nField168;
    int m_nField16c;
    int m_nField170;
    int m_nField174;
    int m_nField178;
    float m_fBaseSpeed;
    unsigned char m_pad180[0x8];
    int m_nField188;
    float m_fMaxSpeed;

    CFlightState() {
        m_nField168 = 0;
        m_nField16c = 0;
        m_nField170 = 0;
        m_nField174 = 0;
        m_nField178 = 0;
        m_nField188 = 0;
        m_fBaseSpeed = 50.0f;
        m_fMaxSpeed = 72.0f;
    }
};

class CMinigamePlayerCraft : public CMinigameEntityBase, public CTargetingMixin {
public:
    CFlightState m_flight;

    CMinigamePlayerCraft();
    virtual ~CMinigamePlayerCraft();
};

CMinigamePlayerCraft::CMinigamePlayerCraft() {
}
