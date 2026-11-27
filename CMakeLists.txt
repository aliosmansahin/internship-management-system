cmake_minimum_required(VERSION 3.15)
project(oop_semester_homework CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    src
    src/App
    src/Menu
    src/Menu/HomeMenu
    src/Menu/StudentLogin
    src/Menu/CommissionMemberLogin
    src/Menu/StudentPanel
    src/Menu/NewInternshipApplicationMenu
    src/Menu/MyApplicationsMenu
    src/Menu/ApplicationDetailsMenu
    src/HasPayload
    src/Payload
    src/Payload/InternshipApplicationDetailsPayload
    src/MenuManager
    src/Interaction
    src/FileHandler
    src/InteractionManager
    src/InteractionGroup
    src/SessionManager
    src/User
    src/User/Student
    src/User/CommissionMember
    src/Date
    src/WorkdayCalculator
    src/InternshipApplication
    src/InternshipManager
    src/InternshipManager/DTO
)

file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/*.h"
)

add_executable(oop_semester_homework ${SOURCES})

set(CMAKE_EXE_LINKER_FLAGS "-static")