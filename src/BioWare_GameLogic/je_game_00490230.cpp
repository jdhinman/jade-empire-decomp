// Function: je_game_00490230
// Address:  0x00490230 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:16:44.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490230
/*
 * Notes:
 * Implements an NWScript virtual machine command handler in CNWVirtualMachineCommands that plays a named sound on the currently executing script object (OBJECT_SELF). It first constructs a local CExoString guarded by SEH state 0 and pops the sound name argument from the global VM stack via CVirtualMachine::StackPopString. On stack underflow or type error, it destroys the string and returns -100 (0xffffff9c). Otherwise, it reads the current object ID from this+0x08 into a local variable and resolves the CGameObject pointer through the global object array at g_pGameApp+0xa0. It then invokes the object virtual validation check at vtable offset +0x70; if non-zero, it calls the object sound playback method with the popped CExoString and channel -1. Finally, it destroys the local string and returns 0. Modders can hook this handler to log, mute, or remap scripted PlaySound calls.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pString);
};

class CGameObject {
public:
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
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual int32_t IsValidTarget();

    void PlaySoundByName(const CExoString& sSound, int32_t nChannel);
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(uint32_t* pObjectId);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CGameApp* g_pGameApp;
inline CGameApp* GetGameApp() { return g_pGameApp; }

class CNWVirtualMachineCommands {
public:
    uint32_t m_pad00[2];
    uint32_t m_nCurrentObjectId;

    uint32_t GetCurrentObjectId() const { return m_nCurrentObjectId; }
    int32_t ExecuteCommandPlaySound(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandPlaySound(int32_t nCommandId, int32_t nParameters) {
    CExoString sSound;
    CVirtualMachine* pVM = GetGameApp()->m_pVM;
    if (!pVM->StackPopString(&sSound)) {
        return -100;
    }
    uint32_t nObjId = GetCurrentObjectId();
    CGameObject* pObj = g_pGameApp->GetObjectArray()->GetGameObject(&nObjId);
    if (pObj->IsValidTarget()) {
        pObj->PlaySoundByName(sSound, -1);
    }
    return 0;
}
