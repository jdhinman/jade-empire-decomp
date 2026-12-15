// Function: je_game_0047d980
// Address:  0x0047d980 (336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:17:17.643Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d980
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandPlayVisualEffect (BioWare_GameLogic.cpp, VA 0x0047d980) implements NWScript command index 209 (dispatch table offset 0x344), spawning an attached visual effect on a game object.
 * 
 * Parameters & Layout:
 * - __thiscall (int nCommandId, int nParameters), ret 0x8 (this unused).
 * - Global CServerExoApp* (0x76c924): m_pVirtualMachine at +0x9c, m_pGameObjectArray at +0xa0.
 * - Pops 2 or 3 arguments via CVirtualMachine: target OBJECT_ID (StackPopObject, 0x694ca0), VFX ID (StackPopInteger, 0x6948f0), and optional 3rd integer flag when nParameters == 3 (default 0). Any pop failure returns VM error -100 (0xffffff9c).
 * 
 * Behavior & Side Effects:
 * - Resolves oidObject via CGameObjectArray::GetGameObject (0x461950). If non-null and vtable slot 33 (+0x84, GetVisualEffectController) is non-null, creates two 12-byte CExoString("Root") locals and calls CGameObject::VisualEffect_Create (0x46f050) with (nVfxId, 1, 0, 0, nExtraFlag, -1, sTarget, sSource, CVector(0,0,0)). Returns 0 even if object lookup fails.
 * 
 * Codegen:
 * - SEH frame (0x30 locals) tracks EH states 0..1 for the two named CExoString locals, avoiding esi ctor-return caching. Inlining GetObjectArray()->GetGameObject(oidObject) aligns the eax/edx scratch phase and reuses the dead nParameters slot (+0x48).
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolIndex;

    CExoString(const char* szSource);
    ~CExoString();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pObjectId);
    int StackPopInteger(int* pInteger);
};

class CVisualEffectController;

class CGameObject {
public:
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
    virtual void VFunc32();
    virtual CVisualEffectController* GetVisualEffectController();

    void VisualEffect_Create(
        int nVfxId,
        int bAttach,
        int nUnknown1,
        int nUnknown2,
        int nFlag,
        int nDuration,
        const CExoString& sTargetNode,
        const CExoString& sSourceNode,
        const CVector& vOffset
    );
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const unsigned long& oidObject);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pGameObjectArray;

    CGameObjectArray* GetObjectArray() {
        return m_pGameObjectArray;
    }

    CGameObject* GetGameObject(unsigned long oidObject) {
        return GetObjectArray()->GetGameObject(oidObject);
    }
};

extern CServerExoApp* g_pServerExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandPlayVisualEffect(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandPlayVisualEffect(int nCommandId, int nParameters) {
    unsigned long oidObject;
    int nVfxId;
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    int nExtraFlag = 0;

    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nVfxId)) {
        return -100;
    }
    if (nParameters == 3) {
        if (!pVM->StackPopInteger(&nExtraFlag)) {
            return -100;
        }
    }

    CGameObject* pObject = g_pServerExoApp->GetGameObject(oidObject);
    if (pObject != 0 && pObject->GetVisualEffectController() != 0) {
        CExoString sSource("Root");
        CExoString sTarget("Root");
        pObject->VisualEffect_Create(
            nVfxId,
            1,
            0,
            0,
            nExtraFlag,
            -1,
            sTarget,
            sSource,
            CVector(0.0f, 0.0f, 0.0f)
        );
    }

    return 0;
}
