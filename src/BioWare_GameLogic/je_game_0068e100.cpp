// Function: je_game_0068e100
// Address:  0x0068e100 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:41:28.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e100
/*
 * Notes:
 * CAuroraGuiListControl::CAuroraGuiListControl (BioWare_GameLogic.cpp, 0x0068e100) is the default constructor for a 0x11C-byte polymorphic derived class inheriting from a 0x100-byte base class.
 * 
 * Parameters & Key Fields (this in ECX, 0 stack args, returns this in EAX):
 * - Base class CAuroraGuiControlBase (+0x00..+0xFF): initialized via non-inline constructor at 0x006866a0.
 * - +0x00 (vtable*): overwritten with derived vtable pointer 0x00714884.
 * - +0x100..+0x10B (CExoArrayListInt m_aPrimaryEntries): 12-byte dynamic array header (m_pElements, m_nCount, m_nCapacity) zero-initialized.
 * - +0x10C..+0x117 (CExoArrayListInt m_aSecondaryEntries): second 12-byte dynamic array header zero-initialized.
 * - +0x118 (bool m_bInitialized): flag byte cleared to false (0).
 * 
 * Algorithm & Side Effects:
 * Preserves ESI, calls the base constructor 0x006866a0 on this, installs the derived vtable at +0x00, zero-initializes both embedded CExoArrayList subobjects (+0x100..+0x114) and the trailing boolean flag (+0x118), and returns this in EAX. No SEH frame is emitted because no member destructors are invoked on unwind.
 * 
 * Codegen Notes:
 * Modeling offsets +0x100..+0x117 as embedded CExoArrayList subobjects with inline default constructors causes MSVC 7.1 (/O2) to emit mov [esi], vtable immediately after xor eax, eax and before the member stores.
 */

#include "je_common.h"

struct CExoArrayListInt {
    int* m_pElements;
    int m_nCount;
    int m_nCapacity;

    CExoArrayListInt() : m_pElements(0), m_nCount(0), m_nCapacity(0) {}
};

class CAuroraGuiControlBase {
public:
    CAuroraGuiControlBase();
    virtual void Update();

    unsigned char m_pad04[0xFC];
};

class CAuroraGuiListControl : public CAuroraGuiControlBase {
public:
    CAuroraGuiListControl();
    virtual void Update();

    CExoArrayListInt m_aPrimaryEntries;
    CExoArrayListInt m_aSecondaryEntries;
    bool m_bInitialized;
};

CAuroraGuiListControl::CAuroraGuiListControl()
    : CAuroraGuiControlBase()
    , m_bInitialized(false)
{
}
