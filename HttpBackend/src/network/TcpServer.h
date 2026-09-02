#pragma once

#include <memory>
#include <thread>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <iostream>
#include "ClientSession.h"

class TcpServer
{
public:
    explicit TcpServer();

    bool Start();
    void Stop();
    ~TcpServer();

private:
    SOCKET listenSocket_;
    bool SetupConfig(sockaddr_in& addr);
    bool CreateSocketToListen();
    bool BindSocket(sockaddr_in& addr);
    bool IsListen();
    void ClientManage();
    void PrintClientIP(SOCKET clientSocket);
};