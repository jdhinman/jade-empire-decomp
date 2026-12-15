// Function: je_crt_0051e900
// Address:  0x0051e900 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:26:21.274Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e900
/*
 * Notes:
 * Role & Subsystem:
 * CGuiElement::LoadChildStruct(void* pParent, CResGFF* pResGFF, CResStruct* pParentStruct, const CExoStringEx* psFieldName) (Engine_Runtime_CRT.cpp, called from UI layout loading in UI_GUI_Menus.cpp) attaches a GUI element to its parent container and initializes it from a named child GFF struct if present.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 4 stack arguments: pParent at [ESP+0x04], pResGFF at [ESP+0x08], pParentStruct at [ESP+0x0C], psFieldName at [ESP+0x10] on entry; callee cleans 16 bytes via ret 0x10).
 * - CGuiElement: vtable pointer at +0x00 (with virtual LoadFromGffStruct(CResGFF*, CResStruct*) at vtable offset +0x38, slot 14); void* m_pParent at offset +0x28.
 * - CResStruct: 4-byte handle storing uint32_t m_nStructIndex, default-initialized to 0xFFFFFFFF (invalid struct sentinel).
 * - CExoStringEx::CStr() const: returns the underlying C-string pointer (or "" if m_sString is NULL).
 * - CResGFF::GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* sFieldLabel): resolves a named child GFF struct and returns non-zero on success.
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Default-constructs a local CResStruct childStruct (m_nStructIndex = 0xFFFFFFFF) and stores pParent into m_pParent. Calls pResGFF->GetStructFromStruct(&childStruct, pParentStruct, psFieldName->CStr()). If the named child struct exists, dispatches the virtual LoadFromGffStruct(pResGFF, &childStruct) to populate the element; otherwise leaves the element with m_pParent assigned and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) allocates 4 bytes via push ecx for childStruct and saves this in ESI and pResGFF in EDI. Because C++ evaluates function arguments right-to-left, psFieldName->CStr() is called first, leaving EAX ready to push immediately before pushing pParentStruct and &childStruct into CResGFF::GetStructFromStruct.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
};

struct CResStruct {
    uint32_t m_nStructIndex;

    CResStruct() : m_nStructIndex(0xFFFFFFFF) {}
};

struct CResGFF {
    int GetStructFromStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* sFieldLabel);
};

struct CGuiElement {
    unsigned char m_pad04[0x24];
    void* m_pParent;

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
    virtual void LoadFromGffStruct(CResGFF* pResGFF, CResStruct* pStruct);

    void LoadChildStruct(void* pParent, CResGFF* pResGFF, CResStruct* pParentStruct, const CExoStringEx* psFieldName);
};

void CGuiElement::LoadChildStruct(void* pParent, CResGFF* pResGFF, CResStruct* pParentStruct, const CExoStringEx* psFieldName) {
    CResStruct childStruct;
    m_pParent = pParent;
    if (pResGFF->GetStructFromStruct(&childStruct, pParentStruct, psFieldName->CStr())) {
        LoadFromGffStruct(pResGFF, &childStruct);
    }
}
