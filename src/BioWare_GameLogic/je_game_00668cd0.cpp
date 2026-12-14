// Function: je_game_00668cd0
// Address:  0x00668cd0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:56.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668cd0
/*
 * Notes:
 * CSoundBankEntry::CSoundBankEntry is the default constructor for an audio bank entry record containing an embedded string descriptor followed by two 32-bit integer fields. Using the __thiscall convention with zero stack parameters (ret), it saves this in esi, invokes the default constructor for m_sName at offset +0x00 (12 bytes), and then zeroes m_nFlags at offset +0x10 and m_nChannel at offset +0x0C.
 * 
 * Finally, it returns this in eax per the MSVC C++ constructor ABI and restores esi. No dynamic allocations or external side effects occur in the body beyond m_sName's default constructor.
 * 
 * Under MSVC 7.1 /O2, assigning m_nFlags = 0 followed by m_nChannel = 0 clears eax once via xor eax, eax and emits the exact 9-instruction constructor sequence matching all 20 bytes.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nReserved;

    CExoString();
};

class CSoundBankEntry {
public:
    CExoString m_sName;
    int m_nChannel;
    int m_nFlags;

    CSoundBankEntry();
};

CSoundBankEntry::CSoundBankEntry() {
    m_nFlags = 0;
    m_nChannel = 0;
}
