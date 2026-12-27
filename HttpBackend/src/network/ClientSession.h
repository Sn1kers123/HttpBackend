#pragma once
#pragma once
#include <WinSock2.h>
#include <WS2tcpip.h>
#include <iostream>
#include "../http/reader/HttpReader.h"
#include "../http/parser/HttpParser.h"

class ClientSession
{
public:
	explicit ClientSession(SOCKET clientSocket);
	void Run();
private:
	SOCKET clientSocket_;
};
