// Function: je_game_0049c660
// Address:  0x0049c660 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:06:52.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c660
/*
 * Notes:
 * sub_49C660 (BioWare_GameLogic.cpp, 0x49c660, 35 bytes) is a compact __stdcall helper that reports whether a subsystem getter succeeded. It reads the engine singleton pointer from the global dword_76C924, follows the object pointer stored at +0x9c, and invokes one of that object's member functions with the address of a scratch int local. The member call is __thiscall, so the callee cleans its single stack argument and the wrapper never adjusts esp after the call. The return value is normalized without branches: neg sets the carry flag when the getter returned non-zero, sbb eax,eax turns that into 0 or -1, and eax is masked with 100 then offset by -100, so success yields 0 and failure yields -100. That is the classic MSVC encoding of returning a 0/-100 status pair. The two declared stack arguments (ret 0x8) are unused by the body, and the only local is materialized by pushing a dead register (push ecx) and popping it before return, which is why the function is frameless. Modding note: the +0x9c offset and the global at dword_76C924 identify the subsystem being queried; changing the getter's callee changes which resource is validated, and the -100 result is the engine's generic failure code for a missing or invalid resource.
 */

struct CObj9C {
    int M(int* pOut);
};

struct CGlobal49C660 {
    int m_pad[0x9c / 4];
    CObj9C* m_pObj; // +0x9c
};

extern CGlobal49C660* dword_76C924;

int __stdcall sub_49C660(int a1, int a2) {
    int v;
    CObj9C* p = dword_76C924->m_pObj;
    if (p->M(&v) == 0) {
        return -100;
    }
    return 0;
}
