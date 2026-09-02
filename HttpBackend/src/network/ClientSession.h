#pragma once
#pragma once
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <iostream>
#include "../http/parser/HttpReader.h"

class ClientSession
{
public:
	explicit ClientSession(SOCKET clientSocket);
	void Run();
private:
	SOCKET clientSocket_;
};
