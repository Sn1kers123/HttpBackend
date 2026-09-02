# CMakeList.txt: проект CMake для HttpBackend; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#
file(GLOB_RECURSE SOURCES
    "*.cpp"
)
# Добавьте источник в исполняемый файл этого проекта.
add_executable (HttpBackend "main.cpp"  "src/network/TcpServer.h" "src/network/TcpServer.cpp" "src/network/ClientSession.h" "src/network/ClientSession.cpp" "src/http/parser/HttpReader.h" "src/http/parser/HttpReader.cpp" "src/http/parser/ContentLengthStatus.h" "src/http/parser/ContentLengthResult.h" "src/http/parser/HttpReadStatus.h" "src/http/parser/HttpReadResult.h" "src/http/parser/RequestState.h" "src/http/parser/HttpReadResult.cpp")

target_link_libraries(HttpBackend PRIVATE ws2_32)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET HttpBackend PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
