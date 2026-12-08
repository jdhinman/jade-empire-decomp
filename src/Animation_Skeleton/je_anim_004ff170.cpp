// Function: je_anim_004ff170
// Address:  0x004ff170 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:04:15.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ff170
/*
 * Notes:
 * Purpose: Owner::Do walks a dynamic array of 0x1c-byte elements and forwards each element to a virtual method of a manager. Inputs: Holder* with m_nCount at +0x00 and m_pArray at +0x04; null array returns immediately. Per element it calls the identity helper 0x43F350 (__thiscall, mov eax,ecx; ret) to obtain the element address, then calls virtual V06 at vtable slot +0x18 on the manager at this+0x40 with arguments (Elem*, f14, f18, f10, -1.0f, 0). Calling convention: __thiscall, this in ECX, one stack argument, ret 4. Register mapping: esi=Holder*, ebp=this, edi=index, ebx=byte offset (i*0x1c), eax=array base then vtable, ecx=element address then manager, edx=manager then field scratch. Compiler quirks: this is homed in the 4-byte slot from the leading push ecx and reloaded after the call; the vtable pointer is spilled into the incoming argument home slot at [esp+0x2c]; the two-instruction identity call is not inlined, so the element pointer survives in eax across it. Edge cases: empty array (count <= 0) and null array both skip the loop.
 */

#include "je_common.h"

struct Elem
{
    char  m_pad0[0x10];
    float m_f10;      // +0x10
    float m_f14;      // +0x14
    float m_f18;      // +0x18

    Elem* Self();     // returns this unchanged; out-of-line helper
};

struct Holder
{
    int   m_nCount;   // +0x00
    Elem* m_pArray;   // +0x04
};

struct Mgr
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual Elem* V06(Elem* e, float a, float b, float c, float d, int e2);  // +0x18
};

struct Owner
{
    char m_pad0[0x40];
    Mgr* m_pMgr;      // +0x40

    void Do(Holder* h);
};

void Owner::Do(Holder* h)
{
    if (h->m_pArray == 0)
        return;

    for (int i = 0; i < h->m_nCount; i++)
    {
        m_pMgr->V06(h->m_pArray[i].Self(), h->m_pArray[i].m_f14, h->m_pArray[i].m_f18, h->m_pArray[i].m_f10, -1.0f, 0);
    }
}
