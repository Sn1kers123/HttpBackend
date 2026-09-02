#include "TcpServer.h"

TcpServer::TcpServer() :listenSocket_(INVALID_SOCKET)
{
}

bool TcpServer::Start()
{
	WSADATA wsaData;

	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		std::cerr << "Error WSAStartup \n";
		return false;
	}

	sockaddr_in addr{};
	if (!SetupConfig(addr)) 
	{
		return false;
	}

	if (!CreateSocketToListen())
	{
		return false;
	}

	if (!BindSocket(addr))
	{
		return false;
	}

	if (!IsListen())
	{
		return false;
	}

	ClientManage();

	return true;
}

void TcpServer::Stop()
{
	if (listenSocket_ != INVALID_SOCKET)
	{
		closesocket(listenSocket_);
		listenSocket_ = INVALID_SOCKET;
	}

	WSACleanup();
}

TcpServer::~TcpServer()
{
	Stop();
}

bool TcpServer::SetupConfig(sockaddr_in & addr)
{
	addr.sin_family = AF_INET;
	addr.sin_port = htons(8080);
	
	if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
		std::cerr << "Invalid address\n";
		return false;
	}

	return true;
}

bool TcpServer::CreateSocketToListen()
{
	listenSocket_ = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (listenSocket_ == INVALID_SOCKET)
	{
		std::cerr << "socket() failed\n";
		return false;
	}

	return true;
}

bool TcpServer::BindSocket(sockaddr_in& addr)
{
	if (bind(listenSocket_,
		reinterpret_cast<sockaddr*>(&addr),
		sizeof(addr)) == SOCKET_ERROR)
	{
		std::cerr << "bind() failed\n";
		return false;
	}

	return true;
}

bool TcpServer::IsListen()
{
	if (listen(listenSocket_, SOMAXCONN) == SOCKET_ERROR)
	{
		std::cerr << "listen() failed\n";
		return false;
	}

	return true;
}

void TcpServer::ClientManage()
{
	sockaddr_in clientAddr{};
	int clientAddrSize = sizeof(clientAddr);

	while (true)
	{
		SOCKET clientSocket = accept(listenSocket_, reinterpret_cast<sockaddr*>(&clientAddr), &clientAddrSize);
		if (clientSocket == INVALID_SOCKET)
		{
			std::cerr << "accept() failed: "
				<< WSAGetLastError()
				<< '\n';
			continue;
		}
		std::cout << "Client connected!\n";
		PrintClientIP(clientSocket);
		ClientSession session(clientSocket);
		session.Run();
	}
}

void TcpServer::PrintClientIP(SOCKET clientSocket)
{
	sockaddr_in addr;
	int addrLen = sizeof(addr);

	if (getpeername(clientSocket, (sockaddr*)&addr, &addrLen) == 0) {
		char ipStr[INET_ADDRSTRLEN];

		inet_ntop(AF_INET, &addr.sin_addr, ipStr, sizeof(ipStr));

		int port = ntohs(addr.sin_port);

		std::cout << "IP: " << ipStr << ", Port: " << port << std::endl;
	}
	else {
		std::cerr << "error getpeername: " << WSAGetLastError() << std::endl;
	}
}
