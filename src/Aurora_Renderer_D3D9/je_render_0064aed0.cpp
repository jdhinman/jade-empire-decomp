// Function: je_render_0064aed0
// Address:  0x0064aed0 (395 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:01:04.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064aed0
/*
 * Notes:
 * CAuroraFontString::CAuroraFontString constructs a dynamic or static text render node in the Aurora D3D9 renderer subsystem, setting up its multiple-inheritance vtables, unique node name, default font reference, glyph/vertex buffers, and default depth bias.
 * 
 * Class Layout & EH Unwind Subobjects (4 unwind states):
 * - +0x00 (size 0x29C): CAuroraRenderNode base (itself inheriting CRenderBaseA at +0x00 and CRenderBaseB at +0x10; ctor 0x5B4320, dtor 0x5B5840).
 * - +0x29C (size 0x04): CAuroraTextInterface polymorphic base (inline ctor installing vtable 0x70EE10, dtor 0x647FF0); CAuroraFontString installs vtables at +0x00, +0x10, and +0x29C.
 * - +0x2A0: m_bDynamic (bool, nMaxLength != 1); +0x2A4: m_pFont (CAuroraFont*, refcount at +0x18).
 * - +0x2A8..+0x2B4: CFontTagBlock member subobject (m_pTag = "[" at 0x70EEE4 plus three zeroed dwords).
 * - +0x2C0 (m_aVertices, dtor 0x648340) and +0x2D4 (m_aGlyphs, constructed with Reserve(0) at 0x64A2C0, dtor 0x648340): 12-byte CAuroraArray containers.
 * - +0x2CC: m_nMaxLength (defaults to 0x100000 if negative); +0x2F0: m_fDepthBias = -1.0e-5f (0xB727C5AC).
 * 
 * Algorithm & Codegen Notes:
 * - Passes global buffer g_szStringName ("string0") to CAuroraRenderNode, then increments g_nStringCounter and formats the next name via sprintf(g_szStringName, "string%d", ++g_nStringCounter).
 * - Acquires *g_ppDefaultFont and increments its refcount if g_nDefaultFontCount != 0; resizes m_aGlyphs to 1 via inline SetSize(1) (emitting mov [edi+4], 1); reserves m_aVertices if nMaxLength > 0.
 * - Grouping +0x2A8..+0x2B4 into CFontTagBlock places lea ebp, [esi+0x2C0] right after the three vtable writes for an exact 93/93 match.
 */

#include "je_common.h"

extern "C" int sprintf(char* szBuffer, const char* szFormat, ...);

class CAuroraFont {
public:
    unsigned char m_pad00[0x18];
    int32_t m_nRefCount;
};

extern char g_szStringName[];
extern int32_t g_nStringCounter;
extern CAuroraFont** g_ppDefaultFont;
extern int32_t g_nDefaultFontCount;

class CRenderBaseA {
public:
    virtual ~CRenderBaseA();
    unsigned char m_pad04[0x0c];
};

class CRenderBaseB {
public:
    virtual ~CRenderBaseB();
    unsigned char m_pad04[0x288];
};

class CAuroraRenderNode : public CRenderBaseA, public CRenderBaseB {
public:
    CAuroraRenderNode(const char* szName);
    virtual ~CAuroraRenderNode();
};

class CAuroraTextInterface {
public:
    CAuroraTextInterface() {}
    virtual ~CAuroraTextInterface();
};

struct CFontTagBlock {
    const char* m_pTag;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;

    CFontTagBlock()
        : m_pTag("[")
        , m_nField04(0)
        , m_nField08(0)
        , m_nField0C(0)
    {}
};

template <typename T>
class CAuroraArray {
public:
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    CAuroraArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
    }
    CAuroraArray(int32_t nInitialCapacity) {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
        Reserve(nInitialCapacity);
    }
    ~CAuroraArray();
    void Reserve(int32_t nCapacity);
    void SetSize(int32_t nSize) {
        Reserve(nSize);
        m_nCount = nSize;
    }
};

class CAuroraFontString : public CAuroraRenderNode, public CAuroraTextInterface {
public:
    bool m_bDynamic;
    unsigned char m_pad2a1[0x3];
    CAuroraFont* m_pFont;
    CFontTagBlock m_tagBlock;
    int32_t m_nField2B8;
    int32_t m_nField2BC;
    CAuroraArray<uint32_t> m_aVertices;
    int32_t m_nMaxLength;
    uint8_t m_bFlag2D0;
    unsigned char m_pad2d1[0x3];
    CAuroraArray<uint16_t> m_aGlyphs;
    int32_t m_nField2E0;
    int32_t m_nField2E4;
    int32_t m_nPad2E8;
    int32_t m_nField2EC;
    float m_fDepthBias;
    int32_t m_nPad2F4;
    int32_t m_nField2F8;
    int32_t m_nField2FC;
    uint8_t m_bFlag300;
    unsigned char m_pad301[0x3];
    int32_t m_nField304;

    CAuroraFontString(int32_t nMaxLength);
    virtual ~CAuroraFontString();
};

CAuroraFontString::CAuroraFontString(int32_t nMaxLength)
    : CAuroraRenderNode(g_szStringName)
    , CAuroraTextInterface()
    , m_tagBlock()
    , m_aVertices()
    , m_aGlyphs(0)
{
    sprintf(g_szStringName, "string%d", ++g_nStringCounter);
    m_bDynamic = (nMaxLength != 1);
    if (g_nDefaultFontCount != 0) {
        m_pFont = *g_ppDefaultFont;
        (*g_ppDefaultFont)->m_nRefCount++;
    } else {
        m_pFont = 0;
    }
    m_aGlyphs.SetSize(1);
    m_nField2E0 = 0;
    m_nField2E4 = 0;
    m_nMaxLength = nMaxLength;
    m_nField2B8 = 0;
    m_nField2BC = 0;
    m_nField2EC = 0;
    m_fDepthBias = -1.0e-5f;
    m_nField2F8 = 0;
    m_bFlag300 = 0;
    m_nField2FC = 0;
    m_nField304 = 0;
    m_bFlag2D0 = 0;
    if (nMaxLength > 0) {
        m_aVertices.Reserve(nMaxLength);
    }
    if (m_nMaxLength < 0) {
        m_nMaxLength = 0x100000;
    }
}
