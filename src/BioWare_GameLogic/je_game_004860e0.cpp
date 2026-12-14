// Function: je_game_004860e0
// Address:  0x004860e0 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:39:01.016Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004860e0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandQueryObjectState`). Pops an object ID from the VM stack, resolves the corresponding `CGameObject` through the global game object array, queries virtual method slot 37 (`+0x94`) to obtain a boolean state, and pushes the resulting 0/1 integer onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, unused): `CNWVirtualMachineCommands` instance.
 * - `nCommandId`, `nParameters` (unused stack arguments, `ret 0x8`).
 * - `g_pAppManager` (`0x76C924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPopObject` at `0x694CA0`, `StackPushInteger` at `0x694940`).
 *   - `+0xA0`: `CGameObjectArray* m_pObjectArray` (`GetGameObject` at `0x461950`).
 * - `CGameObject`: virtual method at vtable offset `+0x94` (slot 37) returns non-zero when the queried object state is active.
 * 
 * Algorithm & Side Effects:
 * 1. Pops `oidObject` via `pVM->StackPopObject(&oidObject)`. Returns `-100` (`0xFFFFFF9C`, VM stack underflow error) on failure.
 * 2. Copies `oidObject` to a local lookup slot `oidTmp` and calls `g_pAppManager->m_pObjectArray->GetGameObject(&oidTmp)`.
 * 3. If the object pointer is non-null, evaluates `nResult = (pObj->QueryObjectState() != 0)` (branchless `neg/sbb/neg`). Otherwise `nResult` remains `0`.
 * 4. Pushes `nResult` via `pVM->StackPushInteger(nResult)` and returns `0` on success or `-99` (`0xFFFFFF9D`, VM stack overflow error) on failure via branchless `neg/sbb/and 0x63/add -99`.
 * 
 * Compiler Codegen Details:
 * - Caching `g_pAppManager->m_pObjectArray` into a local pointer after copying `oidTmp = oidObject` reproduces the exact MSVC scheduling of `mov edx,[esp+8]; mov eax,g_pAppManager; mov [esp+0xc],edx; mov ecx,[eax+0xa0]`.
 */

class CGameObject {
public:
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36();
    virtual int QueryObjectState();
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(unsigned int* pObjectId);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandQueryObjectState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandQueryObjectState(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = 0;
    unsigned int oidObject;
    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    unsigned int oidTmp = oidObject;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetGameObject(&oidTmp);
    if (pObj != 0) {
        nResult = (pObj->QueryObjectState() != 0);
    }
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
