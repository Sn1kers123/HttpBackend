# CMakeList.txt: проект CMake для HttpBackend; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
file(GLOB_RECURSE SOURCES
    "*.cpp"
)
# Добавьте источник в исполняемый файл этого проекта.
add_executable (HttpBackend "main.cpp"  "src/network/TcpServer.h" "src/network/TcpServer.cpp" "src/network/ClientSession.h" "src/network/ClientSession.cpp" "src/http/reader/HttpReader.h" "src/http/reader/HttpReader.cpp" "src/http/reader/ContentLengthStatus.h" "src/http/reader/ContentLengthResult.h" "src/http/reader/HttpReadStatus.h" "src/http/reader/HttpReadResult.h" "src/http/reader/RequestState.h" "src/http/reader/HttpReadResult.cpp"  "src/http/core/HttpRequest.h" "src/http/core/HttpRequest.cpp" "src/http/parser/HttpParser.h" "src/http/parser/HttpParser.cpp" "src/http/core/RequestLine.h" "src/http/core/HttpStatus.h" "src/http/core/HttpMethod.h" "src/http/core/HttpResponse.h"  "src/http/core/HttpMethod.cpp" "src/http/parser/HttpParseStatus.h" "src/http/parser/HttpParseResult.h" "src/http/parser/HeaderParseResult.h")

target_link_libraries(HttpBackend PRIVATE ws2_32)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET HttpBackend PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
