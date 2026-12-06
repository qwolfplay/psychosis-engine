if (NOT TARGET fmt::fmt)
	set(FMT_DIR "${CMAKE_SOURCE_DIR}/lib/fmt")

	if (EXISTS "${FMT_DIR}/CMakeLists.txt")
		message(STATUS "Using fmt submodule")
		add_subdirectory(${FMT_DIR} EXCLUDE_FROM_ALL)
		set(FMT_INCLUDE_DIR "${FMT_DIR}/include")

		find_package(Git)
		if (Git_FOUND)
			execute_process(
					COMMAND ${GIT_EXECUTABLE} tag --points-at HEAD
					WORKING_DIRECTORY ${FMT_DIR}
					OUTPUT_VARIABLE GIT_FMT_TAG
					OUTPUT_STRIP_TRAILING_WHITESPACE
			)

			if (GIT_FMT_TAG STREQUAL "")
				message(STATUS "Commit tag not set. Using short hash for fmt version")
				execute_process(
						COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
						WORKING_DIRECTORY ${FMT_DIR}
						OUTPUT_VARIABLE GIT_FMT_SHORT_HASH
						OUTPUT_STRIP_TRAILING_WHITESPACE
				)

				set(FMT_VERSION ${GIT_FMT_SHORT_HASH})
			else ()
				set(FMT_VERSION ${GIT_FMT_TAG})
			endif ()
		else ()
			message(WARNING "Git not found. FMT_VERSION will not be automatically set")
		endif ()
	else ()
		if (NOT FMT_VERSION)
			message(FATAL_ERROR "FMT_VERSION must be set")
		endif ()
		if (NOT USE_GIT AND NOT FMT_CHECKSUM)
			message(FATAL_ERROR "FMT_CHECKSUM must be set")
		endif ()

		include(FetchContent)

		message(STATUS "Downloading fmt")
		if (USE_GIT)
			find_package(Git REQUIRED)

			FetchContent_Declare(
					fmt
					GIT_REPOSITORY "https://github.com/fmtlib/fmt.git"
					GIT_TAG ${FMT_VERSION}
			)
		else ()
			FetchContent_Declare(
					fmt
					URL "https://github.com/fmtlib/fmt/archive/refs/tags/${FMT_VERSION}.tar.gz"
					URL_HASH "SHA256=${FMT_CHECKSUM}"
			)
		endif ()

		FetchContent_MakeAvailable(fmt)
	endif ()
endif ()