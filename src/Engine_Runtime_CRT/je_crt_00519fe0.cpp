// Function: je_crt_00519fe0
// Address:  0x00519fe0 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:41:51.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519fe0
/*
 * Notes:
 * Spawns and registers a timed visual/UI effect in Engine_Runtime_CRT.cpp using a duration looked up from 2DA table 0x3b, choosing between widescreen and standard duration columns based on the current display mode.
 * 
 * Parameters & Struct Layout:
 * - this (ECX, __thiscall): CEffectSpawner*; stack args nSourceId, nTableRow, nParam (callee-cleaned via ret 0xc).
 * - CEffectDescriptor (0x58 bytes, non-trivial destructor): m_fDuration at +0x04, m_bActive at +0x14, m_nInstanceId at +0x1c.
 * - CGameApplication::m_pDisplaySettings at +0xa0 -> CDisplaySettings::m_nWidescreenMode (uint32_t) at +0x1f0.
 * 
 * Algorithm & Side Effects:
 * - Constructs a local CEffectDescriptor via BuildDescriptor(nSourceId, nTableRow, nParam).
 * - Queries 2DA table 0x3b for column "DurationWidescreen" if m_nWidescreenMode > 0, or "Duration" otherwise, writing the float result into fDuration.
 * - Stores fDuration and m_bActive = 1 into the descriptor; if m_nInstanceId is 0, allocates a sequential ID from g_nNextEffectId++, then registers the descriptor with g_pEffectRegistry.
 * 
 * Compiler Codegen:
 * - Named local CExoString0C sColumn inside each if/else branch matches the exact SEH state transitions (1 and 2) at [esp+0x78].
 * - Caching CDisplaySettings* pDisplay = g_pGameApp->m_pDisplaySettings shifts MSVC 7.1's scratch register round-robin phase by 1, matching all 76 instructions with zero diffs.
 */

struct CExoString0C
{
    char* m_sString;
    unsigned int m_nLength;
    unsigned int m_nCapacity;

    CExoString0C(const char* pszText);
    ~CExoString0C();
};

struct CEffectDescriptor
{
    int m_nType;
    float m_fDuration;
    int m_pad08[3];
    int m_bActive;
    int m_nFlags;
    int m_nInstanceId;
    int m_pad20[14];

    ~CEffectDescriptor();
};

struct C2DATable
{
    int GetFloatEntry(int nRow, const CExoString0C& sColumn, float* pOutValue);
};

struct C2DATableBank
{
    C2DATable* GetTable(int nTableId);
};

struct C2DAManager
{
    C2DATableBank* m_pTableBank;
};

struct CDisplaySettings
{
    int m_pad[124];
    unsigned int m_nWidescreenMode;
};

struct CGameApplication
{
    int m_pad[40];
    CDisplaySettings* m_pDisplaySettings;
};

struct CEffectRegistry
{
    void RegisterEffect(CEffectDescriptor* pDesc, int nInstanceId);
};

extern C2DAManager* g_p2DAManager;
extern CGameApplication* g_pGameApp;
extern int g_nNextEffectId;
extern CEffectRegistry* g_pEffectRegistry;

struct CEffectRegistrationScope
{
    virtual ~CEffectRegistrationScope() {}
    inline void Register(CEffectDescriptor* pDesc, int nInstanceId)
    {
        g_pEffectRegistry->RegisterEffect(pDesc, nInstanceId);
    }
};

struct CEffectSpawner
{
    CEffectDescriptor BuildDescriptor(int nSourceId, int nTableRow, int nParam);
    void SpawnTimedEffect(int nSourceId, int nTableRow, int nParam);
};

void CEffectSpawner::SpawnTimedEffect(int nSourceId, int nTableRow, int nParam)
{
    CEffectDescriptor desc = BuildDescriptor(nSourceId, nTableRow, nParam);
    C2DATable* pTable = g_p2DAManager->m_pTableBank->GetTable(0x3b);
    float fDuration = 0.0f;
    CDisplaySettings* pDisplay = g_pGameApp->m_pDisplaySettings;
    if (pDisplay->m_nWidescreenMode > 0)
    {
        CExoString0C sColumn("DurationWidescreen");
        pTable->GetFloatEntry(nTableRow, sColumn, &fDuration);
    }
    else
    {
        CExoString0C sColumn("Duration");
        pTable->GetFloatEntry(nTableRow, sColumn, &fDuration);
    }
    desc.m_fDuration = fDuration;
    desc.m_bActive = 1;
    CEffectRegistrationScope scope;
    int nId = desc.m_nInstanceId;
    if (!nId)
        nId = g_nNextEffectId++;
    scope.Register(&desc, nId);
}
