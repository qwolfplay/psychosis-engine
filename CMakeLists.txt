cmake_minimum_required(VERSION 4.2)

set(ENGINE_VERSION_MAJOR "0")
set(ENGINE_VERSION_MINOR "0")
set(ENGINE_VERSION_PATCH "0")
set(ENGINE_VERSION_PRERELEASE "preAlpha")

set(ENGINE_VERSION "${ENGINE_VERSION_MAJOR}.${ENGINE_VERSION_MINOR}.${ENGINE_VERSION_PATCH}")
if (DEFINED ENGINE_VERSION_PRERELEASE AND NOT ENGINE_VERSION_PRERELEASE STREQUAL "")
	set(ENGINE_VERSION "${ENGINE_VERSION}-${ENGINE_VERSION_PRERELEASE}")
endif ()

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
	find_package(Git QUIET)
	if (Git_FOUND)
		execute_process(
				COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
				WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
				OUTPUT_VARIABLE GIT_COMMIT_SHORT_HASH
				OUTPUT_STRIP_TRAILING_WHITESPACE
		)

		if (NOT GIT_COMMIT_SHORT_HASH STREQUAL "")
			set(ENGINE_VERSION "${ENGINE_VERSION}+${GIT_COMMIT_SHORT_HASH}")
		endif ()
	else ()
		message(WARNING "Git not found")
	endif ()
endif ()

if (CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
	set(PSYCHOSIS_MAIN_PROJECT TRUE)
else ()
	set(PSYCHOSIS_MAIN_PROJECT FALSE)
endif ()

project(
		"Psychosis Engine"
		VERSION "${ENGINE_VERSION_MAJOR}.${ENGINE_VERSION_MINOR}.${ENGINE_VERSION_PATCH}"
		LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_POSITION_INDEPENDENT_CODE TRUE)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
	"${CMAKE_BINARY_DIR}/dist/$<CONFIG>"
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
	"${CMAKE_BINARY_DIR}/dist/$<CONFIG>"
)

include("${CMAKE_SOURCE_DIR}/cmake/CopyAssets.cmake")

set(FETCHCONTENT_BASE_DIR "${CMAKE_BINARY_DIR}/.deps_cache")
set(FETCHCONTENT_UPDATE_DISCONNECTED ON)

set(FMT_VERSION "") # TODO
set(FMT_CHECKSUM "") # TODO
include("${CMAKE_SOURCE_DIR}/lib/fmt.cmake")

set(SPDLOG_VERSION "1.17.0")
set(SPDLOG_CHECKSUM "d8862955c6d74e5846b3f580b1605d2428b11d97a410d86e2fb13e857cd3a744")
set(SPDLOG_FMT_EXTERNAL ON)
include("${CMAKE_SOURCE_DIR}/lib/spdlog.cmake")

set(SDL_VERSION "release-3.4.16")
set(SDL_CHECKSUM "c2ee715e42ec520c4d11fd8d249ef1d2b2baf4ad31148b72b3b000276c0b3633")

set(SDL_SHARED OFF)
set(SDL_STATIC ON)
include("${CMAKE_SOURCE_DIR}/lib/SDL.cmake")

set(IMGUI_VERSION "") # TODO
set(IMGUI_CHECKSUM "") # TODO
include("${CMAKE_SOURCE_DIR}/lib/imgui.cmake")

include("${CMAKE_SOURCE_DIR}/lib/glad.cmake")

add_library(Engine SHARED)
add_library(Psychosis::Engine ALIAS Engine)

target_compile_definitions(Engine PRIVATE "ENGINE_VERSION=${ENGINE_VERSION}")

set_target_properties(
		Engine PROPERTIES
		OUTPUT_NAME "Psychosis"
		VERSION ${CMAKE_PROJECT_VERSION}
		SOVERSION ${CMAKE_PROJECT_VERSION_MAJOR}
)
if (NOT WIN32 AND NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
	set_target_properties(
			Engine PROPERTIES
			SUFFIX ".so.${CMAKE_PROJECT_VERSION}"
	)
endif ()

file(GLOB_RECURSE ENGINE_SOURCE_FILES "${CMAKE_SOURCE_DIR}/src/Engine/*.cpp")

target_sources(Engine PRIVATE ${ENGINE_SOURCE_FILES})
target_include_directories(
		Engine
		PRIVATE "${CMAKE_SOURCE_DIR}/src/Engine/"
		PUBLIC "${CMAKE_SOURCE_DIR}/include"
)

target_link_libraries(
		Engine
		PRIVATE spdlog::spdlog
		PRIVATE SDL3::SDL3
		PRIVATE glad
)
target_include_directories(
		Engine
		PRIVATE ${SPDLOG_INCLUDE_DIR}
		PRIVATE ${SDL_INCLUDE_DIR}
)

add_executable(Editor)
add_executable(Psychosis::Editor ALIAS Editor)

set_target_properties(
		Editor PROPERTIES
		OUTPUT_NAME "PsychosisEditor"
)

file(GLOB_RECURSE EDITOR_SOURCE_FILES "${CMAKE_SOURCE_DIR}/src/Editor/*.cpp")

target_sources(Editor PRIVATE ${EDITOR_SOURCE_FILES})
target_link_libraries(
		Editor

		PRIVATE
		Engine
		fmt::fmt
		spdlog::spdlog
		SDL3::SDL3
		ImGui::ImGui
		ImGui::Backends::SDL3
		ImGui::Backends::OpenGL3
)

target_include_directories(
		Editor
		PRIVATE "${CMAKE_SOURCE_DIR}/src/Editor"
)

copy_assets(Editor)

add_executable(TestGame)
add_executable(Psychosis::TestGame ALIAS TestGame)

set_target_properties(
		TestGame PROPERTIES
		OUTPUT_NAME "PsychosisTestGame"
)

file(GLOB_RECURSE TESTGAME_SOURCE_FILES "${CMAKE_SOURCE_DIR}/src/TestGame/*.cpp")

target_sources(TestGame PRIVATE ${TESTGAME_SOURCE_FILES})

target_link_libraries(TestGame PRIVATE Engine)


message(STATUS "")
message(STATUS "Psychosis Engine")
message(STATUS "")
message(STATUS "Version: ${ENGINE_VERSION}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "")
message(STATUS "spdlog version:\t${SPDLOG_VERSION}")
message(STATUS "SDL version:\t\t${SDL_VERSION}")
message(STATUS "imgui version:\t${IMGUI_VERSION}")
message(STATUS "fmt version:\t\t${FMT_VERSION}")
message(STATUS "")
