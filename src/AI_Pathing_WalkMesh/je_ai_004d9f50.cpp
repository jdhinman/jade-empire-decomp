// Function: je_ai_004d9f50
// Address:  0x004d9f50 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T23:22:52.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004d9f50
/*
 * Notes:
 * Purpose: je_ai_004d9f50 is a small readiness predicate on the AI walk-mesh / pathing state, called from je_ai_00567700 (which shares the same lookup-svc + double vtable-slot call idiom). It answers "is this walk-mesh currently resolvable to a pathing context that is in a clear state?". Inputs: this = walk-mesh state object; no stack arguments. Layout: +0x7c and +0x80 hold two int reference handles that are valid only when equal to -2 (engine sentinel for "unset / no override"); +0x84 holds the reference id that keys the per-mesh pathing context lookup. Output: int 0/1 (BOOL style, materialised in EAX via sete). Control flow: two early sentinel guards bail to the shared zero tail; a NULL lookup result or a NULL first virtual-getter result bail the same way; success returns whether the node getter result flag at +0xc4 is zero. Calling convention: __thiscall (this in ECX, callee cleans stack); the one indirect call passes the lookup-service object in ECX and a pointer to a stack 4-byte key (EAX holds the key value before the store), and the callee (je_game_00461950, BioWare_GameLogic.cpp) forwards ECX plus the by-reference key into the switch helper je_game_004610b0, which indexes a jump table by (key & mask) >> shift and yields a sub-object pointer of the service, or 5 on failure. Engine role/modding: patching the two sentinel compares (or the lookup call) lets a modder force the predicate true or false to debug pathing stalls; the +0xc4 flag is the "pathing context clear" bit whose zero state the predicate reports, useful when hooking AI walk-mesh refresh logic. Compiler quirks: frameless frame with all locals on a push ecx temp slot; the double virtual call to the same slot is genuine (the compiler reloads the vtable from [esi] each time, so no CSE is possible); int (not bool) return type is what produces sete cl / mov eax,ecx rather than mov al,cl.
 */

// je_ai_004d9f50 - AI_Pathing_WalkMesh.cpp (Jade Empire SE, MSVC .NET 2003)
// __thiscall member of the walk-mesh pathing state object; returns 0/1.
//
// Owner object layout (this):
//   +0x7c  int   first pathing reference, must equal -2 (no override)
//   +0x80  int   second pathing reference, must equal -2 (no override)
//   +0x84  int   reference id keying the current pathing context lookup
//
// The game service singleton (ds:addr) holds the pathing lookup service at
// +0xa0. Its member (the real callee je_game_00461950 in
// BioWare_GameLogic.cpp) takes the service object in ecx plus a pointer to a
// local 4-byte key and returns a polymorphic pathing node, or NULL.

// 4-byte key handed to the lookup service by reference
struct JA_PathingRef {
    int32_t m_id;
};

// result of the node's virtual getter at vtable slot +0x7c
struct JA_PathingNode {
    char _pad0[0xc4];
    int32_t m_flag_c4;   // 0 means the queried pathing state is clear
};

// polymorphic pathing node returned by the lookup service; only vtable
// slot +0x7c (index 31) is used by this call site
class JA_PathingNodeHolder {
public:
    virtual JA_PathingNode* m_vf00();
    virtual JA_PathingNode* m_vf01();
    virtual JA_PathingNode* m_vf02();
    virtual JA_PathingNode* m_vf03();
    virtual JA_PathingNode* m_vf04();
    virtual JA_PathingNode* m_vf05();
    virtual JA_PathingNode* m_vf06();
    virtual JA_PathingNode* m_vf07();
    virtual JA_PathingNode* m_vf08();
    virtual JA_PathingNode* m_vf09();
    virtual JA_PathingNode* m_vf0a();
    virtual JA_PathingNode* m_vf0b();
    virtual JA_PathingNode* m_vf0c();
    virtual JA_PathingNode* m_vf0d();
    virtual JA_PathingNode* m_vf0e();
    virtual JA_PathingNode* m_vf0f();
    virtual JA_PathingNode* m_vf10();
    virtual JA_PathingNode* m_vf11();
    virtual JA_PathingNode* m_vf12();
    virtual JA_PathingNode* m_vf13();
    virtual JA_PathingNode* m_vf14();
    virtual JA_PathingNode* m_vf15();
    virtual JA_PathingNode* m_vf16();
    virtual JA_PathingNode* m_vf17();
    virtual JA_PathingNode* m_vf18();
    virtual JA_PathingNode* m_vf19();
    virtual JA_PathingNode* m_vf1a();
    virtual JA_PathingNode* m_vf1b();
    virtual JA_PathingNode* m_vf1c();
    virtual JA_PathingNode* m_vf1d();
    virtual JA_PathingNode* m_vf1e();
    virtual JA_PathingNode* m_vf1f();
};

// pathing lookup service, held by pointer at +0xa0 of the game service singleton
class JA_PathingLookupSvc {
public:
    JA_PathingNodeHolder* Lookup(JA_PathingRef* ref);
};

struct JA_GameService {
    char _pad0[0xa0];
    JA_PathingLookupSvc* m_lookup;
};

extern JA_GameService* g_pGameService;

// walk-mesh pathing state (this)
struct JA_WalkMeshState {
    char _pad0[0x7c];
    int32_t m_ref_a;
    int32_t m_ref_b;
    int32_t m_ref_id;
    int IsPathingReady();
};

int JA_WalkMeshState::IsPathingReady() {
    if (m_ref_a == -2) {
        if (m_ref_b == -2) {
            JA_PathingRef ref;
            ref.m_id = m_ref_id;
            JA_PathingLookupSvc* svc = g_pGameService->m_lookup;
            JA_PathingNodeHolder* node = svc->Lookup(&ref);
            if (node != 0) {
                if (node->m_vf1f() != 0)
                    return node->m_vf1f()->m_flag_c4 == 0;
            }
        }
    }
    return 0;
}
