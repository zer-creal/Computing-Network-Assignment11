#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <time.h>

#pragma comment(lib, "ws2_32.lib")

unsigned __int64 stringToNtpTimestamp(const std::string& timeStr) {
    int year, month, day, hour, minute, second;
    sscanf(timeStr.c_str(), "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
    
    struct tm tm_time = {0};
    tm_time.tm_year = year - 1900;
    tm_time.tm_mon = month - 1;
    tm_time.tm_mday = day;
    tm_time.tm_hour = hour;
    tm_time.tm_min = minute;
    tm_time.tm_sec = second;
    
    time_t unix_time = mktime(&tm_time);
    unsigned __int64 ntp_time = (unsigned __int64)(unix_time + 2208988800ULL) * 10000000ULL;
    return ntp_time;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " \"YYYY-MM-DD HH:MM:SS\"" << std::endl;
        return 1;
    }

    std::string timeStr = argv[1];
    unsigned __int64 ntp_time = stringToNtpTimestamp(timeStr);

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cout << "WSAStartup failed" << std::endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (serverSocket == INVALID_SOCKET) {
        std::cout << "Socket creation failed" << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(123);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cout << "Bind failed. Please run as administrator." << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "NTP Server running on port 123..." << std::endl;
    std::cout << "Provided time: " << timeStr << std::endl;
    std::cout << "Press Ctrl+C to exit" << std::endl;

    char buffer[48];
    sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);

    while (true) {
        recvfrom(serverSocket, buffer, 48, 0, (sockaddr*)&clientAddr, &clientAddrSize);
        
        memset(buffer, 0, 48);
        buffer[0] = 0x1C;
        
        unsigned __int64 ts = htonll(ntp_time);
        memcpy(buffer + 40, &ts, 8);
        
        sendto(serverSocket, buffer, 48, 0, (sockaddr*)&clientAddr, clientAddrSize);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}