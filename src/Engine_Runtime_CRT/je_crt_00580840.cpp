// Function: je_crt_00580840
// Address:  0x00580840 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:06.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580840
/*
 * Notes:
 * Purpose: This __thiscall member function (je_crt_00580840) is a forwarding wrapper that accepts two 12-byte non-trivial value objects (copy-constructible and destructible) and forwards them by value to an inner __thiscall member method along with a pointer to the member located at offset +0x1400 within `this`. Struct layout: `TargetObject` contains a field or embedded subobject at byte offset 0x1400 (`lea eax, [esi+0x1400]`), and `Value12` has size 0x0C (12 bytes) with out-of-line copy constructor and destructor. ABI and codegen rationale: Under MSVC .NET 2003 (/O2 /EHsc), passing two 12-byte non-trivial objects by value results in `ret 0x18` callee cleanup and installs an SEH frame (`fs:0x0`) to unwind both incoming parameters and outgoing by-value copies constructed via `sub esp, 0x0c` and copy-constructor calls. MSVC allocates 8 local bytes (`sub esp, 0x8`) to save the stack addresses of outgoing argument temporaries for EH unwind funclets, updates the SEH state (-1 -> 1 -> 2 -> 1 -> 0 -> -1) using DWORD stores for -1 transitions and BYTE stores for small states, and destroys `first` then `second` after the forwarded call. Edge cases: If either outgoing copy constructor throws, the SEH unwind table destroys any constructed temporary copy and both incoming parameters in reverse order; the function returns void and does not preserve eax across destructors.
 */

#include "je_common.h"

struct Value12 {
    int m_a;
    int m_b;
    int m_c;
    Value12(const Value12& other);
    ~Value12();
};

struct TargetObject {
    char m_pad[0x1400];
    int m_targetField;

    void ForwardCall(Value12 first, Value12 second, int* targetField);
    void je_crt_00580840(Value12 first, Value12 second);
};

void TargetObject::je_crt_00580840(Value12 first, Value12 second) {
    ForwardCall(first, second, &m_targetField);
}
