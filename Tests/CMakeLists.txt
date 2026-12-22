cmake_minimum_required(VERSION 4.0.0)

set(CMAKE_CXX_STANDARD 20)
set(DATABASES_DIR ${CMAKE_SOURCE_DIR}/../Databases)
set(CMAKE_INSTALL_PREFIX ${CMAKE_BINARY_DIR}/bin)
set(GTEST_VERSION 1.18.0)
option(WITH_REDIS "" ON)
option(WITH_POSTGRES "" ON)

project(Tests)

add_executable(
	${PROJECT_NAME}
	main.cpp
	sqlite.cpp
	postgres.cpp
	redis.cpp
)

if (${WITH_REDIS})
	add_definitions(-D__WITH_REDIS__)
endif()

if (${WITH_POSTGRES})
	add_definitions(-D__WITH_POSTGRES__)
endif()

include(FetchContent)

FetchContent_Declare(
	gtest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG v${GTEST_VERSION}
)

FetchContent_MakeAvailable(gtest)

target_include_directories(
	${PROJECT_NAME} PRIVATE
	${DATABASES_DIR}/include
)

target_link_directories(
	${PROJECT_NAME} PRIVATE
	${DATABASES_DIR}/lib
)

target_link_libraries(
	${PROJECT_NAME} PRIVATE
	Databases
	sqlite3
	hiredis
	gtest
	gtest_main
)

if (UNIX)
	target_link_libraries(
		${PROJECT_NAME} PRIVATE
		pq
		pgcommon_shlib
		pgport_shlib
	)
elseif(WIN32)
	target_link_libraries(
		${PROJECT_NAME} PRIVATE
		libpq
	)
endif()

if (WIN32)
	target_link_libraries(
		${PROJECT_NAME} PRIVATE
		ws2_32
	)
endif()

install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_PREFIX})

if (UNIX)
	install(DIRECTORY ${DATABASES_DIR}/lib/ DESTINATION . FILES_MATCHING PATTERN "*.so")
else()
	install(DIRECTORY ${DATABASES_DIR}/dll/ DESTINATION .)
endif()
