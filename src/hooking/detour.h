#pragma once

// ---------------------------------------------------------------------------
// hooking/detour.h
// Minimal x86 inline-hooking (5-byte JMP) trampoline used to redirect calls
// into RakNet's packet-processing functions to this plugin's handlers.
// ---------------------------------------------------------------------------

void* Detour(unsigned char* src, unsigned char* dst, int num);
void Retour(unsigned char* src, unsigned char** all, int num);
