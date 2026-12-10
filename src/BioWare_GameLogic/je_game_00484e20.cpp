// Function: je_game_00484e20
// Address:  0x00484e20 (429 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:36:29.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484e20
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's NWScript command implementer (`CVirtualMachineCmdImplementer::ExecuteCommandGetInPersistentObject` in `BioWare_GameLogic.cpp`). Implements both `GetFirstInPersistentObject` (command ID `0x106`) and `GetNextInPersistentObject`, scanning objects in a trigger's area to find the next active object whose position lies inside the trigger's geometry bounds.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CVirtualMachineCmdImplementer*` in `ecx` (preserved in `esi`); `(int nCommandId, int nParameters)` on stack (`ret 0x8`).
 * - `+0x0c` (`m_nPersistentIter`, `int`): persistent area iteration state passed to `GetFirstObjectInArea` (`0x4ad810`) and `GetNextObjectInArea` (`0x4ad850`).
 * - `g_pAppManager` (`0x76c924`): `+0x9c` = `m_pVirtualMachine` (`StackPopObject` `0x694ca0`, `StackPopInteger` `0x6948f0`, `StackPushObject` `0x694cf0`), `+0xa0` = `m_pClientExoApp` (`GetGameObject` `0x461950`).
 * - `CGameObject`: `+0x08` = `m_nObjectId`, vtable `+0x24` `AsTrigger()`, `+0x74` `GetPositionalData()` (asserted at `cgameobject.h:227` if null), `+0xa4` `IsInactiveOrHidden()`.
 * - `CTriggerObject`: vtable `+0x94` `HasActiveGeometry()`, `+0x198` `m_oBounds` tested via `IsPointInside(const Vector3*)` (`0x4fe440`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nTriggerId`, `nObjectTypeFilter`, and (if `nParameters > 2`) `bIncludeInactive`; returns `-100` on any stack pop error.
 * 2. Resolves `pTriggerObj = GetGameObject(&nTriggerId)` and starts or resumes area iteration on `pTriggerObj->GetArea()` (`0x4d8180`) depending on whether `nCommandId == 0x106`.
 * 3. Iterates area objects matching `nObjectTypeFilter`, skipping hidden objects unless `bIncludeInactive != 0`, and checking `pTrigger->HasActiveGeometry()` and `pTrigger->m_oBounds.IsPointInside(&pCandidate->GetPosition())`. Stops at the first match and sets `nResultId = pCandidate->m_nObjectId`.
 * 4. Pushes `nResultId` (`0xFFFFFFFF` if none found) and returns `0` (or `-99` on push failure).
 * 
 * Modding & Codegen Notes:
 * Inlines `CGameObject::GetPosition()` from `cgameobject.h:227` (`0xe3`), emitting the full assert call (`0x6531f0`) when positional data is missing.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct Vector3 {
    float x, y, z;
};

struct CPositionalData {
    unsigned char m_pad00[4];
    Vector3 m_vPosition;
};

class CTriggerBounds {
public:
    int IsPointInside(const Vector3* pvPoint);
};

class CTriggerObject {
public:
    unsigned char m_pad04[0x194];
    CTriggerBounds m_oBounds;

    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual int HasActiveGeometry();

    int IsPointInTrigger(CPositionalData* pPosData) {
        if (HasActiveGeometry()) {
            return m_oBounds.IsPointInside(&pPosData->m_vPosition);
        }
        return 0;
    }
};

class CAreaObject;

class CGameObject {
public:
    unsigned char m_pad04[4];
    unsigned int m_nObjectId;

    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual CTriggerObject* AsTrigger();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual CPositionalData* GetPositionalData();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual int IsInactiveOrHidden();

    CAreaObject* GetArea();
    CPositionalData* GetPositionalDataChecked() {
        if (!GetPositionalData()) {
            g_pExoBase->m_pDebug->Assert(227, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionalData();
    }
};

class CAreaObject {
public:
    CGameObject* GetFirstObjectInArea(int nObjectTypeFilter, int* pnIter);
    CGameObject* GetNextObjectInArea(int nObjectTypeFilter, int* pnIter);
};

class CClientExoAppInternal {
public:
    CGameObject* GetGameObject(unsigned int* pnObjectId);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
    int StackPopObject(unsigned int* pnObjectId);
    int StackPushObject(unsigned int nObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pClientExoApp;
    CClientExoAppInternal* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    unsigned char m_pad00[0xC];
    int m_nPersistentIter;

    int ExecuteCommandGetInPersistentObject(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetInPersistentObject(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nTriggerId = 0xFFFFFFFF;
    unsigned int nResultId = 0xFFFFFFFF;
    int nObjectTypeFilter;
    int bIncludeInactive = 0;

    if (!pVM->StackPopObject(&nTriggerId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nObjectTypeFilter)) {
        return -100;
    }
    if (nParameters > 2) {
        if (!pVM->StackPopInteger(&bIncludeInactive)) {
            return -100;
        }
    }

    unsigned int nLookupId = nTriggerId;
    CGameObject* pTriggerObj = g_pAppManager->GetClientExoApp()->GetGameObject(&nLookupId);
    if (pTriggerObj != 0) {
        CAreaObject* pArea = pTriggerObj->GetArea();
        CGameObject* pCandidate = (nCommandId == 0x106)
            ? pArea->GetFirstObjectInArea(nObjectTypeFilter, &m_nPersistentIter)
            : pArea->GetNextObjectInArea(nObjectTypeFilter, &m_nPersistentIter);
        while (pCandidate != 0) {
            if (bIncludeInactive != 0 || !pCandidate->IsInactiveOrHidden()) {
                if (pTriggerObj->AsTrigger() != 0) {
                    if (pTriggerObj->AsTrigger()->IsPointInTrigger(pCandidate->GetPositionalDataChecked())) {
                        nResultId = pCandidate->m_nObjectId;
                        break;
                    }
                }
            }
            pCandidate = pArea->GetNextObjectInArea(nObjectTypeFilter, &m_nPersistentIter);
        }
    }
    if (!pVM->StackPushObject(nResultId)) {
        return -99;
    }
    return 0;
}
