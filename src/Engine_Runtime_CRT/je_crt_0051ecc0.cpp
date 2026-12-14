// Function: je_crt_0051ecc0
// Address:  0x0051ecc0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:19:16.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ecc0
/*
 * Notes:
 * Role and Subsystem:
 * CGuiControl::SetExtentFromTemplate is a virtual convenience wrapper in the Jade Empire GUI control subsystem (cguicontrol.cpp, vtable slot 29 / offset +0x74 in the CGuiControl vtables at 0x006f5d00 and 0x006fdb30). It adapts a high-level control style template pointer into the explicit four-argument virtual layout/extent update method at vtable slot 30 (offset +0x78, implemented at 0x00521fe0).
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CGuiControl instance whose vtable dispatches slot 30 (+0x78).
 * - pExtent ([esp+0x4]): pointer to a 16-byte CGuiExtent (left, top, width, height) passed through unchanged as argument 1 to SetExtentWithStyles.
 * - pTemplate ([esp+0x8]): pointer to a CGuiControlTemplate layout/appearance structure containing three embedded style sub-objects:
 *   - +0x0F0 (0xC8 bytes): m_textStyle (passed as argument 3)
 *   - +0x1B8 (0x90 bytes): m_borderStyle (passed as argument 2)
 *   - +0x248 (0x90 bytes): m_hilightStyle (passed as argument 4)
 * 
 * Algorithm and Side Effects:
 * The method computes the interior addresses of the three style sub-objects from pTemplate and invokes virtual method +0x78 on this with (pExtent, &pTemplate->m_borderStyle, &pTemplate->m_textStyle, &pTemplate->m_hilightStyle). No local state is modified directly; all extent copying and border/highlight geometry updates occur inside the virtual callee.
 * 
 * Edge Cases and Compiler Codegen:
 * pTemplate is assumed non-null because interior offsets are computed unconditionally via LEA/ADD without null guards. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the compiler caches pTemplate in EAX, preserves ESI to compute the +0x248 and +0x0F0 addresses via LEA before mutating EAX with ADD 0x1B8 for the final sub-object pointer, reloads pExtent from [esp+0x14], performs the indirect virtual call through [edx+0x78], restores ESI, and returns via __thiscall ret 0x8.
 */

#include "je_common.h"

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiTextStyle {
    unsigned char m_data[0xC8];
};

struct CGuiBorderStyle {
    unsigned char m_data[0x90];
};

struct CGuiHilightStyle {
    unsigned char m_data[0x90];
};

struct CGuiControlTemplate {
    unsigned char m_pad00[0xF0];
    CGuiTextStyle m_textStyle;
    CGuiBorderStyle m_borderStyle;
    CGuiHilightStyle m_hilightStyle;
};

class CGuiControl {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void SetExtentFromTemplate(const CGuiExtent* pExtent, CGuiControlTemplate* pTemplate);
    virtual void SetExtentWithStyles(
        const CGuiExtent* pExtent,
        CGuiBorderStyle* pBorderStyle,
        CGuiTextStyle* pTextStyle,
        CGuiHilightStyle* pHilightStyle);
};

void CGuiControl::SetExtentFromTemplate(const CGuiExtent* pExtent, CGuiControlTemplate* pTemplate) {
    SetExtentWithStyles(
        pExtent,
        &pTemplate->m_borderStyle,
        &pTemplate->m_textStyle,
        &pTemplate->m_hilightStyle);
}
