// Function: je_game_00453e00
// Address:  0x00453e00 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:14:00.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453e00
/*
 * Notes:
 * CCdTree::BuildUnknown (from BioWare's collision-detection tree module cdtree.cpp, linked into BioWare_GameLogic.cpp) builds a collision detection tree from a generic model-provider interface. It uses __thiscall (this in ECX, two 32-bit stack arguments cleaned by ret 8: CAuroraModelProvider* pProvider and int nFlags).
 * 
 * Algorithm and codegen:
 * - Preserves this (CCdTree*) in ESI and loads pProvider from [esp+0x8] into ECX.
 * - Invokes the virtual method at vtable offset +0xc (slot 3, GetModel(int)) on pProvider with argument 0xff (255, requesting all/default model detail flags).
 * - Tests the returned CAuroraModel* pointer in EAX. When non-null, forwards the model pointer and nFlags ([esp+0xc]) to CCdTree::BuildFromModel (0x00453d00) and returns its result directly via an inline epilogue (`pop esi; ret 8`).
 * - When GetModel(0xff) returns NULL, loads g_pExoBase (0x0076c588), dereferences CExoDebug* at offset +0x8, and calls CExoDebug::Warning (0x005a3290) with line 216 (0xd8), source file ".\\cdtree.cpp" (0x006e6820), and message "CCdTree::BuildUnknown(): model == NULL" (0x006e6864), then returns 0 (FALSE).
 * 
 * Edge cases and invariants:
 * - Assumes pProvider is non-null (no null guard before dereferencing its vtable).
 * - Safely aborts tree construction and returns 0 if the provider yields a null model pointer, leaving the CCdTree untouched.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Warning(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CAuroraModel;

class CAuroraModelProvider {
public:
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void VSlot2() = 0;
    virtual CAuroraModel* GetModel(int nFlags) = 0;
};

class CCdTree {
public:
    int BuildFromModel(CAuroraModel* pModel, int nFlags);
    int BuildUnknown(CAuroraModelProvider* pProvider, int nFlags);
};

int CCdTree::BuildUnknown(CAuroraModelProvider* pProvider, int nFlags) {
    CAuroraModel* pModel = pProvider->GetModel(0xff);
    if (pModel != 0) {
        return BuildFromModel(pModel, nFlags);
    }
    g_pExoBase->m_pExoDebug->Warning(
        216,
        ".\\cdtree.cpp",
        "CCdTree::BuildUnknown(): model == NULL");
    return 0;
}
