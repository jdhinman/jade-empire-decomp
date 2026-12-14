// Function: je_game_004850f0
// Address:  0x004850f0 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:36:07.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004850f0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandGetLastUsedBy (0x004850f0, 151 B) implements an NWScript VM command that retrieves the last-interacted object ID from the currently executing door or placeable.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Looks up the calling script's owner object (`m_CurrentObjId` at `this + 0x08`), dispatches on its decoded object type (4 = door, 9 = placeable), reads the stored `CObjectId` field, and pushes it onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CNWSVirtualMachineCommands` with `m_CurrentObjId` at `+0x08`.
 * - `nCommandId`, `nParameters`: unused stack parameters cleaned via `ret 0x8`.
 * - `CGameObject::m_nObjId` (`+0x08`): masked with `0xf8000000` and shifted right by `0x1b` (27) to extract the 5-bit object type.
 * - `CGameObject::AsDoor()` (vtable `+0x24`), `CNWSDoor::m_LastUserId` (`+0x190`).
 * - `CGameObject::AsPlaceable()` (vtable `+0x3c`), `CNWSPlaceable::m_LastUserId` (`+0x424`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResultId = 0xffffffff` (invalid object ID) and resolves `pObj = GetObjectById(&idSelf)`.
 * 2. If `pObj != 0`, extracts `nType`; for type `4` (door) assigns `idSelf = pObj->AsDoor()->m_LastUserId`, and for type `9` (placeable) assigns `idSelf = pObj->AsPlaceable()->m_LastUserId`, updating `nResultId`.
 * 3. Pushes `nResultId` via `StackPushObject` and returns `0` on success or `-99` (`0xffffff9d`) on failure.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` inlines `CObjectId::operator=` with its self-assignment check (`lea ecx, [esp+0x8]; cmp ecx, eax; je`), and emits branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` for the return value.
 */

extern unsigned int g_nObjTypeMask;
extern unsigned int g_nObjTypeShift;

struct CObjectId {
    unsigned int m_nBits;

    inline CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nBits = rhs.m_nBits;
        }
        return *this;
    }
};

class CVirtualMachine {
public:
    int StackPushObject(unsigned int nObjId);
};

struct CNWSDoor {
    unsigned char m_pad00[0x190];
    CObjectId m_LastUserId;
};

struct CNWSPlaceable {
    unsigned char m_pad00[0x424];
    CObjectId m_LastUserId;
};

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02();
    virtual void VFunc03(); virtual void VFunc04(); virtual void VFunc05();
    virtual void VFunc06(); virtual void VFunc07(); virtual void VFunc08();
    virtual CNWSDoor* AsDoor();
    virtual void VFunc10(); virtual void VFunc11(); virtual void VFunc12();
    virtual void VFunc13(); virtual void VFunc14();
    virtual CNWSPlaceable* AsPlaceable();

    unsigned char m_pad04[0x04];
    unsigned int m_nObjId;
};

struct CWorldManager {
    CGameObject* GetObjectById(CObjectId* pObjId);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CWorldManager* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CNWSVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    CObjectId m_CurrentObjId;

    int ExecuteCommandGetLastUsedBy(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetLastUsedBy(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    CObjectId idSelf = m_CurrentObjId;
    unsigned int nResultId = 0xffffffff;

    CWorldManager* pWorld = g_pGameApp->m_pWorld;
    CGameObject* pObj = pWorld->GetObjectById(&idSelf);
    if (pObj != 0) {
        unsigned int nType = (pObj->m_nObjId & g_nObjTypeMask) >> g_nObjTypeShift;
        unsigned int nVal;
        if (nType == 4) {
            CObjectId* pId = &pObj->AsDoor()->m_LastUserId;
            nVal = (&idSelf != pId) ? pId->m_nBits : idSelf.m_nBits;
            nResultId = nVal;
        } else if (nType == 9) {
            CObjectId* pId = &pObj->AsPlaceable()->m_LastUserId;
            nVal = (&idSelf != pId) ? pId->m_nBits : idSelf.m_nBits;
            nResultId = nVal;
        }
    }

    return pVM->StackPushObject(nResultId) ? 0 : -99;
}
