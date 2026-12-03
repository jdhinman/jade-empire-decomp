// Function: je_crt_00695a50
// Address:  0x00695a50 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:02.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695a50
/*
 * Notes:
 * Purpose: CResourceOwner::sub_00695a50 orchestrates a transient 0xEC-byte (236-byte) resource worker object (CResourceWorker) for a single operation using the owner (`this` in ECX) and one stack-passed context pointer (`[esp+0x1c]`). It allocates the worker on the heap via `operator new(0xEC)` (`je_crt_006b27aa`) and invokes its default constructor (`je_res_0069bcb0`). After binding `worker->m_owner = this` (offset `+0x00`) and `worker->m_context = context` (offset `+0x04`), it calls `BeginWork()` (`je_res_0069bdf0`). If `BeginWork()` returns `1`, it repeatedly calls `StepWork()` (`je_res_0069c230`) while it returns `1`, then calls `EndWork()` (`je_res_00697c00`). Regardless of whether `BeginWork()` succeeded, it clears `m_context` (`+0x04`) and `m_owner` (`+0x00`) to null, calls `ReleaseWork()` (`je_res_0069b370`), and frees the worker via `operator delete` (`je_crt_006b2306`).
 * 
 * Struct offsets: `CResourceWorker` is `0xEC` bytes total, with `m_owner` at `+0x00` (4 bytes), `m_context` at `+0x04` (4 bytes), and `0xE4` bytes of internal state from `+0x08` through `+0xEB`.
 * 
 * ABI and codegen rationale: Compiled as a `__thiscall` member function (`ret 0x4`) under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`). The SEH frame (`fs:0`, state `0` around the constructor call and `-1` afterward) is emitted automatically by `/EHsc` for `new CResourceWorker()` because the constructor is non-trivial and can throw, requiring `operator delete` cleanup on exception. Critically, `CResourceWorker` has a trivial destructor, so `delete worker` lowers directly to `push esi; call operator delete` without emitting a redundant `test esi, esi` null guard; resource teardown is instead performed explicitly via `ReleaseWork()`.
 * 
 * Edge cases: If `operator new(0xEC)` returns `NULL`, `worker` becomes `0` and the subsequent stores to `[esi]` and `[esi+0x4]` are not null-checked, which would dereference null under out-of-memory conditions. Any mod hooking `BeginWork()` or `StepWork()` must return exactly `1` to continue processing; any other value (not merely `0`) exits the loop or skips `EndWork()`, while `ReleaseWork()` and deallocation always execute.
 */

#include "je_common.h"

class CResourceOwner;

struct CResourceWorker {
    CResourceOwner* m_owner;
    void* m_context;
    uint8_t m_data[0xE4];

    CResourceWorker();
    int BeginWork();
    int StepWork();
    void EndWork();
    void ReleaseWork();
};

class CResourceOwner {
public:
    void sub_00695a50(void* context);
};

void CResourceOwner::sub_00695a50(void* context) {
    CResourceWorker* worker = new CResourceWorker();
    worker->m_owner = this;
    worker->m_context = context;
    if (worker->BeginWork() == 1) {
        while (worker->StepWork() == 1) {
        }
        worker->EndWork();
    }
    worker->m_context = 0;
    worker->m_owner = 0;
    worker->ReleaseWork();
    delete worker;
}
