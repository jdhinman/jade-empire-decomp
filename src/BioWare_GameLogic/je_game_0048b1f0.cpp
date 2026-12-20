// Function: je_game_0048b1f0
// Address:  0x0048b1f0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-20T23:42:47.855Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048b1f0
/*
 * Notes:
 * Tiny compiled-script opcode helper in BioWare_GameLogic.cpp at 0x0048B1F0 (61 bytes). It loads the global application object pointer g_pApp (dword at 0x0076C924), dereferences the VM member at +0x9c, and calls its virtual-free method Pop(int* out) with a stack local. A zero return means the stack was empty, so the helper returns -100 (0xFFFFFF9C), a negative script/VM error code. On success it reloads g_pApp, takes the second interface pointer at +0xa8 (the push side), calls Push(value) with the popped value, and returns 0. Calling convention is __thiscall with two unused stack arguments (ret 0x8): modeling it as __stdcall(int,int) emits the identical frameless prologue/epilogue because neither this nor the arguments are referenced. The local CVM* variable is what forces the compiler to keep the app pointer in EAX and the VM pointer in ECX, matching the original register assignment.
 */

#include "je_common.h"

// BioWare_GameLogic.cpp - sub_0048B1F0 (0x0048B1F0, 61 bytes).
// Pops a value from the VM stack; on failure returns -100, otherwise
// pushes the value back into the VM.

class CVM {
public:
    int Pop(int* pValue);
};

class CVMPush {
public:
    void Push(int value);
};

struct CApp {
    char m_pad00[0x9c];
    CVM* m_vm;       // +0x9c
    char m_pad0[0x8];
    CVMPush* m_push; // +0xa8
};

extern CApp* g_pApp;

int __stdcall JE_ScriptOp_48B1F0(int, int) {
    int value;
    CVM* vm = g_pApp->m_vm;
    if (!vm->Pop(&value))
        return -100;
    g_pApp->m_push->Push(value);
    return 0;
}
