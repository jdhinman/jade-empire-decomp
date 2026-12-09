// Function: je_game_004999d0
// Address:  0x004999d0 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:02:35.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004999d0
/*
 * Notes:
 * Function: CNWVirtualMachineCommands::ExecuteCommandGetCameraObjectPosition(int nCommandId, int nParameters)
 * Subsystem: NWScript Virtual Machine / Camera & World Object Queries
 * 
 * Role: Implements an NWScript VM command that pops an object ID from the script stack, resolves the corresponding world object through CClientExoApp when at least one camera is active, extracts its 3D position vector at +0x58 if it passes the virtual AsWorldObject() (+0x44) cast check, and pushes the resulting Vector (or the zero vector on miss) back onto the VM stack.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CNWVirtualMachineCommands.
 * - nCommandId, nParameters (int): Standard VM command arguments.
 * - Global g_pGameApp (0x0076c924):
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine (StackPopObject at 0x00694ca0, StackPushVector at 0x00694a70).
 *   - +0xa0: CClientExoApp* m_pClientApp (m_nCameraCount at +0x1ec, GetGameObject(const CObjectID&) at 0x00461950).
 * - CGameObject: virtual AsWorldObject() at vtable +0x44, Vector m_vPosition at +0x58.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes Vector vPos(0, 0, 0) and pops nObjId via StackPopObject; returns -100 (0xffffff9c) on underflow.
 * 2. Checks g_pGameApp->GetClientApp()->m_nCameraCount > 0; if true, looks up pObj = GetGameObject(CObjectID(nObjId)).
 * 3. If pObj && pObj->AsWorldObject(), copies pObj->m_vPosition into vPos.
 * 4. Pushes vPos via StackPushVector; returns 0 on success or -99 (0xffffff9d) on push failure.
 * 
 * Compiler Notes:
 * Accessing CClientExoApp through inline CGameApp::GetClientApp() keeps the CSE'd pointer in edx with direct cmp DWORD PTR [edx+0x1ec], 0 and schedules CObjectID(nObjId) at [esp+0xc] before push edx, while the final return uses branchless neg/sbb/and 0x63/add -99.
 */

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CObjectID {
    unsigned int m_nId;
    CObjectID(unsigned int nId) : m_nId(nId) {}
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
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual CGameObject* AsWorldObject();

    unsigned char m_pad04[0x54];
    Vector m_vPosition;
};

struct CClientExoApp {
    unsigned char m_pad000[0x1ec];
    unsigned int m_nCameraCount;

    CGameObject* GetGameObject(const CObjectID& oid);
};

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOut);
    int StackPushVector(Vector v);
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
    int ExecuteCommandGetCameraObjectPosition(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCameraObjectPosition(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    unsigned int nObjId;
    Vector vPos;

    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    if (g_pGameApp->GetClientApp()->m_nCameraCount > 0) {
        CGameObject* pObj = g_pGameApp->GetClientApp()->GetGameObject(CObjectID(nObjId));
        if (pObj && pObj->AsWorldObject()) {
            vPos = pObj->m_vPosition;
        }
    }

    if (!pVM->StackPushVector(vPos)) {
        return -99;
    }

    return 0;
}
