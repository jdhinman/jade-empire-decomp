// Function: je_game_004d9c50
// Address:  0x004d9c50 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:45:22.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d9c50
/*
 * Notes:
 * Resource-name getter (`CAIObjectWrapper::GetResourceName`) in `BioWare_GameLogic.cpp`, invoked by the AI subsystem to retrieve a `CExoString` representation of an underlying object's primary `CResRef`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): `CAIObjectWrapper*`, holding `CAIObjectBase* m_pObject` at offset `+0x00`.
 * - Hidden sret (`[esp+4]` before prologue, `[esp+0xc]` after `push ecx` + `push esi`): pointer to caller-allocated `CExoString` (12 bytes: `char* m_sString`, `unsigned int m_nBufferLength`, `int m_nTag`), returned in `eax`.
 * - `CAIObjectBase`: virtual `GetResRef(int nIndex)` at vtable offset `+0xc0` (slot 48) returning `CResRef*`.
 * - `CResRef`: 16-byte resource reference with `GetResRefStr()` copying into a static null-terminated buffer and returning `const char*`.
 * 
 * Algorithm & Edge Cases:
 * Calls `m_pObject->GetResRef(0)`. If a non-null `CResRef*` is returned, converts it via `CResRef::GetResRefStr()` and constructs the returned `CExoString` with `CExoString(const char*)`. If null, constructs an empty `CExoString()` via the default constructor. Assumes `m_pObject` is non-null.
 * 
 * Compiler Codegen:
 * Because `CExoString` has a non-trivial destructor under `/EHsc`, MSVC 7.1 reserves a 4-byte stack flag (`push ecx`, zero-initialized at `[esp+0x8]`) to track sret construction without needing an `fs:0` SEH frame, saves `esi` for the sret pointer, and emits parallel `ret 0x4` epilogues for both branches.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nTag;

    CExoString();
    CExoString(const char* pSource);
    ~CExoString();
};

struct CResRef {
    char m_resRef[16];

    const char* GetResRefStr();
};

class CAIObjectBase {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual CResRef* GetResRef(int nIndex) = 0;
};

class CAIObjectWrapper {
public:
    CAIObjectBase* m_pObject;

    CExoString GetResourceName();
};

CExoString CAIObjectWrapper::GetResourceName() {
    CResRef* pResRef = m_pObject->GetResRef(0);
    if (pResRef != 0) {
        return CExoString(pResRef->GetResRefStr());
    }
    return CExoString();
}
