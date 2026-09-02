#include "ClientSession.h"

ClientSession::ClientSession(SOCKET clientSocket):clientSocket_(clientSocket)
{
}

void ClientSession::Run()
{
    HttpReader reader(clientSocket_);
   
    while (true)
    {
        auto rawRequest = reader.Read();

        if (rawRequest.status == HttpReadStatus::ConnectionClosed)
        {
            std::cout << "Client disconnected\n";
            break;
        }
        else if (rawRequest.status == HttpReadStatus::ReceiveError)
        {
            std::cout << "recv error: \n";
            break;
        }
        else if (rawRequest.status == HttpReadStatus::RequestTooLarge)
        {
            std::cout << "RequestTooLarge!\n";
            break;
        }
        else if (rawRequest.status == HttpReadStatus::InvalidRequest)
        {
            std::cout << "Invalid request!\n";
            break;
        }
        std::cout << rawRequest.request << "\n";
    }

    closesocket(clientSocket_);
}
