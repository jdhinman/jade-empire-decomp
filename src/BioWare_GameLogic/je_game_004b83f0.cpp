// Function: je_game_004b83f0
// Address:  0x004b83f0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:49.925Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b83f0
/*
 * Notes:
 * CCreature::TrimStyleArray resizes the creature's embedded combat style array to match its current active style count. Using the __thiscall convention with zero stack parameters (ret), the method reads the 32-bit integer m_nStyleCount at offset +0x488 on CCreature and passes it to CStyleArray::Resize invoked on the embedded m_aStyles subobject located at offset +0x484.
 * 
 * Because CStyleArray is an embedded member at +0x484, the compiler computes the subobject this pointer via add ecx, 0x484 after pushing m_nStyleCount onto the stack, then calls Resize directly. There are no null checks, loops, or additional side effects outside Resize.
 * 
 * Under MSVC 7.1 /O2, declaring CStyleArray as a 4-byte or empty member before m_nStyleCount at +0x488 emits the exact 5-instruction sequence (mov eax, [ecx+0x488]; push eax; add ecx, 0x484; call Resize; ret) matching all 19 bytes.
 */

class CStyleArray {
public:
    void Resize(int nNewSize);
};

class CCreature {
public:
    unsigned char m_pad000[0x484];
    CStyleArray m_aStyles;
    int m_nStyleCount;

    void TrimStyleArray();
};

void CCreature::TrimStyleArray() {
    m_aStyles.Resize(m_nStyleCount);
}
