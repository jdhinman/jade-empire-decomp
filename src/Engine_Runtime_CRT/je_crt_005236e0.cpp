// Function: je_crt_005236e0
// Address:  0x005236e0 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:52:17.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005236e0
/*
 * Notes:
 * CGuiListBox::CGuiListBox constructs a scrollable GUI list-box control in the Aurora UI subsystem, initializing its base control hierarchy, child border/scrollbar widgets, item arrays, default layout/color/bitfield state, and default highlight texture.
 * 
 * Class Layout & EH Unwind Subobjects (6 unwind states):
 * - +0x00: CGuiControl base (ctor 0x521e70, dtor 0x517d40), with bitfield at +0x38 (bit 4 cleared).
 * - +0x98..+0xA4: CGuiListBase inline intermediate base zeroing four 32-bit header fields prior to installing CGuiListBox vtable (0x6f75a8).
 * - +0xB0 and +0x174: two CGuiBorder subobjects (0xC4 bytes each, ctor 0x528630, dtor 0x526c80); the second border contains a CGuiTexture at +0x1CC (+0x58).
 * - +0x238: CGuiScrollBar subobject (0x2A8 bytes, ctor 0x522180, dtor 0x520e10).
 * - +0x4E0..+0x4EC: four-dword metrics block zeroed in reverse order; +0x4F0 and +0x4FC: two CExoArrayList<void*> containers (dtor 0x55a820); +0x528..+0x530: three-dword selection struct.
 * 
 * Initialization & Codegen Details:
 * - Sets default bitfield flags at +0x514 (clear mask 0xFFFEFC5D, set mask 0x0002041D), alpha=1.0f (+0x510), repeat/scroll delays=0.2f (+0x538/+0x53C), timer=-1.0f (+0x534), and RGB color=(1,1,1) (+0x540..+0x548).
 * - Constructs a local 16-byte CGuiResRef("ui_button_ra") (using uint32_t[4] to avoid /GS stack cookies), binds it to m_borderHighlight.m_texture via SetTexture(resRef, 0), then clears bit 15 of +0x514 (and BYTE PTR [esi+0x515], 0x7F).
 * - Interleaving m_nShort51E=-1 and m_nByte519=-1 around the +0x514 bitfields keeps eax (1.0f) and ecx (-1) live so MSVC 7.1 allocates edx to +0x514 and eax to lea [esp+0x10].
 */

#include "je_common.h"

struct CGuiResRef {
    uint32_t m_nData[4];
    CGuiResRef(const char* szResRef);
};

class CGuiTexture {
public:
    void SetTexture(const CGuiResRef& resRef, int bFlag);
};

class CGuiBorder {
public:
    unsigned char m_pad00[0x58];
    CGuiTexture m_texture;
    unsigned char m_pad59[0x6b];

    CGuiBorder();
    ~CGuiBorder();
};

class CGuiScrollBar {
public:
    unsigned char m_pad00[0x2a8];

    CGuiScrollBar();
    ~CGuiScrollBar();
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNumElements;
    int32_t m_nAllocatedSize;

    CExoArrayList() : m_pElements(0), m_nNumElements(0), m_nAllocatedSize(0) {}
    ~CExoArrayList();
};

struct CGuiListMetrics {
    int32_t m_nField0;
    int32_t m_nField1;
    int32_t m_nField2;
    int32_t m_nField3;

    CGuiListMetrics() {
        m_nField3 = 0;
        m_nField2 = 0;
        m_nField1 = 0;
        m_nField0 = 0;
    }
};

struct CGuiListSelection {
    int32_t m_nField0;
    int32_t m_nField1;
    int32_t m_nField2;

    CGuiListSelection() : m_nField0(0), m_nField1(0), m_nField2(0) {}
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    CGuiControl();

    unsigned char m_pad04[0x34];
    uint32_t m_bBaseFlag0 : 1;
    uint32_t m_bBaseFlag1 : 1;
    uint32_t m_bBaseFlag2 : 1;
    uint32_t m_bBaseFlag3 : 1;
    uint32_t m_bBaseFlag4 : 1;
    uint32_t m_nBaseFlagsRest : 27;
    unsigned char m_pad3c[0x5c];
};

class CGuiListBase : public CGuiControl {
public:
    int32_t m_nHeader0;
    int32_t m_nHeader1;
    int32_t m_nHeader2;
    int32_t m_nHeader3;

    CGuiListBase() {
        m_nHeader0 = 0;
        m_nHeader1 = 0;
        m_nHeader2 = 0;
        m_nHeader3 = 0;
    }
};

class CGuiListBox : public CGuiListBase {
public:
    int32_t m_nFieldA8;
    int32_t m_nFieldAC;
    CGuiBorder m_borderMain;
    CGuiBorder m_borderHighlight;
    CGuiScrollBar m_scrollBar;
    CGuiListMetrics m_metrics;
    CExoArrayList<void*> m_aItems;
    CExoArrayList<void*> m_aVisibleItems;
    unsigned char m_pad508[0x8];
    float m_fAlpha;
    uint32_t m_bFlag0 : 1;
    uint32_t m_bFlag1 : 1;
    uint32_t m_bFlag2 : 1;
    uint32_t m_bFlag3 : 1;
    uint32_t m_bFlag4 : 1;
    uint32_t m_bFlag5 : 1;
    uint32_t m_bFlag6 : 1;
    uint32_t m_bFlag7 : 1;
    uint32_t m_bFlag8 : 1;
    uint32_t m_bFlag9 : 1;
    uint32_t m_bFlag10 : 1;
    uint32_t m_nFlags11_14 : 4;
    uint32_t m_bFlag15 : 1;
    uint32_t m_bFlag16 : 1;
    uint32_t m_bFlag17 : 1;
    uint32_t m_nFlagsRest : 14;
    uint8_t m_nByte518;
    int8_t m_nByte519;
    uint16_t m_nShort51A;
    uint16_t m_nPad51C;
    int16_t m_nShort51E;
    uint32_t m_nPad520;
    int32_t m_nField524;
    CGuiListSelection m_selection;
    float m_fField534;
    float m_fField538;
    float m_fField53C;
    float m_fColorR;
    float m_fColorG;
    float m_fColorB;

    CGuiListBox();
};

CGuiListBox::CGuiListBox() {
    m_bBaseFlag4 = 0;
    m_nShort51E = -1;
    m_nShort51A = 1;
    m_fAlpha = 1.0f;
    m_nByte518 = 0;
    m_nField524 = 0;
    m_bFlag0 = 1;
    m_bFlag1 = 0;
    m_bFlag2 = 1;
    m_bFlag3 = 1;
    m_bFlag4 = 1;
    m_bFlag5 = 0;
    m_bFlag7 = 0;
    m_bFlag8 = 0;
    m_bFlag9 = 0;
    m_bFlag10 = 1;
    m_bFlag16 = 0;
    m_bFlag17 = 1;
    m_nByte519 = -1;
    m_fField53C = 0.2f;
    m_fField538 = 0.2f;
    m_nFieldA8 = 0;
    m_nFieldAC = 0;
    m_fField534 = -1.0f;
    m_fColorG = 1.0f;
    m_fColorR = 1.0f;
    m_fColorB = 1.0f;
    CGuiResRef resRef("ui_button_ra");
    m_borderHighlight.m_texture.SetTexture(resRef, 0);
    m_bFlag15 = 0;
}
