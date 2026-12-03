// Function: je_game_00509b20
// Address:  0x00509b20 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:44:26.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00509b20
/*
 * Notes:
 * Helper validates a plot/table handle triple (owner object, descriptor with a 16-bit mode word at +0x0a and an addend at +0xd8, plus an unused third slot) using __stdcall with callee cleanup of 12 bytes and no frame pointer (ebp pinned to the descriptor). A null descriptor returns the shared globals block. Otherwise it fetches a row object through vtable slot 0x18 and, on the defensive null path, still resolves a cell through slot 0x28 whose thiscall this-pointer constant-folds to null on that path while the vtable load is kept, so the path would fault if ever taken. The steady path resolves the cell twice through slot 0x28, adds the descriptor addend to the cell counter at +0x708 and writes it back, then masks the low three bits of the descriptor mode word and compares against a global expected word to choose between the main globals block and an alternate one. The x86 load of the mode is narrowed to a single byte move because only the low three bits survive the mask, while the mask itself stays a 32-bit AND and the comparison a 16-bit word compare. Log call on the null-cell path passes code 4233 with two string operands through the logger at globals+0x08.
 */

#include "je_common.h"

typedef unsigned char BYTE;
typedef unsigned short WORD;

class ObjY {
public:
    char m_pad0[0x708];
    int m_n708;
};

class ObjX {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual ObjY* VGetY();
};

class ObjA {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual ObjX* VGetX();
};

class Logger {
public:
    void Report(int nCode, const char* sTag, const char* sMsg);
};

struct ArgB {
    char m_pad0[0x0a];
    WORD m_wMode;
    char m_pad1[0xcc];
    int m_nD8;
};

struct Globals {
    char m_pad0[8];
    Logger* m_pLog;
};

extern Globals* g_pGlobals;
extern Globals* g_pAltGlobals;
extern WORD g_wMode;

Globals* __stdcall Helper(ObjA* pA, ArgB* pB, void* pUnused) {
    if (pB == NULL)
        return g_pGlobals;
    ObjX* pX = pA->VGetX();
    if (pX == NULL) {
        ObjY* pY = pX->VGetY();
        if (pY == NULL) {
            g_pGlobals->m_pLog->Report(0x1089, "PlotMgr", "NoTable");
            return g_pGlobals;
        }
    }
    int nAdd = pB->m_nD8;
    ObjY* pFirst = pX->VGetY();
    int nTotal = pFirst->m_n708 + nAdd;
    ObjY* pSecond = pX->VGetY();
    pSecond->m_n708 = nTotal;
    int nCheck = pB->m_wMode & 7;
    Globals* pRet = g_pGlobals;
    if ((WORD)nCheck != g_wMode)
        pRet = g_pAltGlobals;
    return pRet;
}
