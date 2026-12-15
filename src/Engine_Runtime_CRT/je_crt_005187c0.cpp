// Function: je_crt_005187c0
// Address:  0x005187c0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:56:14.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005187c0
/*
 * Notes:
 * Role & Subsystem:
 * CCameraHookAnchor::CCameraHookAnchor (Engine_Runtime_CRT.cpp, VA 0x005187c0, 56 bytes, called from VA 0x0046ff70) is the default constructor for a camera hook anchor object in the Aurora camera/model attachment system. It initializes the 32-byte base camera anchor state to zero, sets the default attachment node name to "camerahook", clears the cached node pointer, and tags the camera anchor type as 3.
 * 
 * Parameters & Layout:
 * - `__thiscall` constructor (`this` in `ECX`, no stack arguments, returns `this` in `EAX`).
 * - Offsets `+0x00..+0x1c` (8 DWORDs): `CCameraAnchorBase` fields, all zero-initialized by the inlined base constructor (`+0x00` is `m_nCameraType`).
 * - Offset `+0x20` (12 bytes): `CExoString m_sHookName`, constructed via `CExoString::CExoString(const char*)` (VA 0x006534b0) with the string literal `"camerahook"` (VA 0x006e3260).
 * - Offset `+0x2c` (4 bytes): `void* m_pHookNode`, initialized to `NULL`.
 * 
 * Algorithm & Side Effects:
 * 1. Inline-constructs `CCameraAnchorBase`, zeroing all eight 32-bit fields from `+0x00` through `+0x1c`.
 * 2. Constructs `m_sHookName("camerahook")` at `+0x20`.
 * 3. Sets `m_pHookNode` (`+0x2c`) to `NULL` and sets `m_nCameraType` (`+0x00`) to `3`.
 * 4. Returns `this` in `EAX`.
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) preserves `this` in `ESI` and zero in `EDI`, schedules `push "camerahook"` and `lea ecx, [esi+0x20]` before the eight zero stores to `[esi+0x00..0x1c]`, invokes `CExoString(const char*)`, writes `edi` (0) to `[esi+0x2c]`, pops `edi`, writes `3` to `[esi]`, and returns `esi` in `eax`. No SEH frame is emitted because no throwing operations follow `m_sHookName` construction.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* pszSource);
};

class CCameraAnchorBase {
public:
    int m_nCameraType;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;
    int m_nField18;
    int m_nField1C;

    CCameraAnchorBase() {
        m_nCameraType = 0;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_nField10 = 0;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 0;
    }
};

class CCameraHookAnchor : public CCameraAnchorBase {
public:
    CExoString m_sHookName;
    void* m_pHookNode;

    CCameraHookAnchor();
};

CCameraHookAnchor::CCameraHookAnchor()
    : CCameraAnchorBase()
    , m_sHookName("camerahook")
{
    m_pHookNode = 0;
    m_nCameraType = 3;
}
