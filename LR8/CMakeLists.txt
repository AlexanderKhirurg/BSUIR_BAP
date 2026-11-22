cmake_minimum_required(VERSION 3.16)
project(Lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

set(SOURCES
    ConsoleUtils.cpp
    InputUtils.cpp
    Student.cpp
    StudentFile.cpp
    StudentMenu.cpp
    Train.cpp
    TrainFile.cpp
    TrainMenu.cpp
    main.cpp
)

# ----- Подключение готовой библиотеки CommonLib -----
# Папку с библиотекой можно указать так: cmake -S . -B build -DCOMMONLIB_DIR=/путь
set(COMMONLIB_DIR "" CACHE PATH "Папка с CommonLib.h и собранной библиотекой")

set(COMMONLIB_PLACES
    ${COMMONLIB_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/CommonLib
    ${CMAKE_SOURCE_DIR}/../CommonLib
)

find_path(COMMONLIB_INCLUDE CommonLib.h
    HINTS ${COMMONLIB_PLACES}
    PATH_SUFFIXES include)
find_library(COMMONLIB_LIBRARY
    NAMES CommonLib commonlib
    HINTS ${COMMONLIB_PLACES}
    PATH_SUFFIXES lib build cmake-build-debug)
# Если собранной библиотеки рядом нет, подойдёт её исходный файл
find_file(COMMONLIB_SOURCE CommonLib.cpp
    HINTS ${COMMONLIB_PLACES}
    PATH_SUFFIXES src)

if(NOT COMMONLIB_INCLUDE)
    message(FATAL_ERROR "Не найден CommonLib.h. Укажите папку: -DCOMMONLIB_DIR=/путь/к/CommonLib")
endif()
if(NOT COMMONLIB_LIBRARY AND NOT COMMONLIB_SOURCE)
    message(FATAL_ERROR "Не найдена библиотека libCommonLib.a. Укажите файл: -DCOMMONLIB_LIBRARY=/путь/к/файлу.a")
endif()

# ----- Программы с санитайзерами -----
# address и thread нельзя включить в одной программе, поэтому их две
function(add_lab name sanitizer)
    add_executable(${name} ${SOURCES})
    target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR} ${COMMONLIB_INCLUDE})
    target_compile_options(${name} PRIVATE
        -Wall -Wextra -g -fno-omit-frame-pointer -fsanitize=${sanitizer})
    target_link_options(${name} PRIVATE -fsanitize=${sanitizer})
    if(COMMONLIB_LIBRARY)
        target_link_libraries(${name} PRIVATE ${COMMONLIB_LIBRARY})
    else()
        target_sources(${name} PRIVATE ${COMMONLIB_SOURCE})
    endif()
endfunction()

add_lab(lab8_address address)
add_lab(lab8_thread thread)

# ----- Запуск через CMake -----
# cmake --build build --target run_address
# cmake --build build --target run_thread
add_custom_target(run_address
    COMMAND lab8_address
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL)

# На новых ядрах Linux thread-санитайзер может не запуститься из-за
# случайного расположения памяти, setarch -R отключает его для программы
find_program(SETARCH setarch)
if(SETARCH)
    set(THREAD_LAUNCHER ${SETARCH} ${CMAKE_HOST_SYSTEM_PROCESSOR} -R)
endif()
add_custom_target(run_thread
    COMMAND ${THREAD_LAUNCHER} $<TARGET_FILE:lab8_thread>
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    USES_TERMINAL)
add_dependencies(run_thread lab8_thread)
