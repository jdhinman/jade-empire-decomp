// Function: je_crt_00522d00
// Address:  0x00522d00 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:15:16.322Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522d00
/*
 * Notes:
 * CGuiInteractiveControl::CGuiInteractiveControl (Engine_Runtime_CRT.cpp) is the default constructor for a derived Aurora UI widget control (total size 0xA8 bytes) instantiated by runtime UI panels and screen factories.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): pointer to the 0xA8-byte CGuiInteractiveControl instance.
 * - Base subobject CGuiWidgetBase (+0x00..+0x97, size 0x98 bytes): polymorphic UI widget base class containing its vtable pointer at +0x00, parent pointer at +0x28, and state/interaction flags at +0x38.
 * - Member subobject m_extent (SGuiControlExtent, +0x98..+0xa7, size 0x10 bytes): four 32-bit fields (m_nLeft at +0x98, m_nTop at +0x9c, m_nWidth at +0xa0, m_nHeight at +0xa4) zero-initialized by its inline default constructor.
 * 
 * Algorithm and side effects:
 * - Preserves this in ESI and calls the CGuiWidgetBase base constructor.
 * - Zeroes EAX, installs the derived CGuiInteractiveControl vtable pointer at [this+0x00], and stores zero across all four 32-bit fields of m_extent (+0x98, +0x9c, +0xa0, +0xa4).
 * - Restores ESI and returns this in EAX.
 * 
 * Edge cases and codegen notes:
 * - Because the member subobject constructor cannot throw, MSVC 7.1 (/O2 /Oy /EHsc) omits an SEH unwind frame after the base constructor call.
 * - Modeling +0x98..+0xa7 as a member struct with an inline zeroing constructor reproduces MSVC's exact store ordering: xor eax,eax followed by the vtable store at [esi], then the four sequential stores at [esi+0x98..0xa4].
 */

#include "je_common.h"

class CGuiWidgetBase {
public:
    CGuiWidgetBase();
    virtual ~CGuiWidgetBase();

    unsigned char m_padBase[0x94];
};

struct SGuiControlExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;

    SGuiControlExtent()
        : m_nLeft(0), m_nTop(0), m_nWidth(0), m_nHeight(0) {
    }
};

class CGuiInteractiveControl : public CGuiWidgetBase {
public:
    CGuiInteractiveControl();

    SGuiControlExtent m_extent;
};

CGuiInteractiveControl::CGuiInteractiveControl() {
}
