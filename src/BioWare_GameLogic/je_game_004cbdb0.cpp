// Function: je_game_004cbdb0
// Address:  0x004cbdb0 (1013 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:43:50.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004cbdb0
/*
 * Notes:
 * CCreature::UpdateChiHeal (0x004cbdb0, 1,013 bytes, BioWare_GameLogic.cpp) drives per-frame Chi Heal channeling for a creature in Jade Empire's combat and resource subsystem.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit __thiscall CCreature* this (esi):
 *   - +0x000: vtable (slot +0x0e0 GetMaxHP() returning unsigned int; slot +0x13c GetStats() returning CCreatureStats* with m_fHealRate at +0x68 and m_fChiCostRatio at +0x6c)
 *   - +0x008: CObjectId m_ObjId (4-byte handle with self-assignment-checked copy constructor)
 *   - +0x1f8: CSoundPlayer m_SoundPlayer
 *   - +0x470: float m_fCurrentHP; +0x478: float m_fCurrentChi
 *   - +0x518: int m_bChiHealActive (visual/status effect active flag)
 *   - +0x544: float m_fAccumHeal; +0x548: float m_fAccumChi (fractional per-frame accumulators)
 *   - +0x588: int m_bIsPlayer (controls low-Chi HUD warning)
 *   - +0x678: CInputTracker m_Input (queried via IsButtonHeld(5))
 *   - +0x6a4: int m_nHealSoundId; +0x6bc: int m_bAudioLoopActive
 * - Global CClientApp* g_pClientApp (+0x20 float m_fDeltaTime) and g_pChiHealSoundName.
 * 
 * Algorithm & Side Effects:
 * - If heal input button 5 is not held, removes Chi Heal effect 0x0a when m_bChiHealActive is set, clears m_bChiHealActive, and returns.
 * - Otherwise computes fHealStep = m_fDeltaTime * ((float)GetMaxHP() * (m_fHealRate * 0.01f)) and fChiStep = m_fChiCostRatio * fHealStep.
 * - When (int)m_fCurrentChi > 0, (unsigned int)(int)m_fCurrentHP < GetMaxHP(), !IsIncapacitated(), and (float)GetCurrentHPInt() >= 1.0f, adds fHealStep/fChiStep to m_fAccumHeal/m_fAccumChi. Once both accumulators reach >= 1.0f, floors both via FloorFloat, proportionally clamps fWholeHeal when (float)GetCurrentChiInt() < fWholeChi so the creature never spends more Chi than available, applies SetHP/SetChi/UpdateHealDisplay, subtracts the spent amounts, and applies looping effect 0x0a (duration 0xffff) if not yet active.
 * - When channeling cannot continue, stops action 5 (blend 2.0f), clears heal display (0.0f), and for players with (int)m_fCurrentChi <= 0 displays HUD message (type 0x0e, StrRef 0x1bb42) and applies cooldown/warning effect 0xb4 if absent. Finally starts the looping Chi Heal audio when m_bAudioLoopActive == 0.
 * 
 * Codegen Details:
 * - MSVC 7.1 /O2 /EHsc with 0x1c local frame and 2 SEH states: state 0 guards temporary CHudMessage (vtable setup + virtual empty dtor) around Display(), and state 1 guards the temporary CExoString passed to CSoundPlayer::PlayLoop(). Separate locals fDeltaTime, fChiRatio, and fNum reproduce exact x87 operand ordering (fmul st, st(1) + fstp st(0) and fmul before fdiv).
 */

extern const char* g_pChiHealSoundName;

extern float __cdecl FloorFloat(float fVal);

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pStr);
    ~CExoString();
};

struct CObjectId
{
    unsigned int m_nId;

    CObjectId(const CObjectId& rhs)
    {
        if (this != &rhs)
        {
            m_nId = rhs.m_nId;
        }
    }
};

extern void __cdecl ApplyCreatureEffect(int nEffectId, CObjectId objId, int nArg2, int nDuration, int nArg4, int nArg5, int nArg6);
extern int __cdecl HasCreatureEffect(CObjectId objId, int nEffectId, int nFlag);
extern void __cdecl RemoveCreatureEffect(CObjectId objId, int nEffectId, int nFlag);

struct CClientApp
{
    int m_pad00[8];
    float m_fDeltaTime; // +0x20
};

extern CClientApp* g_pClientApp;

struct CCreatureStats
{
    int m_pad00[26];
    float m_fHealRate;     // +0x68
    float m_fChiCostRatio; // +0x6c
};

struct CInputTracker
{
    int IsButtonHeld(int nButton);
};

struct CSoundPlayer
{
    void PlayLoop(int* pHandle, const CExoString& sName, int nArg2, float fArg3, int nArg4);
};

class CCreature;

struct CHudMessage
{
    CHudMessage() {}
    virtual ~CHudMessage() {}
    void Display(CCreature* pCreature, int nType, unsigned int nStrRef);
};

