// Function: je_game_004b2d00
// Address:  0x004b2d00 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:35.026Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2d00
/*
 * Notes:
 * Function sub_004b2d00 (0x004b2d00, 188 bytes, BioWare_GameLogic.cpp) is the compiler-generated __thiscall destructor of a multiply-inherited game-logic class (total size >= 0x24c bytes, invoked by je_game_004b2ce0 and je_game_006835d0). Object layout and destruction order (reverse of construction): +0x240 and +0x234 are two 12-byte CExoArrayList-style dynamic arrays (data pointer, count, capacity) whose inlined destructors null-check their buffer pointer and call operator delete (je_crt_006b2306) under EH states 6 and 5; +0x1dc (0x58 bytes) invokes je_ai_00475f30 (state 4); +0x1b0 (0x2c bytes) invokes je_render_005a1a50 (state 3); +0x58 (0x158 bytes) invokes je_ai_004dd620 (state 2); +0x44 (0x14 bytes) invokes je_crt_004e3d60 (state 1). Next, the secondary polymorphic interface base at +0x40 (4-byte vptr) has its inline empty destructor expanded with MSVC 2003's null-preserving upcast adjustment (test esi, esi; je 0; lea eax, [esi+0x40]) to restore its vtable pointer; because this write cannot throw, EH state 0 is elided. Finally, EH state resets to -1 (0xffffffff) and the primary polymorphic base at +0x00 (0x40 bytes) is destroyed via je_crt_004d8da0. ABI/codegen notes: both bases must be polymorphic so MSVC keeps Base0 at +0x00 instead of reordering Base1 ahead of it, and leaving the derived destructor implicitly generated omits redundant derived vtable writes at entry while preserving the 8-byte local frame (this at [esp+0x8], EH record at [esp+0xc..0x14]) and DWORD/BYTE EH state writes. Edge cases: null array buffers at +0x234/+0x240 safely skip deallocation; mods extending this class must preserve base polymorphism and member offsets or update all six subobject sizes consistently.
 */

#include "je_common.h"

struct CPrimaryGameBase {
    uint8_t m_aBaseData[0x3c];
    virtual void OnPrimaryEvent() {}
    ~CPrimaryGameBase();
};

struct CSecondaryInterfaceBase {
    virtual void OnSecondaryEvent() {}
    ~CSecondaryInterfaceBase() {}
};

struct CSubObject44 {
    uint8_t m_aData[0x14];
    ~CSubObject44();
};

struct CAISubObject58 {
    uint8_t m_aData[0x158];
    ~CAISubObject58();
};

struct CRenderSubObject1B0 {
    uint8_t m_aData[0x2c];
    ~CRenderSubObject1B0();
};

struct CAISubObject1DC {
    uint8_t m_aData[0x58];
    ~CAISubObject1DC();
};

struct CExoArrayListU32 {
    uint32_t* m_pElement;
    uint32_t m_nNum;
    uint32_t m_nArraySize;

    ~CExoArrayListU32() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }
};

class sub_004b2d00 : public CPrimaryGameBase, public CSecondaryInterfaceBase {
public:
    CSubObject44 m_sub44;
    CAISubObject58 m_aiSub58;
    CRenderSubObject1B0 m_renderSub1B0;
    CAISubObject1DC m_aiSub1DC;
    CExoArrayListU32 m_list234;
    CExoArrayListU32 m_list240;
};

void DestroyGameLogicObject(void* pObject) {
    static_cast<sub_004b2d00*>(pObject)->~sub_004b2d00();
}
