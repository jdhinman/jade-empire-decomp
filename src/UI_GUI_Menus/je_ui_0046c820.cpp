// Function: je_ui_0046c820
// Address:  0x0046c820 (339 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:13:42.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046c820
/*
 * Notes:
 * Subsystem & Purpose: CStyleDescriptor::LoadWeaponDefinition() (je_ui_0046c820, VA 0x0046c820, 339 bytes, cstyledescriptor.cpp) synchronizes a combat style's cached right-hand and left-hand weapon slot descriptors against its current 2DA/definition fields before CStyleDescriptor::LoadWeapon() (0x0046c980) materializes the 3D weapon models and attachments.
 * 
 * Calling Convention & Stack Frame: __thiscall member function with `this` in ECX (saved in ESI), 0 stack arguments (plain ret), returning `int` (always 1) in EAX. Allocates a 0x28-byte local frame protected by a VC7.1 /GS stack cookie at [esp+0x2c] (triggered by the 16-byte char[16] buffer in CResRef): [esp+0x08..0x17] holds the reused 16-byte hidden sret temporary for value-returning CResRef::operator=, and [esp+0x18..0x2b] holds the 20-byte local CWeaponSlotInfo slotDef.
 * 
 * Struct Layout & Callees: On CStyleDescriptor: +0x90 m_nRightHandWeaponCount (int), +0x94 m_sRightHandWeaponModel (CExoString, 12B), +0xa0 m_nLeftHandWeaponCount (int), +0xa4 m_sLeftHandWeaponModel (CExoString, 12B), +0xc8 m_pWeaponRefCount (int*), +0xcc m_pRightHandModels (CWeaponModel*, virtual dtor at vtable +0x04), +0xd0 m_pRightHandAttachments (CWeaponAttachment*, virtual dtor at vtable +0x00), +0xd4 m_pLeftHandModels, +0xd8 m_pLeftHandAttachments, +0xdc m_RightHandSlot (20B CWeaponSlotInfo: +0x00 CResRef m_resModel, +0x10 int m_nCount), +0xf0 m_LeftHandSlot. Calls CResRef::CResRef() (0x00654d20), CResRef::operator=(const CExoString&) (0x006550e0), CResRef::operator==(const CResRef&) (0x00654f60), CStyleDescriptor::FreeWeapon() (0x0046c780), CResRef::operator=(const CResRef&) (0x00655020), and operator delete (0x006b2306) for zero-count array cookies. Called by 0x0046d5e0, 0x0046daa0, 0x0049d090, 0x004ebfd0.
 * 
 * Edge Cases & Invariants: Only updates a slot if its (resModel, count) changed OR its corresponding model array pointer is null. When the new count is <= 0, right-hand weapons are released via FreeWeapon() (decrementing the shared refcount), while left-hand weapon model and attachment arrays are directly vector-deleted and nulled.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR-, writing `if (slotDef.m_nCount > 0) { slot = slotDef; } else { cleanup(); slot = slotDef; }` (duplicating the struct assignment in both branches instead of hoisting it after the if) triggers VC7.1's tail-merging pass, which hoists `lea ecx, [esp+0x8]` before `push eax` at both CResRef::operator= call sites (L32 and L89), achieving an exact 103/103 instruction match.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;
};

class CResRef {
public:
    char m_resRef[16];
    CResRef();
    int operator==(const CResRef& other) const;
    CResRef operator=(const CResRef& other);
    CResRef operator=(const CExoString& sName);
};

struct CWeaponSlotInfo {
    CResRef m_resModel;
    int m_nCount;

    int operator==(const CWeaponSlotInfo& other) const {
        return (m_resModel == other.m_resModel) && (m_nCount == other.m_nCount);
    }
};

class CWeaponModel {
public:
    virtual void VFunc00();
    virtual ~CWeaponModel();
};

class CWeaponAttachment {
public:
    virtual ~CWeaponAttachment();
};

class CStyleDescriptor {
public:
    unsigned char m_pad00[0x90];
    int m_nRightHandWeaponCount;
    CExoString m_sRightHandWeaponModel;
    int m_nLeftHandWeaponCount;
    CExoString m_sLeftHandWeaponModel;
    unsigned char m_padB0[0x18];
    int* m_pWeaponRefCount;
    CWeaponModel* m_pRightHandModels;
    CWeaponAttachment* m_pRightHandAttachments;
    CWeaponModel* m_pLeftHandModels;
    CWeaponAttachment* m_pLeftHandAttachments;
    CWeaponSlotInfo m_RightHandSlot;
    CWeaponSlotInfo m_LeftHandSlot;

    void FreeWeapon();
    int LoadWeaponDefinition();
};

int CStyleDescriptor::LoadWeaponDefinition() {
    CWeaponSlotInfo slotDef;

    slotDef.m_nCount = m_nRightHandWeaponCount;
    slotDef.m_resModel = m_sRightHandWeaponModel;
    if (!(slotDef == m_RightHandSlot) || m_pRightHandModels == 0) {
        if (slotDef.m_nCount > 0) {
            m_RightHandSlot = slotDef;
        } else {
            FreeWeapon();
            m_RightHandSlot = slotDef;
        }
    }

    slotDef.m_nCount = m_nLeftHandWeaponCount;
    slotDef.m_resModel = m_sLeftHandWeaponModel;
    if (!(slotDef == m_LeftHandSlot) || m_pLeftHandModels == 0) {
        if (slotDef.m_nCount > 0) {
            m_LeftHandSlot = slotDef;
        } else {
            delete[] m_pLeftHandModels;
            m_pLeftHandModels = 0;
            delete[] m_pLeftHandAttachments;
            m_pLeftHandAttachments = 0;
            m_LeftHandSlot = slotDef;
        }
    }

    return 1;
}
