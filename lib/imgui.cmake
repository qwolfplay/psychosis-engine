if (NOT TARGET SDL3::SDL3)
	include("SDL.cmake")
endif ()

if (NOT TARGET OpenGL::GL)
	find_package(OpenGL REQUIRED)
endif ()

if (NOT TARGET ImGui::ImGui)
	set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/lib/imgui")

	if (EXISTS "${IMGUI_DIR}/imgui.cpp" AND EXISTS "${IMGUI_DIR}/.git")
		message(STATUS "Using imgui submodule")

		find_package(Git)
		if (Git_FOUND)
			execute_process(
					COMMAND ${GIT_EXECUTABLE} tag --points-at HEAD
					WORKING_DIRECTORY ${IMGUI_DIR}
					OUTPUT_VARIABLE GIT_IMGUI_TAG
					OUTPUT_STRIP_TRAILING_WHITESPACE
			)

			if (GIT_IMGUI_TAG STREQUAL "")
				message(STATUS "Commit tag not set. Using short hash for imgui version")
				execute_process(
						COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
						WORKING_DIRECTORY ${IMGUI_DIR}
						OUTPUT_VARIABLE GIT_IMGUI_SHORT_HASH
						OUTPUT_STRIP_TRAILING_WHITESPACE
				)

				set(IMGUI_VERSION ${GIT_IMGUI_SHORT_HASH})
			else ()
				set(IMGUI_VERSION ${GIT_IMGUI_TAG})
			endif ()
		else ()
			message(WARNING "Git not found. IMGUI_VERSION will not be automatically set")
		endif ()
	else ()
		if (NOT IMGUI_VERSION)
			message(FATAL_ERROR "IMGUI_VERSION must be set")
		endif ()
		if (NOT USE_GIT AND NOT IMGUI_CHECKSUM)
			message(FATAL_ERROR "IMGUI_CHECKSUM must be set")
		endif ()

		include(FetchContent)

		message(STATUS "Downloading imgui")
		if (USE_GIT)
			find_package(Git REQUIRED)

			FetchContent_Declare(
					ImGui
					GIT_REPOSITORY "https://github.com/ocornut/imgui.git"
					GIT_TAG ${IMGUI_VERSION}
			)
		else ()
			FetchContent_Declare(
					ImGui
					URL "https://github.com/ocornut/imgui/archive/refs/tags/${IMGUI_VERSION}.tar.gz"
					URL_HASH "SHA256=${IMGUI_CHECKSUM}"
			)
		endif ()

		FetchContent_MakeAvailable(ImGui)

		set(IMGUI_DIR "${imgui_SOURCE_DIR}")
	endif ()

	add_library(ImGui STATIC)
	target_sources(
			ImGui

			PRIVATE
			"${IMGUI_DIR}/imgui.cpp"
			"${IMGUI_DIR}/imgui_demo.cpp"
			"${IMGUI_DIR}/imgui_draw.cpp"
			"${IMGUI_DIR}/imgui_tables.cpp"
			"${IMGUI_DIR}/imgui_widgets.cpp"
			"${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp"

			PUBLIC
			FILE_SET HEADERS
			BASE_DIRS "${IMGUI_DIR}"
			FILES
			"${IMGUI_DIR}/imgui.h"
	)

	target_include_directories(ImGui PUBLIC "${IMGUI_DIR}/misc/cpp")

	add_library(ImGui::ImGui ALIAS ImGui)

	add_library(Backend_SDL3 STATIC)
	target_sources(
			Backend_SDL3

			PRIVATE
			"${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"

			PUBLIC
			FILE_SET HEADERS
			BASE_DIRS "${IMGUI_DIR}/backends"
			FILES
			"${IMGUI_DIR}/backends/imgui_impl_sdl3.h"
	)

	target_include_directories(Backend_SDL3 PRIVATE "${IMGUI_DIR}")

	target_link_libraries(
			Backend_SDL3

			PUBLIC
			ImGui
			SDL3::SDL3
	)

	add_library(ImGui::Backends::SDL3 ALIAS Backend_SDL3)

	add_library(Backend_OPENGL3 STATIC)
	target_sources(
			Backend_OPENGL3
			PRIVATE
			"${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
			"${IMGUI_DIR}/backends/imgui_impl_opengl3_loader.h"

			PUBLIC
			FILE_SET HEADERS
			BASE_DIRS "${IMGUI_DIR}/backends"
			FILES
			"${IMGUI_DIR}/backends/imgui_impl_opengl3.h"
	)

	target_include_directories(Backend_OPENGL3 PRIVATE "${IMGUI_DIR}")

	target_link_libraries(
			Backend_OPENGL3

			PUBLIC
			ImGui

			PRIVATE
			OpenGL::GL
	)

	add_library(ImGui::Backends::OpenGL3 ALIAS Backend_OPENGL3)
endif ()
