// Function: je_anim_0056e070
// Address:  0x0056e070 (519 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:05.249Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056e070
/*
 * Notes:
 * AnimationSkeleton::sub_0056e070 (__thiscall, 1 int32_t stack arg nRow, ret 0x4, 0x10 local frame with MSVC /EHsc SEH states 0..3) reloads the skeleton metadata record stored at AnimationSkeleton+0xff8 (SkeletonAnimInfo*, size 0x1c bytes). It first deletes any existing SkeletonAnimInfo (destroying its 12-byte string member at +0x8 and freeing the 0x1c block) and allocates a fresh SkeletonAnimInfo with m_bValid (+0x00) initialized to 0 in its constructor body after default-constructing m_sName (+0x08). If nRow < 0, the function returns immediately leaving the freshly cleared record attached at this+0xff8. Otherwise it inspects a global table-selector flag and heap-allocates a 0x84-byte C2DA instance passing an implicitly constructed 16-byte AnimResRef by value directly on the outgoing stack plus flag 0. If Load2DArray() fails or nRow >= C2DA::m_table.GetNumRows() (virtual slot +0x8 on embedded subobject at C2DA+0x1c), the temporary C2DA is deleted via its virtual deleting destructor (vtable slot 0) and the function returns early without marking the record valid. For valid rows, a stack-allocated 12-byte localized string (SEH state 3) is populated by reading column 1 as a TLK string reference (defaulting to 0 via the inlined GetINTEntry ternary, whose short-lived output variable coalesces onto the dead nRow parameter slot [esp+0x30]) and calling vtable slot +0xc on the TLK interface at +0x1c of the table returned by the global app provider. Finally, it stores nRow at m_pInfo+0x04, column 12 flags (defaulting to 0) at m_pInfo+0x14, copies the localized name into m_pInfo+0x08, sets m_pInfo+0x00 to 1, invokes AnimationSkeleton::RefreshSkeleton() (sub_0056db20), deletes the C2DA, and destroys the local string. Modders editing the corresponding 2DA columns (col 1 StrRef, col 12 integer flags) should ensure nRow is strictly less than the 2DA row count and non-negative, as out-of-range indices leave m_pInfo->m_bValid == 0.
 */

#include "je_common.h"

struct ExoString12 {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
    ExoString12();
    ~ExoString12();
    ExoString12& operator=(const ExoString12& other);
};

struct AnimResRef {
    char m_resRef[16];
    AnimResRef(const char* name);
};

struct SkeletonAnimInfo {
    int32_t m_bValid;
    int32_t m_nRow;
    ExoString12 m_sName;
    int32_t m_nFlags;
    int32_t m_nReserved;

    SkeletonAnimInfo() {
        m_bValid = 0;
    }
};

struct C2DATable {
    virtual ~C2DATable();
    virtual void VFunc1();
    virtual int32_t GetNumRows();
};

struct C2DA {
    virtual ~C2DA();
    uint8_t m_pad04[0x18];
    C2DATable m_table;
    uint8_t m_pad20[0x64];

    C2DA(AnimResRef resRef, int32_t bLoaded);
    int32_t Load2DArray();
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pValue);
    int32_t GetIntOrZero(int32_t nRow, int32_t nCol) {
        int32_t nVal;
        return GetINTEntry(nRow, nCol, &nVal) ? nVal : 0;
    }
};

struct TlkInner {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void GetString(int32_t nStrRef, int32_t nFlag, ExoString12* pOut);
};

struct TlkContainer {
    uint8_t m_pad00[0x1c];
    TlkInner m_tlk;
    TlkInner* GetTlk() { return &m_tlk; }
};

struct TlkProvider {
    TlkContainer* GetTlkTable();
};

struct AppHolder {
    TlkProvider* m_pProvider;
};

extern int32_t g_bUseAltTable;
extern AppHolder* g_pAppHolder;

struct AnimationSkeleton {
    uint8_t m_pad00[0xff8];
    SkeletonAnimInfo* m_pInfo;

    void RefreshSkeleton();
    void sub_0056e070(int32_t nRow);
};

void AnimationSkeleton::sub_0056e070(int32_t nRow) {
    delete m_pInfo;
    m_pInfo = new SkeletonAnimInfo();
    if (nRow < 0) {
        return;
    }

    C2DA* p2DA;
    if (g_bUseAltTable) {
        p2DA = new C2DA("table_a", 0);
    } else {
        p2DA = new C2DA("table_b", 0);
    }

    if (!p2DA->Load2DArray()) {
        delete p2DA;
        return;
    }
    if (nRow >= p2DA->m_table.GetNumRows()) {
        delete p2DA;
        return;
    }

    ExoString12 sTemp;
    int32_t nStrRef = p2DA->GetIntOrZero(nRow, 1);
    g_pAppHolder->m_pProvider->GetTlkTable()->GetTlk()->GetString(nStrRef, 1, &sTemp);

    m_pInfo->m_nRow = nRow;
    m_pInfo->m_nFlags = p2DA->GetIntOrZero(nRow, 12);
    m_pInfo->m_sName = sTemp;
    m_pInfo->m_bValid = 1;
    RefreshSkeleton();
    delete p2DA;
}
