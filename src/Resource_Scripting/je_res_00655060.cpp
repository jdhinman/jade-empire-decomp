// Function: je_res_00655060
// Address:  0x00655060 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:34:57.555Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655060
/*
 * Notes:
 * Subsystem & Role:
 * Aurora resource identifier copy-assignment operator (`CResRef::operator=(const CResRef&)`). Copies a 16-byte fixed-width resource reference, normalizes lowercase ASCII letters to uppercase, zero-fills any trailing bytes after the first NUL terminator, and returns the updated `CResRef` by value.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): destination 16-byte `CResRef` (`unsigned char m_szResRef[16]`).
 * - Hidden return-value pointer (`[esp+0x08]` after `push esi`): caller-allocated 16-byte `CResRef` sret buffer, also returned in `eax`.
 * - `rhs` (`[esp+0x08]` on entry): `const CResRef&` source reference.
 * 
 * Algorithm & Side Effects:
 * 1. Copies all 16 bytes from `rhs.m_szResRef` into `this->m_szResRef` as four 32-bit dwords.
 * 2. Iterates `i` from `0` to `15`:
 *    - If `m_szResRef[i] == 0`, clears the remaining `15 - i` trailing bytes via `memset(&m_szResRef[i + 1], 0, 15 - i)` and breaks out of the loop so canonical `CResRef` comparisons can operate on raw 16-byte blocks.
 *    - If `m_szResRef[i]` is lowercase ASCII (`> 0x60 && < 0x7B`, i.e., `'a'..'z'`), subtracts `0x20` to convert it to uppercase `'A'..'Z'`.
 * 3. Copies `*this` (4 dwords) into the hidden sret buffer and returns that pointer in `eax` (`ret 0x8`).
 * 
 * Compiler Codegen Details:
 * - MSVC `/Oi` expands `memset` inline to `rep stosd` + `rep stosb` with `push edi` / `pop edi` localized to the NUL-tail cold branch.
 */

#include <string.h>

struct SResRefRaw {
    unsigned char m_szResRef[16];
};

class CResRef {
public:
    unsigned char m_szResRef[16];

    CResRef operator=(const CResRef& rhs);
};

CResRef CResRef::operator=(const CResRef& rhs) {
    *(SResRefRaw*)m_szResRef = *(const SResRefRaw*)rhs.m_szResRef;
    for (unsigned int i = 0; i < 16; i++) {
        unsigned char c = m_szResRef[i];
        if (c == 0) {
            memset(&m_szResRef[i + 1], 0, 15 - i);
            break;
        }
        if (c > 0x60 && c < 0x7b) {
            m_szResRef[i] = c - 0x20;
        }
    }
    return *this;
}
