if (NOT TARGET spdlog::spdlog)
	set(SPDLOG_DIR "${CMAKE_SOURCE_DIR}/lib/spdlog")

	if (EXISTS "${SPDLOG_DIR}/CMakeLists.txt")
		message(STATUS "Using spdlog submodule")
		add_subdirectory(${SPDLOG_DIR} EXCLUDE_FROM_ALL)
		set(SPDLOG_INCLUDE_DIR "${SPDLOG_DIR}/include")

		find_package(Git)
		if (Git_FOUND)
			execute_process(
					COMMAND ${GIT_EXECUTABLE} tag --points-at HEAD
					WORKING_DIRECTORY ${SPDLOG_DIR}
					OUTPUT_VARIABLE GIT_SPDLOG_TAG
					OUTPUT_STRIP_TRAILING_WHITESPACE
			)

			if (GIT_SPDLOG_TAG STREQUAL "")
				message(STATUS "Commit tag not set. Using short hash for spdlog version")
				execute_process(
						COMMAND ${GIT_EXECUTABLE} rev-parse --short=8 HEAD
						WORKING_DIRECTORY ${SPDLOG_DIR}
						OUTPUT_VARIABLE GIT_SPDLOG_SHORT_HASH
						OUTPUT_STRIP_TRAILING_WHITESPACE
				)

				set(SPDLOG_VERSION ${GIT_SPDLOG_SHORT_HASH})
			else ()
				set(SPDLOG_VERSION ${GIT_SPDLOG_TAG})
			endif ()
		else ()
			message(WARNING "Git not found. SPDLOG_VERSION will not be automatically set")
		endif ()
	else ()
		if (NOT SPDLOG_VERSION)
			message(FATAL_ERROR "SPDLOG_VERSION must be set")
		endif ()
		if (NOT USE_GIT AND NOT SPDLOG_CHECKSUM)
			message(FATAL_ERROR "SPDLOG_CHECKSUM must be set")
		endif ()

		include(FetchContent)

		message(STATUS "Downloading spdlog")
		if (USE_GIT)
			find_package(Git REQUIRED)

			FetchContent_Declare(
					spdlog
					GIT_REPOSITORY "https://github.com/gabime/spdlog.git"
					GIT_TAG ${SPDLOG_VERSION}
			)
		else ()
			FetchContent_Declare(
					spdlog
					URL "https://github.com/gabime/spdlog/archive/refs/tags/${SPDLOG_VERSION}.tar.gz"
					URL_HASH "SHA256=${SPDLOG_CHECKSUM}"
			)
		endif ()

		FetchContent_MakeAvailable(spdlog)
	endif ()
endif ()