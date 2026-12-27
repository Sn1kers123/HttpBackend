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

        HttpParser parser;
        HttpParseResult request = parser.Parse(std::move(rawRequest.request));

        if (request.status == HttpParseStatus::Ok)
        {
            std::cout << "Method: "
                << MethodToString(request.request.method)
                << '\n';

            std::cout << "Path: "
                << request.request.path
                << '\n';

            std::cout << "Version: "
                << request.request.version
                << '\n';

            for (const auto& [key, value] : request.request.headers)
            {
                std::cout << key
                    << ": "
                    << value
                    << '\n';
            }

            std::cout << request.request.body << "\n";
        }

       
    }

    closesocket(clientSocket_);
}