class CCreature
{
public:
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual void VStub31();
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void VStub35();
    virtual void VStub36();
    virtual void VStub37();
    virtual void VStub38();
    virtual void VStub39();
    virtual void VStub40();
    virtual void VStub41();
    virtual void VStub42();
    virtual void VStub43();
    virtual void VStub44();
    virtual void VStub45();
    virtual void VStub46();
    virtual void VStub47();
    virtual void VStub48();
    virtual void VStub49();
    virtual void VStub50();
    virtual void VStub51();
    virtual void VStub52();
    virtual void VStub53();
    virtual void VStub54();
    virtual void VStub55();
    virtual unsigned int GetMaxHP(); // +0xe0 (56 * 4 = 0xe0)
    virtual void VStub57();
    virtual void VStub58();
    virtual void VStub59();
    virtual void VStub60();
    virtual void VStub61();
    virtual void VStub62();
    virtual void VStub63();
    virtual void VStub64();
    virtual void VStub65();
    virtual void VStub66();
    virtual void VStub67();
    virtual void VStub68();
    virtual void VStub69();
    virtual void VStub70();
    virtual void VStub71();
    virtual void VStub72();
    virtual void VStub73();
    virtual void VStub74();
    virtual void VStub75();
    virtual void VStub76();
    virtual void VStub77();
    virtual void VStub78();
    virtual CCreatureStats* GetStats(); // +0x13c (79 * 4 = 0x13c)

    int m_pad04;
    CObjectId m_ObjId;          // +0x08
    int m_pad0c[123];           // +0x0c..+0x1f8
    CSoundPlayer m_SoundPlayer; // +0x1f8 (1 byte, padded)
    int m_pad1fc[157];          // +0x1fc..+0x470
    float m_fCurrentHP;         // +0x470
    int m_pad474;
    float m_fCurrentChi;        // +0x478
    int m_pad47c[39];           // +0x47c..+0x518
    int m_bChiHealActive;       // +0x518
    int m_pad51c[10];           // +0x51c..+0x544
    float m_fAccumHeal;         // +0x544
    float m_fAccumChi;          // +0x548
    int m_pad54c[15];           // +0x54c..+0x588
    int m_bIsPlayer;            // +0x588
    int m_pad58c[59];           // +0x58c..+0x678
    CInputTracker m_Input;      // +0x678
    int m_pad67c[10];           // +0x67c..+0x6a4
    int m_nHealSoundId;         // +0x6a4
    int m_pad6a8[5];            // +0x6a8..+0x6bc
    int m_bAudioLoopActive;     // +0x6bc

    int IsIncapacitated();
    int GetCurrentHPInt();
    int GetCurrentChiInt();
    void SetHP(float fHP, int nFlag);
    void SetChi(float fChi, int nFlag);
    void UpdateHealDisplay(float fAmount);
    void StopAction(int nAction, int nArg1, int nArg2, float fArg3);
    void UpdateChiHeal();
};

void CCreature::UpdateChiHeal()
{
    if (m_Input.IsButtonHeld(5))
    {
        float fRate = GetStats()->m_fHealRate;
        float fHealPerSec = (float)GetMaxHP() * (fRate * 0.01f);
        float fDeltaTime = g_pClientApp->m_fDeltaTime;
        float fHealStep = fDeltaTime * fHealPerSec;
        float fChiRatio = GetStats()->m_fChiCostRatio;
        float fChiStep = fChiRatio * fHealStep;

        if ((int)m_fCurrentChi > 0 && (unsigned int)(int)m_fCurrentHP < GetMaxHP() && !IsIncapacitated() && (float)GetCurrentHPInt() >= 1.0f)
        {
            m_fAccumHeal += fHealStep;
            m_fAccumChi += fChiStep;

            if (m_fAccumHeal >= 1.0f && m_fAccumChi >= 1.0f)
            {
                float fWholeHeal = FloorFloat(m_fAccumHeal);
                float fWholeChi = FloorFloat(m_fAccumChi);
                if ((float)GetCurrentChiInt() < fWholeChi)
                {
                    float fAvailChi = (float)GetCurrentChiInt();
                    float fNum = fAvailChi * fWholeHeal;
                    fWholeHeal = FloorFloat(fNum / fWholeChi);
                    fWholeChi = fAvailChi;
                }
                SetHP((float)GetCurrentHPInt() + fWholeHeal, 0);
                SetChi((float)GetCurrentChiInt() - fWholeChi, 0);
                UpdateHealDisplay(fWholeHeal);
                m_fAccumHeal -= fWholeHeal;
                m_fAccumChi -= fWholeChi;
            }

            if (m_bChiHealActive == 0)
            {
                ApplyCreatureEffect(0xa, m_ObjId, 3, 0xffff, 1, 0, 1);
                m_bChiHealActive = 1;
            }
        }
        else
        {
            StopAction(5, 0, -1, 2.0f);
            UpdateHealDisplay(0.0f);

            if ((int)m_fCurrentChi <= 0 && m_bIsPlayer != 0)
            {
                CHudMessage().Display(this, 0xe, 0x1bb42);
                if (!HasCreatureEffect(m_ObjId, 0xb4, 1))
                {
                    ApplyCreatureEffect(0xb4, m_ObjId, 1, -1, 1, 0, 1);
                }
            }
        }

        if (m_bAudioLoopActive == 0)
        {
            m_SoundPlayer.PlayLoop(&m_nHealSoundId, g_pChiHealSoundName, -1, -1.0f, 0);
        }
    }
    else
    {
        if (m_bChiHealActive != 0)
        {
            RemoveCreatureEffect(m_ObjId, 0xa, 0);
            m_bChiHealActive = 0;
        }
    }
}
