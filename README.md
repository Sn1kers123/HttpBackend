# HttpBackend

An HTTP/1.1 server written from scratch in C++20 on top of WinSock2, without frameworks or HTTP libraries.

This is a learning project: the goal is to understand how HTTP works over TCP by writing the request reader and parser myself.

> **Status: in progress.** The server accepts connections, reads HTTP requests from the TCP stream and parses them. It does not send responses yet.

## Features

**Reading requests (`HttpReader`)**
- Builds a full request from one or more `recv()` calls, because TCP is a stream and one request can arrive in several parts
- Finds the end of the headers (`\r\n\r\n`) and uses `Content-Length` to read the full body
- Keeps extra bytes in the buffer for the next request on the same connection
- Rejects requests with an invalid `Content-Length`, headers over 64 KB (checked after all headers arrive) or a body over 10 MB

**Parsing requests (`HttpParser`)**
- Splits a request into method, path (including the query string), version, headers and body
- Recognizes the methods `GET`, `POST`, `PUT`, `PATCH` and `DELETE`
- Accepts only `HTTP/1.1`
- Converts header names to lowercase

## How it works

```
TcpServer  ->  ClientSession  ->  HttpReader  ->  HttpParser  ->  HttpRequest
 accept()       request loop      TCP stream      raw text        method, path,
                                  to raw text     to structure    headers, body
```

```
HttpBackend/
├── main.cpp
└── src/
    ├── network/        TcpServer, ClientSession
    └── http/
        ├── reader/     reading a complete request from a socket
        ├── parser/     parsing the request text
        └── core/       HttpRequest, HttpMethod and other shared types
```

## Build and run

Requirements: Windows, Visual Studio 2022 (MSVC), CMake 3.21 or newer, Ninja.

Run in **x64 Native Tools Command Prompt for VS 2022**:

```bat
git clone https://github.com/Sn1kers123/HttpBackend.git
cd HttpBackend
cmake --preset x64-debug
cmake --build out/build/x64-debug
out\build\x64-debug\HttpBackend\HttpBackend.exe
```

The server listens on `127.0.0.1:8080`.

## Example

Send a request from another terminal. The server does not respond yet, so `--max-time` makes `curl` stop waiting:

```bat
curl.exe --max-time 2 -X POST http://127.0.0.1:8080/users -H "Content-Type: text/plain" --data "Hello, server"
```

The server prints the parsed request:

```
Client connected!
IP: 127.0.0.1, Port: 60014
Method: POST
Path: /users
Version: HTTP/1.1
host: 127.0.0.1:8080
user-agent: curl/8.15.0
accept: */*
content-length: 13
content-type: text/plain
Hello, server
Client disconnected
```

## Known limitations

- No HTTP responses, including error responses such as `400 Bad Request`
- Clients are handled one at a time and there are no timeouts, so an idle client blocks the others
- `HttpReader` finds `Content-Length` only when it is written exactly like this (not `content-length`); otherwise the body is read as the start of the next request
- The header size limit does not work until the end of the headers arrives
- Header validation is basic, and requests that cannot be parsed are skipped without a message
- `Transfer-Encoding: chunked` is not supported
- Windows only
- No automated tests

## Next steps

- [ ] HTTP responses and status codes
- [ ] Case-insensitive `Content-Length` and stricter header checks
- [ ] Header size limit while reading
- [ ] Unit tests for the reader and the parser
- [ ] Routing
- [ ] Handling several clients at the same time
