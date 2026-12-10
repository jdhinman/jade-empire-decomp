// Function: je_crt_00500060
// Address:  0x00500060 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:48:07.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500060
/*
 * Notes:
 * CCreatureModelController::LoadModelPart loads either a creature's body model (`0xFF`) or head model (`0xFE`) from an Aurora `CResRef`, re-attaching the head model to the `"SPINBONE3"` bone of the body model whenever both are present.
 * 
 * Parameters and struct layout:
 * - `this` (`CCreatureModelController*`, ECX): creature model controller holding `CModelPart* m_pBodyModel` at `+0x40`, `CAuroraResRef m_cHeadResRef` (16 bytes) at `+0x6C`, and `CModelPart* m_pHeadModel` at `+0x90`.
 * - `cResRef` (`CAuroraResRef`, 16 bytes by value on stack): resource reference identifying the model file to load.
 * - `nPartId` (`uint8_t`, stack arg 2): part selector (`0xFF` = body, `0xFE` = head).
 * 
 * Algorithm and side effects:
 * 1. Dispatches on `nPartId` via `switch`:
 *    - `default`: returns `0`.
 *    - `0xFF`: delegates to `LoadBaseModelPart(cResRef, 0xFF)` (`0x4feea0`), returning `0` on failure. If `m_pHeadModel` is non-null, re-attaches it via `m_pHeadModel->AttachToBone(m_pBodyModel, "SPINBONE3", 0, 3)` (vtable `+0x90`). Extracts the string name via `cResRef.GetResRefStr(szResRef)` (`0x654e70`) and returns `1`.
 *    - `0xFE`: extracts `szResRef` via `GetResRefStr`, instantiates `m_pHeadModel = CreateModelFromResRef(szResRef, "head", 0, 0, 0)` (`0x5b61b0`), returning `0` on failure. Copies `m_cHeadResRef = cResRef` (`0x655020`), attaches `m_pHeadModel` to `m_pBodyModel`'s `"SPINBONE3"` bone, and returns `1`.
 * 
 * Compiler codegen notes:
 * - Declaring `char szResRef[17]` triggers `/GS` protection and combines with the 16-byte hidden sret temporary from `CAuroraResRef::operator=` (which returns by value) to produce `sub esp, 0x28`.
 * - Placing `default: return 0;` before `case 0xFF:` reproduces the exact `sub eax, 0xfe; je; sub eax, 1; je` fallthrough layout.
 */

typedef signed int int32_t;
typedef unsigned char uint8_t;

class CModelPart {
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
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void AttachToBone(CModelPart* pParent, const char* sBoneName, int32_t nArg3, int32_t nFlags);
};

extern "C" CModelPart* __cdecl CreateModelFromResRef(const char* sModelName, const char* sSubType, int32_t nArg3, int32_t nArg4, int32_t nArg5);

struct CAuroraResRef {
    char m_resRef[16];

    void GetResRefStr(char* pOut);
    CAuroraResRef operator=(const CAuroraResRef& rOther);
};

class CCreatureModelBase {
public:
    unsigned char m_pad00[0x40];
    CModelPart* m_pBodyModel;
    unsigned char m_pad44[0x28];
    CAuroraResRef m_cHeadResRef;
    unsigned char m_pad7C[0x14];
    CModelPart* m_pHeadModel;

    int32_t LoadBaseModelPart(CAuroraResRef cResRef, uint8_t nPartId);
};

class CCreatureModelController : public CCreatureModelBase {
public:
    int32_t LoadModelPart(CAuroraResRef cResRef, uint8_t nPartId);
};

int32_t CCreatureModelController::LoadModelPart(CAuroraResRef cResRef, uint8_t nPartId) {
    char szResRef[17];

    switch (nPartId) {
    default:
        return 0;

    case 0xFF:
        if (!LoadBaseModelPart(cResRef, 0xFF)) {
            return 0;
        }
        if (m_pHeadModel) {
            m_pHeadModel->AttachToBone(m_pBodyModel, "SPINBONE3", 0, 3);
        }
        cResRef.GetResRefStr(szResRef);
        return 1;

    case 0xFE:
        cResRef.GetResRefStr(szResRef);
        m_pHeadModel = CreateModelFromResRef(szResRef, "head", 0, 0, 0);
        if (!m_pHeadModel) {
            return 0;
        }
        m_cHeadResRef = cResRef;
        m_pHeadModel->AttachToBone(m_pBodyModel, "SPINBONE3", 0, 3);
        return 1;
    }
}
