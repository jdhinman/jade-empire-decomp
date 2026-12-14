// Function: je_game_0046e9c0
// Address:  0x0046e9c0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:37.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046e9c0
/*
 * Notes:
 * Subsystem & Role:
 * Animation resource holder destructor CAnimationHolder::~CAnimationHolder in BioWare_GameLogic.cpp. Safely destroys and frees the owned CAnimationData heap object pointed to by offset +0x00 if non-null.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAnimationHolder* with owned CAnimationData* m_pData at +0x00.
 * - CAnimationData::~CAnimationData (0x0046E5D0): non-virtual __thiscall destructor.
 * - operator delete (0x006B2306): CRT heap deallocator.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pData from [ecx] into ESI and checks for NULL.
 * 2. If non-null, invokes CAnimationData::~CAnimationData() on ESI and passes ESI to operator delete (add esp, 4).
 * 3. Restores ESI and returns.
 * 
 * Compiler Codegen Notes:
 * Standard C++ delete on a class with a non-virtual destructor emits the exact 11-instruction null-check, destructor call, and operator delete sequence.
 */

class CAnimationData {
public:
    ~CAnimationData();
};

class CAnimationHolder {
public:
    CAnimationData* m_pData;
    ~CAnimationHolder();
};

CAnimationHolder::~CAnimationHolder() {
    delete m_pData;
}
