// Function: je_game_004e8220
// Address:  0x004e8220 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:24:51.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8220
/*
 * Notes:
 * Role & Subsystem:
 * CPlayerCreature::GetHenchmanObject resolves a companion/henchman slot index (0..12) on the player creature into its live CGameObject pointer in BioWare's game logic layer (BioWare_GameLogic / cplayercreature.cpp). It rejects static creatures that violate the dynamic-henchman invariant and logs an error.
 * 
 * Parameters & Key Struct Layout:
 * - this (CPlayerCreature*, ecx): Player creature storing SHenchmanSlot m_aHenchmen[13] at +0xa68 (each slot is 140 bytes = 0x8c, with unsigned long m_oidHenchman at +0x00).
 * - nSlot (int): Companion slot index in [0, 12]; out-of-range indices immediately return null.
 * - Global g_pAppManager->GetClientExoApp() (+0xa0): Provides FindObject(unsigned long*) lookup.
 * - Global g_nStaticCreatureFlag (0x20000): Bitmask checked against CGameObject::m_nObjectFlags (+0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 if nSlot < 0 || nSlot >= 13.
 * 2. Resolves pObj = g_pAppManager->GetClientExoApp()->FindObject(&m_aHenchmen[nSlot].m_oidHenchman).
 * 3. If pObj is non-null and (pObj->m_nObjectFlags & g_nStaticCreatureFlag) != 0, logs error 8290 (0x2062) in .\cplayercreature.cpp and returns 0.
 * 4. Otherwise returns pObj.
 * 
 * Compiler Codegen Details:
 * Routing the client lookup through inline CAppManager::GetClientExoApp() causes MSVC 7.1 (/O2) to save this in esi, load g_pAppManager into eax and m_pClientApp into ecx before computing the 140-byte stride ((nSlot * 8 - nSlot) * 5 * 4), matching all 29 instructions with stack_delta == 0.
 */

class CExoErrorHandler {
public:
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;
extern unsigned long g_nStaticCreatureFlag;

class CGameObject {
public:
    int m_nPad0[2];
    unsigned long m_nObjectFlags;
};

class CClientExoApp {
public:
    CGameObject* FindObject(unsigned long* pOid);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientApp;
    CClientExoApp* GetClientExoApp() { return m_pClientApp; }
};

extern CAppManager* g_pAppManager;

struct SHenchmanSlot {
    unsigned long m_oidHenchman;
    int m_nPad4[34];
};

class CPlayerCreature {
public:
    int m_nPad0[666];
    SHenchmanSlot m_aHenchmen[13];

    CGameObject* GetHenchmanObject(int nSlot);
};

CGameObject* CPlayerCreature::GetHenchmanObject(int nSlot) {
    if (nSlot < 0 || nSlot >= 13) {
        return 0;
    }
    CGameObject* pObj = g_pAppManager->GetClientExoApp()->FindObject(&m_aHenchmen[nSlot].m_oidHenchman);
    if (pObj != 0 && (pObj->m_nObjectFlags & g_nStaticCreatureFlag) != 0) {
        g_pExoBase->m_pErrorHandler->LogError(8290, ".\\cplayercreature.cpp", "GetHenchmanObject: Trying to use a static creature with reserved henchman tag! Henchman should only be dynamic!");
        return 0;
    }
    return pObj;
}
