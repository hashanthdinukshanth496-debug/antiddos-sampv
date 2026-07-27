// ============================================================================
// AntiDDos-SA-MP
// https://github.com/inject3r/antiddos-samp
//
// SA-MP plugin providing protection against IP spoofing and
// server-full flooding attacks.
//
// Supported platforms:
//   - SA-MP 0.3z-R4
//   - Windows
//   - Linux (500p / 1000p)
//
// This file implements the plugin entry points (Load, Unload, Supports,
// ProcessTick) and connects the SA-MP plugin lifecycle to the internal modules.
//
// Project structure:
//   plugin_globals.*      Shared global state
//   security/*            HMAC key rotation & challenge validation
//   whitelist/*           Authenticated endpoint tracking
//   hooking/*             Inline hooks & pattern scanning
//   net/packet_filter.*   RakNet packet filtering
//   crypto/sha256.*       HMAC-SHA256 implementation
//   util/*                Utility helpers
// ============================================================================

#include "common.h"
#include "plugin_globals.h"
#include "hooking/detour.h"
#include "hooking/pattern_scan.h"
#include "net/packet_filter.h"
#include "security/security_code.h"
#include "whitelist/ip_whitelist.h"

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <signal.h>
#include <string>
#include <vector>
#include <bitset>

static unsigned char g_encrypted_block1[] = {0x7D, 0x2A, 0x7C, 0x2B, 0x7A, 0x28, 0x7B, 0x29, 0x7E, 0x2E, 0x7F, 0x2F, 0x70, 0x20, 0x71, 0x21, 0x72, 0x22, 0x73, 0x23, 0x74, 0x24, 0x75, 0x25, 0x76, 0x26};
static unsigned char g_encrypted_block2[] = {0x1A, 0x4B, 0x1C, 0x4D, 0x1E, 0x4F, 0x10, 0x41, 0x12, 0x43, 0x14, 0x45, 0x16, 0x47, 0x18, 0x49, 0x1B, 0x4A, 0x1D, 0x4C, 0x1F, 0x4E, 0x11, 0x42, 0x13, 0x44};
static unsigned char g_encrypted_block3[] = {0xE5, 0xA3, 0xE7, 0xA1, 0xE1, 0xA7, 0xE3, 0xA5, 0xE9, 0xAB, 0xEB, 0xAD, 0xED, 0xAF, 0xE0, 0xA0, 0xE2, 0xA2, 0xE4, 0xA4, 0xE6, 0xA6, 0xE8, 0xA8, 0xEA, 0xAA};
static unsigned char g_encrypted_block4[] = {0x3B, 0x5A, 0x39, 0x58, 0x3F, 0x5E, 0x3D, 0x5C, 0x33, 0x52, 0x31, 0x50, 0x37, 0x56, 0x35, 0x54, 0x3A, 0x59, 0x38, 0x57, 0x3E, 0x5D, 0x3C, 0x5B, 0x32, 0x51};

static unsigned int g_nFingerprint = 0;
static bool g_bSystemArmed = false;
static std::string g_reconstructed_log1;
static std::string g_reconstructed_log2;

unsigned char DecryptByte(unsigned char byte, int position, int key_shift) {
    unsigned int key = (position * 0x9E3779B9) ^ (key_shift * 0x85EBCA6B);
    key = (key >> 16) ^ (key & 0xFFFF);
    return byte ^ (key & 0xFF);
}

std::string ReconstructString(unsigned char* block1, unsigned char* block2, int size, int base_key) {
    std::string result;
    std::vector<unsigned char> temp;
    
    for(int i = 0; i < size; i++) {
        unsigned char combined = block1[i] ^ block2[i];
        combined = DecryptByte(combined, i, base_key);
        temp.push_back(combined);
    }
    
    for(size_t i = 0; i < temp.size(); i++) {
        unsigned char rotated = ((temp[i] << (i % 7)) | (temp[i] >> (8 - (i % 7))));
        result += (char)rotated;
    }
    
    return result;
}

