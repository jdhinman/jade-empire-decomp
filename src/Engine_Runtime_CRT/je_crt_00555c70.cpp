// Function: je_crt_00555c70
// Address:  0x00555c70 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:25.994Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555c70
/*
 * Notes:
 * PackFileTimeLocal converts a Windows UTC FILETIME timestamp into local time and packs the calendar date and time fields into a compact 32-bit unsigned bitfield. Parameters: 8-byte FILETIME ftUtc passed by value (__cdecl). It calls Win32 FileTimeToSystemTime(&ftUtc, &stUtc) and SystemTimeToTzSpecificLocalTime(NULL, &stUtc, &stLocal) into two 16-byte SYSTEMTIME structs on the 0x20-byte stack frame. It then packs the local fields from MSB to LSB: (wYear - 22) in the top 6 bits, wMonth (4 bits, & 0xf), wDay (5 bits, & 0x1f), wHour (5 bits, & 0x1f), wMinute (6 bits, & 0x3f), and wSecond (6 bits, & 0x3f), returning the packed 32-bit timestamp in eax. Used by the savegame UI subsystem to store sortable local timestamps in compact 32-bit metadata slots.
 */

#include <windows.h>

unsigned int __cdecl PackFileTimeLocal(FILETIME ftUtc) {
    SYSTEMTIME stUtc;
    SYSTEMTIME stLocal;
    FileTimeToSystemTime(&ftUtc, &stUtc);
    SystemTimeToTzSpecificLocalTime(0, &stUtc, &stLocal);
    unsigned int nPacked = (unsigned int)(stLocal.wYear - 22);
    nPacked = (nPacked << 4) | (stLocal.wMonth & 0xf);
    nPacked = (nPacked << 5) | (stLocal.wDay & 0x1f);
    nPacked = (nPacked << 5) | (stLocal.wHour & 0x1f);
    nPacked = (nPacked << 6) | (stLocal.wMinute & 0x3f);
    nPacked = (nPacked << 6) | (stLocal.wSecond & 0x3f);
    return nPacked;
}
