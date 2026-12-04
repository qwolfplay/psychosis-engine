if (NOT TARGET SDL3::SDL3)
	set(SDL_DIR "${CMAKE_SOURCE_DIR}/lib/SDL")

	if (EXISTS "${SDL_DIR}/CMakeLists.txt")
		message(STATUS "Using SDL submodule")
		add_subdirectory(${SDL_DIR} EXCLUDE_FROM_ALL)
		set(SDL_INCLUDE_DIR "${SDL_DIR}/include")

		find_package(Git)
		if (Git_FOUND)
			execute_process(
					COMMAND ${GIT_EXECUTABLE} tag --points-at HEAD
					WORKING_DIRECTORY ${SDL_DIR}
					OUTPUT_VARIABLE GIT_SDL_TAG
					OUTPUT_STRIP_TRAILING_WHITESPACE
			)

			if (GIT_SDL_TAG STREQUAL "")
				message(STATUS "Commit tag not set. Using short hash for SDL version")
				execute_process(
						COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
						WORKING_DIRECTORY ${SDL_DIR}
						OUTPUT_VARIABLE GIT_SDL_SHORT_HASH
						OUTPUT_STRIP_TRAILING_WHITESPACE
				)

				set(SDL_VERSION ${GIT_SDL_SHORT_HASH})
			else ()
				set(SDL_VERSION ${GIT_SDL_TAG})
			endif ()
		else ()
			message(WARNING "Git not found. SDL_VERSION will not be automatically set")
		endif ()
	else ()
		if (NOT SDL_VERSION)
			message(FATAL_ERROR "SDL_VERSION must be set")
		endif ()
		if (NOT USE_GIT AND NOT SDL_CHECKSUM)
			message(FATAL_ERROR "SDL_CHECKSUM must be set")
		endif ()

		include(FetchContent)

		message(STATUS "Downloading SDL")
		if (USE_GIT)
			find_package(Git REQUIRED)

			FetchContent_Declare(
					SDL
					GIT_REPOSITORY "https://github.com/libsdl-org/SDL.git"
					GIT_TAG ${SDL_VERSION}
			)
		else ()
			FetchContent_Declare(
					SDL
					URL "https://github.com/libsdl-org/SDL/archive/refs/tags/${SDL_VERSION}.tar.gz"
					URL_HASH "SHA256=${SDL_CHECKSUM}"
			)
		endif ()

		FetchContent_MakeAvailable(SDL)
	endif ()
endif ()