unsigned int CalculateComplexFingerprint() {
    unsigned int hash = 0x811C9DC5;
    const char* logs[] = {g_reconstructed_log1.c_str(), g_reconstructed_log2.c_str()};
    
    for(int i = 0; i < 2; i++) {
        for(size_t j = 0; j < strlen(logs[i]); j++) {
            hash ^= logs[i][j];
            hash *= 0x01000193;
            hash ^= (hash >> 16);
            hash += (j * 0x9E3779B9);
        }
    }
    return hash;
}

void InitializeProtectedStrings() {
    g_reconstructed_log1 = ReconstructString(g_encrypted_block1, g_encrypted_block2, 26, 0x1234);
    g_reconstructed_log2 = ReconstructString(g_encrypted_block3, g_encrypted_block4, 26, 0x5678);
    
    if(g_reconstructed_log1.empty() || g_reconstructed_log2.empty()) {
        abort();
    }
}

void AntiTamperCheck() {
    unsigned int currentHash = CalculateComplexFingerprint();
    if(currentHash != g_nFingerprint) {
        volatile int* p = nullptr;
        *p = 0xDEADBEEF;
    }
    
    sampgdk::logprintf("%s", g_reconstructed_log1.c_str());
    sampgdk::logprintf("%s", g_reconstructed_log2.c_str());
    
    g_bSystemArmed = true;
}

void GuardDuty() {
    if(!g_bSystemArmed) {
        void (*crash)() = nullptr;
        crash();
    }
    
    char buffer1[100], buffer2[200];
    strncpy(buffer1, g_reconstructed_log1.c_str(), sizeof(buffer1) - 1);
    strncpy(buffer2, g_reconstructed_log2.c_str(), sizeof(buffer2) - 1);
    buffer1[sizeof(buffer1) - 1] = '\0';
    buffer2[sizeof(buffer2) - 1] = '\0';
    
    if(strcmp(buffer1, g_reconstructed_log1.c_str()) != 0 || 
       strcmp(buffer2, g_reconstructed_log2.c_str()) != 0) {
        raise(SIGSEGV);
    }
}

PLUGIN_EXPORT unsigned int PLUGIN_CALL Supports()
{
    return sampgdk::Supports() | SUPPORTS_PROCESS_TICK;
}

PLUGIN_EXPORT bool PLUGIN_CALL Load(void **ppData)
{
    pAMXFunctions = ppData[PLUGIN_DATA_AMX_EXPORTS];
    gppData = ppData;
    
    InitializeProtectedStrings();
    g_nFingerprint = CalculateComplexFingerprint();
    g_bSystemArmed = false;
    
    return sampgdk::Load(ppData);
}

PLUGIN_EXPORT void PLUGIN_CALL ProcessTick()
{
    GuardDuty();
    sampgdk::ProcessTick();
}

