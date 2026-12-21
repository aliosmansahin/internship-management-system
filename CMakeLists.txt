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
    src/Menu/CommissionMemberPanel
    src/Menu/PendingApplicationsMenu
    src/Menu/MyTerminationsMenu
    src/Menu/TerminationDetailsMenu
    src/Menu/ReviewInternshipListMenu
    src/Menu/PendingTerminationsMenu
    src/Menu/ReviewInternshipMenu
    src/Menu/InternshipResultListMenu
    src/Menu/InternshipResultMenu
    src/Menu/MyResultsMenu
    src/HasPayload
    src/Payload
    src/Payload/InternshipApplicationDetailsPayload
    src/Payload/InternshipTerminationDetailsPayload
    src/Payload/InternshipReviewPayload
    src/Payload/InternshipResultPayload
    src/MenuManager
    src/DiagnosticCollector
    src/ScopeGuard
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
    src/InternshipTermination
    src/InternshipReview
    src/InternshipResult
    src/InternshipManager
    src/InternshipManager/DTO
    src/InternshipManager/TestCodes
    src/InternshipManager/Convert
    src/DataGetter
    src/SemesterHandler
    src/Types
    src/InternshipResultCalculator
    src/PhoneNumber
    src/FilePath
    src/RoleHandler
    src/Util
)

file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/*.h"
)

add_executable(oop_semester_homework ${SOURCES})

if(NOT APPLE)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/test_data
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/test_data
    COMMENT "Copying test_data folder..."
)