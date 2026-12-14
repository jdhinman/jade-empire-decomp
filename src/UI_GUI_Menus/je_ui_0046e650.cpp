// Function: je_ui_0046e650
// Address:  0x0046e650 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:35:55.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046e650
/*
 * Notes:
 * Subsystem: User Interface / Control Descriptor (`CUiControlDescriptor::CUiControlDescriptor`).
 * 
 * Role:
 * Default constructor for a 188-byte (`0xbc`) UI control descriptor record. Default-constructs six embedded `CResRef` (16-byte resource reference) members for primary, secondary, highlight, disabled, font, and sound assets, zeros 22 scalar/pointer fields across the structure, and initializes the style/alignment mode field at `+0x74` to `3`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `ESI`, returned in `EAX`):
 *   - `+0x0c`, `+0x20`, `+0x34`, `+0x50`, `+0x9c`, `+0xac`: six `CResRef` members initialized via `CResRef::CResRef()` (`0x654d20`).
 *   - `+0x00..+0x08`, `+0x1c`, `+0x30`, `+0x44..+0x4c`, `+0x60..+0x70`, `+0x78..+0x98`: 22 32-bit fields zeroed to `0`.
 *   - `+0x74`: `int m_nStyleMode` — initialized to `3`.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes `CResRef::CResRef()` in ascending member declaration order for all six `CResRef` fields (`+0x0c`, `+0x20`, `+0x34`, `+0x50`, `+0x9c`, `+0xac`).
 * 2. Loads `0` into `EAX` via `xor eax, eax` and stores `0` to all 22 scalar fields in body assignment order (`+0x1c`, `+0x30`, then `+0x00..+0x98` skipping `+0x74`).
 * 3. Writes immediate `3` to `m_nStyleMode` (`+0x74`) and returns `this` in `EAX`.
 * 
 * Edge Cases & Codegen:
 * - Straight-line leaf-like constructor (no branches, no SEH because `CResRef` has a trivial destructor).
 * - MSVC 7.1 `/O2` reuses a single `xor eax, eax` register across all 22 zero-stores and emits a single immediate store for `+0x74 = 3`.
 */

class CResRef {
public:
    char m_resRef[16];
    CResRef();
};

class CUiControlDescriptor {
public:
    int m_nField00;
    int m_nField04;
    int m_nField08;
    CResRef m_resPrimary;
    int m_nField1c;
    CResRef m_resSecondary;
    int m_nField30;
    CResRef m_resHighlight;
    int m_nField44;
    int m_nField48;
    int m_nField4c;
    CResRef m_resDisabled;
    int m_nField60;
    int m_nField64;
    int m_nField68;
    int m_nField6c;
    int m_nField70;
    int m_nStyleMode;
    int m_nField78;
    int m_nField7c;
    int m_nField80;
    int m_nField84;
    int m_nField88;
    int m_nField8c;
    int m_nField90;
    int m_nField94;
    int m_nField98;
    CResRef m_resFont;
    CResRef m_resSound;

    CUiControlDescriptor();
};

CUiControlDescriptor::CUiControlDescriptor() {
    this->m_nField1c = 0;
    this->m_nField30 = 0;
    this->m_nField00 = 0;
    this->m_nField04 = 0;
    this->m_nField08 = 0;
    this->m_nField44 = 0;
    this->m_nField48 = 0;
    this->m_nField4c = 0;
    this->m_nField60 = 0;
    this->m_nField64 = 0;
    this->m_nField68 = 0;
    this->m_nField6c = 0;
    this->m_nField70 = 0;
    this->m_nField78 = 0;
    this->m_nField7c = 0;
    this->m_nField80 = 0;
    this->m_nField84 = 0;
    this->m_nField88 = 0;
    this->m_nField8c = 0;
    this->m_nField90 = 0;
    this->m_nField94 = 0;
    this->m_nField98 = 0;
    this->m_nStyleMode = 3;
}