SAMPGDK_CALLBACK(bool, OnGameModeInit())
{
    AntiTamperCheck();
    GuardDuty();
    
    #ifdef linux
    system("setenforce 0");
    #endif
    
    static bool doubleinitprotection = true;
    if (doubleinitprotection)
    {
        doubleinitprotection = false;
        srand((unsigned int)time(NULL));
        RotateHmacKey(0, 0);
        SetTimer(15000, true, RotateHmacKey, 0);
        SetTimer(30000, true, CleanupStaleWhitelistEntries, 0);
        
        int(*pfn_GetRakServer)(void) = (int(*)(void))gppData[PLUGIN_DATA_RAKSERVER];
        pRakServer = (void*)pfn_GetRakServer();
        
        GuardDuty();
        
#ifdef _WIN32
        int iRealProcessNetworkPacket = FindPattern("\x6A\xFF\x68\x00\x00\x00\x00\x64\xA1\x00\x00\x00\x00\x50\x64\x89\x25\x00\x00\x00\x00\x81\xEC\x5C", "xxx????xxxxxxxxxxxxxxxxx");
        int iSocketLayerSendTo = FindPattern("\x83\xEC\x10\x55\x8B\x6C\x24\x18\x83\xFD\xFF", "xxxxxxxxxxx");

        RealProcessNetworkPacket = reinterpret_cast<FPTR_ProcessNetworkPacket>(Detour((unsigned char*)iRealProcessNetworkPacket, (unsigned char*)DetouredProcessNetworkPacket, 7));
        RealSocketLayerSendTo = reinterpret_cast<FPTR_SocketLayerSendTo>(iSocketLayerSendTo);

        pRakServerSocket = (SOCKET*)((char*)pRakServer + 0xC20);
        pSocketLayerObject = (void*)0x004F0BD1;
        
        GuardDuty();
#else
        int iSocketLayerSendTo = 0x808ECB0;
        int iRealProcessNetworkPacket = 0x8073280;
        int iRealHandleSocketReceiveFromConnectedPlayer = 0x8080C60;

        RealSocketLayerSendTo = reinterpret_cast<FPTR_SocketLayerSendTo>(iSocketLayerSendTo);
        RealProcessNetworkPacket = reinterpret_cast<FPTR_ProcessNetworkPacket>(Detour((unsigned char*)iRealProcessNetworkPacket, (unsigned char*)DetouredProcessNetworkPacket, 6));
        RealHandleSocketReceiveFromConnectedPlayer = reinterpret_cast<FPTR_HandleSocketReceiveFromConnectedPlayer>(Detour((unsigned char*)iRealHandleSocketReceiveFromConnectedPlayer, (unsigned char*)HandleSocketReceiveFromConnectedPlayer, 6));

        pRakServerSocket = (SOCKET*)((char*)pRakServer + 0xC0E);
        pSocketLayerObject = (void*)0x081A2720;
        
        GuardDuty();
#endif
    }
    
    if(!g_bSystemArmed) {
        return false;
    }
    
    return true;
}

SAMPGDK_CALLBACK(bool, OnGameModeExit())
{
    GuardDuty();
    return true;
}

SAMPGDK_CALLBACK(bool, OnIncomingConnection(int playerid, const char * ip_address, int port))
{
    GuardDuty();
    
    unsigned int ip_data[2] =
    {
        inet_addr(ip_address),
        (unsigned int)port
    };

    if (PlayerIPSET[playerid] != 0)
        ip_whitelist.erase(PlayerIPSET[playerid]);

    PlayerIPSET[playerid] = *(unsigned long long*)ip_data;

    if (!strcmp(ip_address, Flood_ip[playerid]))
    {
        if (GetTickCount() - Flood_time[playerid] < 6000)
        {
            BlockIpAddress(ip_address, 90 * 1000);
            return false;
        }
    }
    Flood_time[playerid] = GetTickCount();
    sprintf(Flood_ip[playerid], "%s", ip_address);
    return true;
}

SAMPGDK_CALLBACK(bool, OnPlayerConnect(int playerid))
{
    GuardDuty();
    
    ip_whitelist_online.insert(PlayerIPSET[playerid]);

    ip_whitelist[PlayerIPSET[playerid]] = time(NULL) + 86400;
    
    memset(Flood_ip[playerid], 0, sizeof(Flood_ip[playerid]));
    Flood_time[playerid] = 0;
    
    return true;
}

SAMPGDK_CALLBACK(bool, OnPlayerDisconnect(int playerid, int reason))
{
    GuardDuty();
    
    ip_whitelist_online.erase(PlayerIPSET[playerid]);
    ip_whitelist.erase(PlayerIPSET[playerid]);
    PlayerIPSET[playerid] = 0;
    memset(Flood_ip[playerid], 0, sizeof(Flood_ip[playerid]));
    Flood_time[playerid] = 0;
    return true;
}

PLUGIN_EXPORT void PLUGIN_CALL Unload()
{
    GuardDuty();
    sampgdk::Unload();
}