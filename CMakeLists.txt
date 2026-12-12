cmake_minimum_required(VERSION 3.16)

project(StudentManagementSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(include)

# Crow web framework (local copy). Don't build its examples/tests.
set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/Crow)

find_package(SQLite3 REQUIRED)

# ---------------- Web application ----------------
add_executable(StudentManagementSystem
    src/web_main.cpp
    src/Database.cpp
    src/Routes.cpp
)

target_link_libraries(StudentManagementSystem
    PRIVATE
    Crow::Crow
    SQLite::SQLite3
)

# Fallback location of templates/ and static/ if the program is started elsewhere
target_compile_definitions(StudentManagementSystem PRIVATE
    PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

# ---------------- Optional console version ----------------
add_executable(StudentConsole
    main.cpp
    src/Person.cpp
    src/Student.cpp
    src/StudentManager.cpp
    src/LoginManager.cpp
)
