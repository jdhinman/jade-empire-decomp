// Function: je_game_0047d8b0
// Address:  0x0047d8b0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:43:04.228Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d8b0
/*
 * Notes:
 * Function: CNWVirtualMachineCommands::ExecuteCommandLocationSpawn(int nCommandId, int nParameters)
 * Subsystem: NWScript Virtual Machine / Location & Area Action Commands
 * 
 * Role: Implements an NWScript VM command that pops a CScriptLocation engine structure (type 2), an integer event/action type, and an optional third integer parameter (when nParameters == 3), resolves the target area object from the location's area ID, invokes SpawnAtLocation if the object passes the AsAreaObject() check, and deletes the popped CScriptLocation.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CNWVirtualMachineCommands.
 * - nCommandId (int), nParameters (int): VM dispatch arguments (2 or 3 script args).
 * - Global g_pGameApp (0x0076c924):
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine (StackPopEngineStructure at 0x00694bd0, StackPopInteger at 0x006948f0).
 *   - +0xa0: CClientExoApp* m_pClientApp (GetGameObject at 0x00461950).
 * - CScriptLocation: unsigned int m_nAreaId at +0x18, non-virtual destructor ~CScriptLocation() at 0x005e5400.
 * - CGameObject: virtual AsAreaObject() at vtable +0x2c, SpawnAtLocation(...) at 0x00444b60.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nExtraParam = 0 and pops pRawLoc (type 2), nEventType, and optionally nExtraParam (if nParameters == 3); returns -100 (0xffffff9c) on any pop failure.
 * 2. Casts pLoc = (CScriptLocation*)pRawLoc and looks up pArea = GetClientApp()->GetGameObject(pLoc->GetAreaId()).
 * 3. If pArea && pArea->AsAreaObject(), calls pArea->SpawnAtLocation(nEventType, 1, 0, pLoc, 0, nExtraParam).
 * 4. Deletes pLoc (~CScriptLocation + operator delete) and returns 0.
 * 
 * Compiler Notes:
 * Popping into void* pRawLoc before casting to CScriptLocation* pLoc allows MSVC 7.1 to allocate pLoc in edi (shrink-wrapped past the pop guards) and omit a NULL check before delete pLoc, while GetClientApp() + GetAreaId() reproduces the exact eax/ecx/edx scheduling and dead-parameter slot overlap at [esp+0x1c].
 */

struct CObjectID {
    unsigned int m_nId;
    CObjectID(unsigned int nId) : m_nId(nId) {}
};

struct CScriptLocation {
    unsigned char m_pad00[0x18];
    unsigned int m_nAreaId;
    CObjectID GetAreaId() const { return CObjectID(m_nAreaId); }

    ~CScriptLocation();
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual CGameObject* AsAreaObject();

    void SpawnAtLocation(int nEventType, int bFlagA, int nParamB, CScriptLocation* pLoc, int nParamC, int nExtraParam);
};

struct CClientExoApp {
    CGameObject* GetGameObject(const CObjectID& oid);
};

struct CVirtualMachine {
    int StackPopInteger(int* pOut);
    int StackPopEngineStructure(int nStructType, void** ppOut);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;
    CClientExoApp* GetClientApp() { return m_pClientApp; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandLocationSpawn(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandLocationSpawn(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nExtraParam = 0;
    void* pRawLoc;
    int nEventType;

    if (!pVM->StackPopEngineStructure(2, &pRawLoc)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nEventType)) {
        return -100;
    }
    if (nParameters == 3 && !pVM->StackPopInteger(&nExtraParam)) {
        return -100;
    }

    CScriptLocation* pLoc = (CScriptLocation*)pRawLoc;
    CGameObject* pArea = g_pGameApp->GetClientApp()->GetGameObject(pLoc->GetAreaId());
    if (pArea && pArea->AsAreaObject()) {
        pArea->SpawnAtLocation(nEventType, 1, 0, pLoc, 0, nExtraParam);
    }

    delete pLoc;
    return 0;
}
