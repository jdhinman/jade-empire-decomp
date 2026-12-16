// Function: je_game_00483090
// Address:  0x00483090 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:22:37.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483090
/*
 * Notes:
 * Subsystem: BioWare Jade Empire NWScript Virtual Machine Spatial Query Commands (`CVirtualMachineCommands::ExecuteCommandGetDistanceToObject(int, int)`). Function je_game_00483090 (VA 0x00483090, 352 bytes) implements the NWScript `GetDistanceToObject` command, popping a target object ID from the VM stack, resolving both the executing script object (`OBJECT_SELF`) and the target object via `CObjectStorage::GetGameObject`, verifying that both are positioned objects residing in the same `CGameArea`, computing their 3D Euclidean distance, and pushing the resulting float onto the VM stack (or `-1.0f` if either object is invalid, unpositioned, or in a different area).
 * 
 * ABI & Register Mapping: `__thiscall` with 2 stack arguments (`nCommandId`, `nNumParameters`; callee cleans 8 bytes via `ret 0x8`) and 32-bit int status return in EAX (`0` on success, `-100` / `0xFFFFFF9C` on stack underflow, `-99` / `0xFFFFFF9D` on stack overflow). Frame size is `sub esp, 0x38` holding `pSelfObj` (`[esp+0x8]`), shared slot `oidSelf_tmp` / `pOtherObj` (`[esp+0xc]`), `fDistance` (`[esp+0x10]`, initialized to `0xBF800000` = `-1.0f`), `oidTarget` (`[esp+0x14]`), `oidTarget_tmp` (`[esp+0x18]`), `vOtherPos` (`[esp+0x1c..0x24]`), `vSelfPos` (`[esp+0x28..0x30]`), and `vDelta` (`[esp+0x34..0x3c]`). `this` enters in ECX and is saved in ESI (later reused to hold `pSelfArea`); EDI caches `g_pAppManager->m_pVirtualMachine` across the entire function.
 * 
 * Struct Layouts & Callees: `CVirtualMachineCommands` holds `int m_nObjectSelfValid` at `+0x04` and `uint32_t m_oidObjectSelf` at `+0x08`. `CAppManager` (`g_pAppManager`) holds `CVirtualMachine* m_pVirtualMachine` at `+0x9C` and `CClientExoApp* m_pClient` (`CObjectStorage*`) at `+0xA0`. `CGameObject` exposes virtual `AsPositionedObject()` at vtable slot 23 (`+0x5C`), `GetPosition()` (`je_game_004123d0`), and `GetArea()` (`je_game_004d8180`). Other callees: `je_crt_00694ca0` (`CVirtualMachine::StackPopObject`), `je_game_004610b0` (`CObjectStorage::GetGameObject`), `je_render_005c09a0` (`ComputeVectorLength` returning x87 `ST(0)`), and `je_crt_006949c0` (`CVirtualMachine::StackPushFloat`).
 * 
 * Algorithm & Edge Cases: Pops `oidTarget` (returning `-100` on failure). Only if `m_nObjectSelfValid == 1`, resolves `m_oidObjectSelf` -> `pSelfObj`, confirms `AsPositionedObject() != NULL`, caches `vSelfPos` and `pSelfArea`, resolves `oidTarget` -> `pOtherObj`, confirms `pOtherObj != NULL` and `AsPositionedObject() != NULL`, checks `pOtherObj->GetArea() == pSelfArea`, and computes `fDistance = ComputeVectorLength(&(vOtherPos - vSelfPos))`. Always pushes `fDistance` (default `-1.0f` if any check failed) and returns `0` or `-99` via branchless `neg/sbb/and 0x63/add -99`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Combining `CAppManager::GetClient()` inline accessor with `GetGameObject(const int& oid, CGameObject**)` (matching sibling `je_game_00482df0`) creates a POD temporary at `[esp+0xc]` for `m_oidObjectSelf` that is automatically released at the statement semicolon and reused by `pOtherObj`, scheduling `mov [esp+0xc], edx` before `mov ecx, [eax+0xa0]` at L22-L23 while preserving `pop edi; mov eax, 0xffffff9c` at L13-L14 for a 100% 103/103 instruction match.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

extern "C" float ComputeVectorLength(SVector3* pVec);

class CGameArea;

class CGameObject {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual CGameObject* AsPositionedObject(); // +0x5C (slot 23)

    SVector3* GetPosition();
    CGameArea* GetArea();
};

class CClientExoApp {
public:
    uint8_t GetGameObject(const int& oid, CGameObject** ppObject);
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pObjectId);
    int StackPushFloat(float fValue);
};

class CAppManager {
public:
    uint32_t m_pad00[0x9C / 4];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CClientExoApp* m_pClient;           // +0xA0
    CClientExoApp* GetClient() { return m_pClient; }
};

extern CAppManager* g_pAppManager;
extern uint8_t g_nObjectLookupOk;

class CVirtualMachineCmdImplementer {
public:
    uint32_t m_pad00;
    int m_nObjectSelfValid; // +0x04
    uint32_t m_oidObjectSelf; // +0x08

    int ExecuteCommandGetDistanceToObject(int nCommandId, int nNumParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetDistanceToObject(int nCommandId, int nNumParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fDistance = -1.0f;
    uint32_t oidTarget;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    if (m_nObjectSelfValid == 1) {
        CGameObject* pSelfObj;
        if (g_pAppManager->GetClient()->GetGameObject(m_oidObjectSelf, &pSelfObj) == g_nObjectLookupOk) {
            if (pSelfObj->AsPositionedObject() != 0) {
                SVector3 vSelfPos = *pSelfObj->GetPosition();
                CGameArea* pSelfArea = pSelfObj->GetArea();

                CGameObject* pOtherObj;
                if (g_pAppManager->GetClient()->GetGameObject(oidTarget, &pOtherObj) == g_nObjectLookupOk) {
                    if (pOtherObj != 0 && pOtherObj->AsPositionedObject() != 0) {
                        SVector3 vOtherPos = *pOtherObj->GetPosition();
                        if (pOtherObj->GetArea() == pSelfArea) {
                            SVector3 vDelta;
                            vDelta.x = vOtherPos.x - vSelfPos.x;
                            vDelta.y = vOtherPos.y - vSelfPos.y;
                            vDelta.z = vOtherPos.z - vSelfPos.z;
                            fDistance = ComputeVectorLength(&vDelta);
                        }
                    }
                }
            }
        }
    }

    if (!pVM->StackPushFloat(fDistance)) {
        return -99;
    }
    return 0;
}
