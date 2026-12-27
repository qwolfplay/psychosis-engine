if (NOT TARGET glad)
	set(GLAD_DIR "${CMAKE_SOURCE_DIR}/lib/glad")

	add_library(glad STATIC)
	target_sources(
			glad
			PUBLIC "${GLAD_DIR}/src/gl.c"
	)
	target_include_directories(
			glad
			PUBLIC "${GLAD_DIR}/include"
	)
endif ()