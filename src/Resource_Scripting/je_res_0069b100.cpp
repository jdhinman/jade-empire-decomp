// Function: je_res_0069b100
// Address:  0x0069b100 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:12:45.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b100
/*
 * Notes:
 * Purpose: this is the compiler-generated scalar deleting destructor (the ??_G entry, hidden int flag argument) for a Resource_Scripting wrapper class whose vtable lives at 0x715530 and whose plain destructor sits at 0x69b160. Calling convention: __thiscall, this arrives in ECX, the delete-flag is the single stack argument cleaned with ret 0x4. Behavior: the frame is frameless (push esi / mov esi,ecx only). The destructor first restores the vptr into [esi], tests the owned object pointer at +8, and if the token at +4 is nonzero calls the object's Unregister method (thiscall, ECX still holds the loaded +8 object) and clears +4. It then calls Release(object) on the global registry singleton (ECX = global pointer, object pushed as the sole stack argument); only when Release returns 0 does it delete the object and clear +8. Deletion must go through the virtual destructor slot 0, so CObject declares virtual ~CObject() but never defines it in this TU; defining even an empty body would devirtualize delete into a direct operator delete call and break the match. Ordinary user code should just delete a CWrapper* or just let it go out of scope and let the compiler emit this scalar-deleting entry itself; the tail (test BYTE [esp+8],1; push esi; call free; add esp,4; mov eax,esi) is compiler boilerplate, not hand-written logic. Invariants: +8 == 0 makes the whole body a no-op apart from the vptr store; +4 is cleared only on the unregister path; +8 is cleared only after a successful release-and-delete.
 */

// Resource_Scripting: deleting destructor of a registered resource wrapper.

struct CRegistry {
    int Release(void* p);
};

struct CObject {
    void Unregister();
    // Undefined in this TU on purpose: defining it would let the compiler
    // devirtualize the `delete` in CWrapper's destructor.
    virtual ~CObject();
};

struct CWrapper {
    virtual ~CWrapper();
    void* m_p4;
    CObject* m_p8;
};

extern CRegistry* g_pRegistry;

CWrapper::~CWrapper()
{
    if (m_p8) {
        if (m_p4) {
            m_p8->Unregister();
            m_p4 = 0;
        }
        if (g_pRegistry->Release(m_p8) == 0) {
            delete m_p8;
            m_p8 = 0;
        }
    }
}
