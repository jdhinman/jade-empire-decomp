// Function: je_ui_0051b770
// Address:  0x0051b770 (329 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:18.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051b770
/*
 * Notes:
 * Subsystem & Purpose: CGuiObject::HitCheckMouse(int nX, int nY) in Jade Empire UI / cguiobject.cpp (VA 0x0051b770, 329 bytes, 110 instructions). Performs an inclusive axis-aligned bounding-box hit test against the GUI object extent (`[m_nLeft, m_nLeft + m_nWidth]` x `[m_nTop, m_nTop + m_nHeight]`). When hit, optionally records a diagnostic tag into the global debug hit-name ring buffer (`g_pDebugHitNames`, `g_nDebugHitCount`, `g_nDebugHitCapacity`), falling back through `AsCGuiControl()->AsCGuiLabel()->m_sTag`, `AsCGuiButton()->m_sTag`, or `"???"` when `m_sTag` is empty, and returns `this` (or NULL on miss). Called by GUI hit-testing routines at `0x0051c500` and `0x00522300`.
 * 
 * Calling Convention & Registers: __thiscall member function (this = CGuiObject* in ECX, saved into ESI; 2 stack arguments `int nX` at [esp+0x4] and `int nY` at [esp+0x8], cleaned via `ret 0x8`; returns `CGuiObject*` in EAX). Loads `nX` into EAX before `push esi`, and shrink-wraps EBP (`g_pDebugHitNames`), EBX (`g_nDebugHitCount`), and EDI (`&m_sTag`) inside the debug-logging path so the fast miss and non-debug hit paths touch only ESI.
 * 
 * Struct Layouts, Offsets & Relationships:
 * - `CGuiObject`: vtable (+0x00, `AsCGuiControl()` at +0x14 / slot 5), `int m_nLeft` (+0x04), `int m_nTop` (+0x08), `int m_nWidth` (+0x0C), `int m_nHeight` (+0x10), `CExoString m_sTag` (+0x1C).
 * - `CGuiControl`: virtual `AsCGuiButton()` at vtable +0x40 (slot 16) and `AsCGuiLabel()` at vtable +0x48 (slot 18).
 * - `CGuiButton`: `CExoString m_sTag` at +0x1B8. `CGuiLabel`: `CExoString m_sTag` at +0x28C.
 * - `CExoString` callees: `IsEmpty()` at VA `0x004089e0`, `operator=(const CExoString&)` at `0x00653700`, `operator=(const char*)` at `0x006537b0`.
 * 
 * Edge Cases & Invariants: Bounds check is inclusive on all four edges (`nX >= m_nLeft && nX <= m_nWidth + m_nLeft && nY >= m_nTop && nY <= m_nHeight + m_nTop`). Debug logging is skipped whenever `g_pDebugHitNames == NULL` or `g_nDebugHitCount >= g_nDebugHitCapacity`. When `m_sTag.IsEmpty()` is true, `AsCGuiControl()` is re-queried for each branch and must be side-effect-free.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Qualifying the lower-bound predicates `IsAtLeastLeft(int) volatile` and `IsAtLeastTop(int) volatile` prevents MSVC 7.1 from CSE-hoisting `[esi+0x4]` and `[esi+0x8]` into registers across the two comparisons per axis, while keeping `m_nWidth + m_nLeft` and `m_nHeight + m_nTop` non-volatile so MSVC emits `mov eax, [esp+0x4]; cmp eax, [esi+0x4]; mov ecx, [esi+0xc]; add ecx, [esi+0x4]; cmp eax, ecx` (and matching `edx` for Y), achieving a 100% 110/110 instruction match.
 */

#include "je_common.h"

struct CExoStringObj {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    int IsEmpty() const;
    CExoStringObj& operator=(const CExoStringObj& other);
    CExoStringObj& operator=(const char* szStr);
};

extern CExoStringObj* g_pDebugHitNames;
extern int g_nDebugHitCount;
extern int g_nDebugHitCapacity;

class CGuiButton {
public:
    uint32_t m_pad00[0x1B8 / 4];
    CExoStringObj m_sTag; // +0x1B8
};

class CGuiLabel {
public:
    uint32_t m_pad00[0x28C / 4];
    CExoStringObj m_sTag; // +0x28C
};

class CGuiControl {
public:
    virtual ~CGuiControl();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual CGuiButton* AsCGuiButton(); // +0x40 (slot 16)
    virtual void VSlot11();
    virtual CGuiLabel* AsCGuiLabel();   // +0x48 (slot 18)
};

class CGuiObject {
public:
    virtual ~CGuiObject();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual CGuiControl* AsCGuiControl(); // +0x14 (slot 5)

    int m_nLeft;           // +0x04
    int m_nTop;            // +0x08
    int m_nWidth;          // +0x0C
    int m_nHeight;         // +0x10
    uint32_t m_pad14;
    uint32_t m_pad18;
    CExoStringObj m_sTag;  // +0x1C

    bool IsAtLeastLeft(int nX) volatile { return nX >= m_nLeft; }
    bool IsAtLeastTop(int nY) volatile { return nY >= m_nTop; }

    CGuiObject* HitCheckMouse(int nX, int nY);
};

CGuiObject* CGuiObject::HitCheckMouse(int nX, int nY) {
    if (IsAtLeastLeft(nX) && nX <= m_nWidth + m_nLeft && IsAtLeastTop(nY) && nY <= m_nHeight + m_nTop) {
        CExoStringObj* pNames = g_pDebugHitNames;
        if (pNames != 0) {
            int nCount = g_nDebugHitCount;
            if (nCount < g_nDebugHitCapacity) {
                if (!m_sTag.IsEmpty()) {
                    pNames[nCount] = m_sTag;
                } else if (AsCGuiControl() == 0) {
                    g_pDebugHitNames[g_nDebugHitCount] = "???";
                } else if (AsCGuiControl()->AsCGuiLabel() != 0) {
                    g_pDebugHitNames[g_nDebugHitCount] = AsCGuiControl()->AsCGuiLabel()->m_sTag;
                } else if (AsCGuiControl()->AsCGuiButton() != 0) {
                    g_pDebugHitNames[g_nDebugHitCount] = AsCGuiControl()->AsCGuiButton()->m_sTag;
                } else {
                    g_pDebugHitNames[g_nDebugHitCount] = "???";
                }
                ++g_nDebugHitCount;
            }
        }
        return this;
    }
    return 0;
}
