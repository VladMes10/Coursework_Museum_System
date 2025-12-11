cmake_minimum_required(VERSION 3.14)
project(museum_server VERSION 1.0 LANGUAGES CXX)

# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Прапорці компіляції залежно від платформи
if(WIN32)
    # Windows з MSVC або MinGW
    if(MSVC)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")
        add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    else()
        # MinGW
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8")
    endif()
else()
    # Linux/macOS
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pthread -finput-charset=UTF-8 -fexec-charset=UTF-8")
endif()

# Включення заголовкових файлів
include_directories(${CMAKE_SOURCE_DIR}/include)

# Виконуваний файл
add_executable(museum_server src/main.cpp)

# Бібліотеки для сокетів
if(WIN32)
    target_link_libraries(museum_server ws2_32)
elseif(APPLE)
    target_link_libraries(museum_server pthread)
elseif(UNIX)
    target_link_libraries(museum_server pthread)
endif()

# Встановлення
install(TARGETS museum_server DESTINATION bin)
