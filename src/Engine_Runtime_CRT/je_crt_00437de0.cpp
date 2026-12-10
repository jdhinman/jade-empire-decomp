// Function: je_crt_00437de0
// Address:  0x00437de0 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:14:23.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437de0
/*
 * Notes:
 * CCombatController::CanExecuteMove (0x00437de0, 319 bytes) validates whether a combatant can perform a specific move within its active fighting style by verifying move indices and checking Chi, Focus, and Health resource requirements.
 * 
 * Parameters:
 * - this (CCombatController*, ecx): Combat controller holding m_pOwner (+0x04, CCombatOwner* with vtable GetCurrentStyleId at +0x11C and m_objectId at +0x08).
 * - nMoveIndex (int32_t): Zero-based index into the style's CMoveTable.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bCanExecute = 1 and queries m_pOwner->GetCurrentStyleId() via vtable slot +0x11C.
 * 2. Resolves the global style database via g_pAppManager (0x0076c924) -> m_pRulesSub (+0xAC) -> m_pStyleSystem (+0x0C) -> m_database (+0x4C). Returns 0 immediately if the database pointer is null, nStyleId >= m_nStyleCount (+0x04), the 0xBC-byte CStyleSlot's m_pMoveTable pointer is null, or nMoveIndex is outside [0, m_nMoveCount).
 * 3. Fetches the move's resource costs via three pDb->GetMoveTable(nStyleId) [0x00423ba0] -> GetMoveRequirements(nMoveIndex) [0x00436700] queries: m_nMinChi (+0x18), m_nMinFocus (+0x1C), and m_nMinHealth (+0x24).
 * 4. Checks Chi (m_pOwner->GetCurrentChi() [0x00404e40] < nMinChi), then Focus (if bCanExecute && nMinFocus > 0, caches pOwner = m_pOwner; if GetCurrentFocus() [0x00423d40] < nMinFocus, calls DisplayInsufficientResourceMessage(0xB4, pOwner->m_objectId, 1, -1, 1, 0, 1) [0x00504c20] and sets bCanExecute = 0), then Health (if bCanExecute && nMinHealth > 0 && GetCurrentHealth() [0x00436a10] < nMinHealth, sets bCanExecute = 0). Returns bCanExecute.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 /O2 /G7 (Pentium 4 tuning): indexing the 0xBC-byte CStyleSlot array expands to lea edx,[edi+edi*2]; shl edx,4; sub edx,edi; mov eax,[eax+edx*4]. Caching pRules aligns scratch register phase, caching pOwner in the Focus branch binds esi/ebx cleanly, and the CExoObjectId self-assignment-guarded copy constructor inlines before pushing 0xB4.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoObjectId {
    uint32_t m_nId;

    CExoObjectId(const CExoObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

struct CMoveRequirements {
    uint8_t m_pad00[0x18];
    int32_t m_nMinChi;
    int32_t m_nMinFocus;
    uint8_t m_pad20[0x04];
    int32_t m_nMinHealth;
};

class CMoveTable {
public:
    uint8_t m_pad00[0x04];
    int32_t m_nMoveCount;

    CMoveRequirements* GetMoveRequirements(int32_t nMoveIndex);
};

struct CStyleSlot {
    CMoveTable* m_pMoveTable;
    uint8_t m_pad04[0xB8];
};

class CStyleDatabase {
public:
    CStyleSlot* m_pStyles;
    uint32_t m_nStyleCount;

    CMoveTable* GetMoveTable(uint32_t nStyleId);
};

struct CStyleSystem {
    uint8_t m_pad00[0x4C];
    CStyleDatabase m_database;
};

struct CRulesSubSystem {
    uint8_t m_pad00[0x0C];
    CStyleSystem* m_pStyleSystem;
};

struct CAppManager {
    uint8_t m_pad00[0xAC];
    CRulesSubSystem* m_pRulesSub;
};

extern CAppManager* g_pAppManager;

void __cdecl DisplayInsufficientResourceMessage(int32_t nMsgId, CExoObjectId targetId, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7);

class CCombatOwner {
public:
    uint8_t m_pad04[0x04];
    CExoObjectId m_objectId;

    virtual void VFunc000();
    virtual void VFunc004();
    virtual void VFunc008();
    virtual void VFunc00C();
    virtual void VFunc010();
    virtual void VFunc014();
    virtual void VFunc018();
    virtual void VFunc01C();
    virtual void VFunc020();
    virtual void VFunc024();
    virtual void VFunc028();
    virtual void VFunc02C();
    virtual void VFunc030();
    virtual void VFunc034();
    virtual void VFunc038();
    virtual void VFunc03C();
    virtual void VFunc040();
    virtual void VFunc044();
    virtual void VFunc048();
    virtual void VFunc04C();
    virtual void VFunc050();
    virtual void VFunc054();
    virtual void VFunc058();
    virtual void VFunc05C();
    virtual void VFunc060();
    virtual void VFunc064();
    virtual void VFunc068();
    virtual void VFunc06C();
    virtual void VFunc070();
    virtual void VFunc074();
    virtual void VFunc078();
    virtual void VFunc07C();
    virtual void VFunc080();
    virtual void VFunc084();
    virtual void VFunc088();
    virtual void VFunc08C();
    virtual void VFunc090();
    virtual void VFunc094();
    virtual void VFunc098();
    virtual void VFunc09C();
    virtual void VFunc0A0();
    virtual void VFunc0A4();
    virtual void VFunc0A8();
    virtual void VFunc0AC();
    virtual void VFunc0B0();
    virtual void VFunc0B4();
    virtual void VFunc0B8();
    virtual void VFunc0BC();
    virtual void VFunc0C0();
    virtual void VFunc0C4();
    virtual void VFunc0C8();
    virtual void VFunc0CC();
    virtual void VFunc0D0();
    virtual void VFunc0D4();
    virtual void VFunc0D8();
    virtual void VFunc0DC();
    virtual void VFunc0E0();
    virtual void VFunc0E4();
    virtual void VFunc0E8();
    virtual void VFunc0EC();
    virtual void VFunc0F0();
    virtual void VFunc0F4();
    virtual void VFunc0F8();
    virtual void VFunc0FC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual uint32_t GetCurrentStyleId();

    int32_t GetCurrentChi();
    int32_t GetCurrentFocus();
    int32_t GetCurrentHealth();
};

class CCombatController {
public:
    uint8_t m_pad00[0x04];
    CCombatOwner* m_pOwner;

    int32_t CanExecuteMove(int32_t nMoveIndex);
};

int32_t CCombatController::CanExecuteMove(int32_t nMoveIndex) {
    int32_t bCanExecute = 1;
    uint32_t nStyleId = m_pOwner->GetCurrentStyleId();
    CRulesSubSystem* pRules = g_pAppManager->m_pRulesSub;
    CStyleDatabase* pDb = &pRules->m_pStyleSystem->m_database;

    if (!pDb || nStyleId >= pDb->m_nStyleCount) {
        return 0;
    }

    CMoveTable* pTable = pDb->m_pStyles[nStyleId].m_pMoveTable;
    if (!pTable || nMoveIndex < 0 || nMoveIndex >= pTable->m_nMoveCount) {
        return 0;
    }

    int32_t nMinChi = pDb->GetMoveTable(nStyleId)->GetMoveRequirements(nMoveIndex)->m_nMinChi;
    int32_t nMinFocus = pDb->GetMoveTable(nStyleId)->GetMoveRequirements(nMoveIndex)->m_nMinFocus;
    int32_t nMinHealth = pDb->GetMoveTable(nStyleId)->GetMoveRequirements(nMoveIndex)->m_nMinHealth;

    if (nMinChi > 0 && m_pOwner->GetCurrentChi() < nMinChi) {
        bCanExecute = 0;
    }
    if (bCanExecute && nMinFocus > 0) {
        CCombatOwner* pOwner = m_pOwner;
        if (pOwner->GetCurrentFocus() < nMinFocus) {
            DisplayInsufficientResourceMessage(0xB4, pOwner->m_objectId, 1, -1, 1, 0, 1);
            bCanExecute = 0;
        }
    }
    if (bCanExecute && nMinHealth > 0 && m_pOwner->GetCurrentHealth() < nMinHealth) {
        bCanExecute = 0;
    }

    return bCanExecute;
}
