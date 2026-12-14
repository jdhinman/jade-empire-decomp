// Function: je_game_00485430
// Address:  0x00485430 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:41:38.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485430
/*
 * Notes:
 * Subsystem & Role:
 * Aurora NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandGetLastAttacker`). Sibling to `0x485250`: resolves `OBJECT_SELF` (`m_oidObjectSelf`), checks whether it is a creature object (type 9), reads the creature's secondary combat/attacker object ID at offset `+0x478`, and pushes it (or `OBJECT_INVALID = 0xFFFFFFFF`) onto the VM stack.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`): `CNWVirtualMachineCommands` instance; `m_oidObjectSelf` resides at `+0x08`.
 * - `nCommandId`, `nParameters`: unused stack arguments (`ret 0x8`).
 * - `g_pAppManager` (`0x76C924`):
 *   - `+0x9C`: `CVirtualMachine* m_pVirtualMachine` (`StackPushObject` at `0x694CF0`).
 *   - `+0xA0`: `CGameObjectArray* m_pObjectArray` (`GetGameObjectInternal` at `0x461950`).
 * - `CGameObject`: `m_nObjectId` at `+0x08`; object type extracted via `(m_nObjectId & g_nObjectTypeMask) >> g_nObjectTypeShift` (`0x6E8338` / `0x6E833C`). Virtual slot 15 (`+0x3C`) returns `CCreatureObject*`.
 * - `CCreatureObject`: `m_oidLastAttacker` (`CObjectId`) resides at `+0x478`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `oidResult = 0xFFFFFFFF` (`OBJECT_INVALID`).
 * 2. Looks up `m_oidObjectSelf` in `g_pAppManager->m_pObjectArray`.
 * 3. If the object exists and has type 9 (creature), calls `pObj->AsCreature()` and copies `pCreature->m_oidLastAttacker` via `CObjectId::operator=` (self-assignment guarded) into a local `CObjectId`, updating `oidResult`.
 * 4. Pushes `oidResult` onto the VM stack and returns `0` on success or `-99` (`0xFFFFFF9D`) on failure.
 * 
 * Compiler Codegen Details:
 * - Identical 40-instruction codegen to `0x485250`, differing only in the `CCreatureObject` member offset (`+0x478` vs `+0x474`), with a single shared 4-byte stack slot (`push ecx` / `[esp+0x4]`) for `oidSelf` and `oidTmp`.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId(unsigned int nId) : m_nId(nId) {}

    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

extern unsigned int g_nObjectTypeMask;
extern unsigned int g_nObjectTypeShift;

struct CCreatureObject {
    unsigned char m_pad00[0x478];
    CObjectId m_oidLastAttacker;
};

class CGameObject {
public:
    unsigned char m_pad04[0x04];
    unsigned int m_nObjectId;

    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14();
    virtual CCreatureObject* AsCreature();
};

class CGameObjectArray {
public:
    CGameObject* GetGameObjectInternal(const CObjectId& oid);
};

class CVirtualMachine {
public:
    int StackPushObject(unsigned int oid);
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
    unsigned char m_pad00[0x08];
    CObjectId m_oidObjectSelf;

    int ExecuteCommandGetLastAttacker(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetLastAttacker(int nCommandId, int nParameters) {
    unsigned int oidResult = 0xFFFFFFFF;
    CGameObject* pObj;
    {
        CObjectId oidSelf = m_oidObjectSelf;
        CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
        pObj = pArray->GetGameObjectInternal(oidSelf);
    }
    if (pObj != 0 && ((pObj->m_nObjectId & g_nObjectTypeMask) >> g_nObjectTypeShift) == 9) {
        CCreatureObject* pCreature = pObj->AsCreature();
        CObjectId oidTmp;
        oidTmp = pCreature->m_oidLastAttacker;
        oidResult = oidTmp.m_nId;
    }
    if (!g_pAppManager->m_pVirtualMachine->StackPushObject(oidResult)) {
        return -99;
    }
    return 0;
}
