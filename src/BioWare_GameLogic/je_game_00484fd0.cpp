// Function: je_game_00484fd0
// Address:  0x00484fd0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:19:02.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484fd0
/*
 * Notes:
 * NWScript VM command handler (`CVirtualMachineCmds::ExecuteCommandGetAreaResRef(int32_t nCommandId, int32_t nParameters)`) in `BioWare_GameLogic.cpp`.
 * 
 * Algorithm & behavior:
 * 1. Caches `CVirtualMachine*` from `g_pServerExoApp->m_pVirtualMachine` (`0x0076C924` + `0x9C`) and default-constructs a local 12-byte `CExoString sResRef` (EH unwind state 0).
 * 2. Copies the script owner object ID from `this->m_oidObjectRunScriptFor` (`+0x08`) into a local `uint32_t oid` and resolves the `CGameObject*` via `g_pServerExoApp->GetObjectArray()->GetGameObject(oid)` (`+0xA0`, `0x00461950`).
 * 3. If the object exists and its virtual downcast `AsAreaObject()` (vtable slot 31, offset `+0x7C`) returns non-null, extracts the area's `CResRef` at `+0x60` via `GetResRef()->GetResRefStr()` (`0x00654EA0`) and assigns the C-string to `sResRef` (`0x006537B0`).
 * 4. Pushes `sResRef` onto the VM stack via `CVirtualMachine::StackPushString(sResRef)` (`0x00694B40`), destroys `sResRef`, restores the SEH chain, and returns `-99` (`0xFFFFFF9D`, VM stack error) on non-zero failure or `0` on success.
 * 
 * Codegen note: Accessing `m_pObjectArray` via inline `GetObjectArray()` matches the `edx`/`eax` register selection, and returning `&m_resRef` via inline `GetResRef()` emits `lea ecx, [eax+0x60]` instead of `mov ecx, eax; add ecx, 0x60`.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szSource);
};

class CResRef {
public:
    char m_resRef[16];
    const char* GetResRefStr();
};

class CAreaObject {
public:
    uint8_t m_pad00[0x60];
    CResRef m_resRef;

    CResRef* GetResRef() {
        return &m_resRef;
    }
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual CAreaObject* AsAreaObject();
};

class CVirtualMachine {
public:
    int32_t StackPushString(const CExoString& sValue);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() {
        return m_pObjectArray;
    }
};

extern CServerExoApp* g_pServerExoApp;

class CVirtualMachineCmds {
public:
    uint8_t m_pad00[0x8];
    uint32_t m_oidObjectRunScriptFor;

    int32_t ExecuteCommandGetAreaResRef(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCmds::ExecuteCommandGetAreaResRef(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    CExoString sResRef;
    uint32_t oid = m_oidObjectRunScriptFor;
    CGameObject* pObj = g_pServerExoApp->GetObjectArray()->GetGameObject(oid);
    if (pObj != 0 && pObj->AsAreaObject() != 0) {
        sResRef = pObj->AsAreaObject()->GetResRef()->GetResRefStr();
    }
    if (pVM->StackPushString(sResRef) != 0) {
        return -99;
    }
    return 0;
}
