cmake_minimum_required(VERSION 3.24)

project(
    clib_misc
    VERSION 1.0.0
    LANGUAGES CXX
)

# ---- Include guards ----

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
	message(
		FATAL_ERROR
			"In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there."
)
endif()

# ---- Options ----
if (CLIB_MISC_SKIP_TESTS OR NOT PROJECT_IS_TOP_LEVEL)
	option(CLIB_MISC_BUILD_TESTS "Build clib_misc tests" OFF)
else()
	option(CLIB_MISC_BUILD_TESTS "Build clib_misc tests" ON)
endif()

# ---- Add source files ----

include(cmake/headerlist.cmake)

source_group(
	TREE
		${CMAKE_CURRENT_SOURCE_DIR}
	FILES
		${headers}
)

# ---- Create library ----

include(GNUInstallDirs)

add_library(
	${PROJECT_NAME}
	INTERFACE
	${headers}
	.clang-format
)

add_library(
	${PROJECT_NAME}::${PROJECT_NAME} 
	ALIAS 
	${PROJECT_NAME}
)

target_include_directories(
	${PROJECT_NAME}
	INTERFACE
	"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
	"$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

target_compile_features(
	${PROJECT_NAME}
	INTERFACE
		cxx_std_23
)

# ---- Create an installable target ----

install(
	TARGETS ${PROJECT_NAME}
	EXPORT ${PROJECT_NAME}-targets
)

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

include(CMakePackageConfigHelpers)

configure_package_config_file(
	cmake/config.cmake.in
	${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
	INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

install(
	FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

install(
	EXPORT ${PROJECT_NAME}-targets
	NAMESPACE ${PROJECT_NAME}::
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# ---- Tests ----

if(CLIB_MISC_BUILD_TESTS)
    if(NOT TARGET CommonLibSSE::CommonLibSSE)
        find_package(CommonLibSSE CONFIG)
    endif()

    if(NOT TARGET CommonLibSSE::CommonLibSSE)
        message(
            FATAL_ERROR
            "The clib_misc tests need CommonLibSSE, which clib_misc does not provide. "
            "Make the CommonLibSSE::CommonLibSSE target available (find_package or add_subdirectory), "
            "or configure with -DCLIB_MISC_BUILD_TESTS=OFF."
        )
    endif()

    include(CTest)

    add_executable(clib_misc_tests
        tests/test_main.cpp
    )

    target_link_libraries(clib_misc_tests
        PRIVATE
            clib_misc::clib_misc
            CommonLibSSE::CommonLibSSE
    )

    add_test(
        NAME clib_misc_tests
        COMMAND clib_misc_tests
    )
endif()