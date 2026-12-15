// Function: je_crt_0050dff0
// Address:  0x0050dff0 (437 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:38:49.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050dff0
/*
 * Notes:
 * Effect list handler method CNWSEffectListHandler::OnApplyDebugPrintEffect(CNWSObject* pObject, CGameEffect* pEffect) that finds the first matching active effect on a creature and draws a debug overlay line showing its type, row ID, and remaining duration.
 * 
 * Parameters & Key Offsets:
 * - __thiscall(CNWSObject* pObject, CGameEffect* pEffect), ret 0x8. Always returns g_nEffectResultOk (0x6f4e70).
 * - CNWSObject vtable +0x18 AsNWSCreature(); CNWSCreature vtable +0x80 GetEffectList().
 * - CEffectList: +0x10 m_nCount. CGameEffect: +0x8 uint16_t m_nType, +0xa uint16_t m_nDurationType (low 3 bits compared against globals at 0x6f5608 and 0x6f5614), +0xd8 int32_t m_nRowId.
 * - CClientExoApp (0x76c924): +0xd0 CWorldTimer* m_pWorldTimer.
 * 
 * Algorithm & Side Effects:
 * - Validates pObject, pObject->AsNWSCreature(), and pEffect; scans the creature's effect list for the first effect matching either the requested integer filter type or temporary/equipped duration flags.
 * - Fetches expiry time via GetExpiryTime (0x50faa0) and current world time via GetWorldTime (0x4a5b40), computes remaining seconds as (float)(nExpTime - nCurTime) / (float)g_nTicksPerSecond (unsigned uint32_t to float conversions), formats "Effect %d Row %d Time %f" into a local CExoStringFull, draws it at (5, 5) with scale 0.5f via 0x5e4e30, and breaks.
 * 
 * Codegen:
 * - Single return unifies the epilogue; declaring nCurDay/nCurTime after caching pTimer places their zero stores after the argument pushes for 100% match.
 */

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStringId;

    CExoStringFull();
    ~CExoStringFull();
    const char* CStr();
    void __cdecl Format(const char* szFormat, ...);
};

extern "C" void DrawDebugText(const char* szText, int32_t nX, int32_t nY, float fScale);

struct CGameEffect {
    uint8_t m_pad00[0x8];
    uint16_t m_nType;
    uint16_t m_nDurationType;
    uint8_t m_pad0C[0xd8 - 0xc];
    int32_t m_nRowId;

    int32_t GetInteger(int32_t nIndex);
    void GetExpiryTime(uint32_t* pDay, uint32_t* pTime);
};

struct CEffectList {
    uint8_t m_pad00[0x10];
    int32_t m_nCount;

    CGameEffect* GetEffect(int32_t nIndex);
};

struct CNWSCreature {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual CEffectList* GetEffectList(); // +0x80
};

struct CNWSObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual CNWSCreature* AsNWSCreature(); // +0x18
};

struct CWorldTimer {
    void GetWorldTime(uint32_t* pDay, uint32_t* pTime);
};

struct CClientExoApp {
    uint8_t m_pad00[0xd0];
    CWorldTimer* m_pWorldTimer;
};

extern CClientExoApp* g_pAppManager;
extern uint16_t g_nEffectDurTemporary;
extern uint16_t g_nEffectDurEquipped;
extern uint32_t g_nTicksPerSecond;
extern int32_t g_nEffectResultOk;

class CNWSEffectListHandler {
public:
    int32_t OnApplyDebugPrintEffect(CNWSObject* pObject, CGameEffect* pEffect);
};

int32_t CNWSEffectListHandler::OnApplyDebugPrintEffect(CNWSObject* pObject, CGameEffect* pEffect) {
    if (pObject != 0 && pObject->AsNWSCreature() != 0 && pEffect != 0) {
        CNWSCreature* pCreature = pObject->AsNWSCreature();
        int32_t nFilterType = pEffect->GetInteger(0);
        int32_t nCount = pCreature->GetEffectList()->m_nCount;

        for (int32_t i = 0; i < nCount; ++i) {
            CGameEffect* pCur = pCreature->GetEffectList()->GetEffect(i);
            if ((pEffect->GetInteger(0) > 0 && pEffect->m_nType == nFilterType) ||
                (pCur->m_nDurationType & 7) == g_nEffectDurTemporary ||
                (pCur->m_nDurationType & 7) == g_nEffectDurEquipped)
            {
                uint32_t nExpDay = 0;
                uint32_t nExpTime = 0;
                pCur->GetExpiryTime(&nExpDay, &nExpTime);

                CWorldTimer* pTimer = g_pAppManager->m_pWorldTimer;
                uint32_t nCurDay = 0;
                uint32_t nCurTime = 0;
                pTimer->GetWorldTime(&nCurDay, &nCurTime);

                float fRemaining = (float)(nExpTime - nCurTime) / (float)g_nTicksPerSecond;
                int32_t nType = pCur->m_nType;
                int32_t nRow = pCur->m_nRowId;
                CExoStringFull sMsg;
                sMsg.Format("Effect %d Row %d Time %f", nType, nRow, fRemaining);
                DrawDebugText(sMsg.CStr(), 5, 5, 0.5f);
                break;
            }
        }
    }
    return g_nEffectResultOk;
}
