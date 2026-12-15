// Function: je_game_00408f20
// Address:  0x00408f20 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:05:38.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408f20
/*
 * Notes:
 * CClientAppConfig::~CClientAppConfig() is a compiler-optimized destructor for a client application configuration/state object whose sole non-trivial member is an embedded CExoString at offset +0x88.
 * 
 * Parameters & Layout:
 * - Calling convention: __thiscall (`this` in `ecx`, 0 stack arguments, returns void).
 * - Member layout: `m_sActiveProfile` (`CExoString`, 8 bytes: `char* m_sString` + `unsigned int m_nBufferLength`) at offset `+0x88`.
 * 
 * Algorithm & Side Effects:
 * - Adjusts `this` by `+0x88` (`add ecx, 0x88`) and tail-jumps directly to `CExoString::~CExoString()` (`0x5a1a50`), which releases the heap-allocated string buffer if non-null via `operator delete`.
 * - Because all other members in the `+0x00..+0x87` range are trivially destructible and the destructor body is empty, MSVC 7.1 (/O2) performs sibling tail-call optimization, collapsing the entire destructor into two instructions (11 bytes) with no stack frame or SEH registration.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;

    ~CExoString();
};

class CClientAppConfig {
public:
    unsigned char m_pad00[0x88];
    CExoString m_sActiveProfile;

    ~CClientAppConfig();
};

CClientAppConfig::~CClientAppConfig() {
}
