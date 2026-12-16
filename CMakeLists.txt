cmake_minimum_required(VERSION 3.28)

project(basic-calculator)

file(GLOB BASIC_CALCULATOR_SOURCES src/*.cpp)
file(GLOB BASIC_CALCULATOR_HEADERS src/*.h)

add_executable(basic-calculator ${BASIC_CALCULATOR_SOURCES})

include(FetchContent)

FetchContent_Declare(
    basic-math
    GIT_REPOSITORY https://github.com/100-lvl-student/basic-math
    GIT_TAG d54d4f0
)

FetchContent_MakeAvailable(basic-math)

target_link_libraries(basic-calculator PRIVATE basic-math)
target_compile_features(basic-calculator PRIVATE cxx_std_20)

install(
	TARGETS basic-calculator
	RUNTIME
)

option(ENABLE_CLANG_FORMAT "Enable clang-format" OFF)

if(ENABLE_CLANG_FORMAT)
	find_program(CLANG_FORMAT_EXE clang-format)

	if(CLANG_FORMAT_EXE)
		message(STATUS "Found clang-format at ${CLANG_FORMAT_EXE}")

		add_custom_target(
			clang-format 
			COMMENT "Formatting files with clang-format..." 
			COMMAND ${CLANG_FORMAT_EXE} --style=file -i ${BASIC_CALCULATOR_SOURCES} ${BASIC_CALCULATOR_HEADERS}
			WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		)

		add_dependencies(basic-calculator clang-format)
	else() 
		message(WARNING "clang-format not found") 
	endif()
else()
	message(WARNING "clang-format is disabled")
endif()

option(ENABLE_CLANG_TIDY "Enable clang-tidy" OFF)

if (ENABLE_CLANG_TIDY)
	find_program(CLANG_TIDY_EXE NAMES clang-tidy)

	if(CLANG_TIDY_EXE)
		message(STATUS "Found clang-tidy at ${CLANG_TIDY_EXE}")

		set(CLANG_TIDY_COMMAND ${CLANG_TIDY_EXE} --config-file=${CMAKE_SOURCE_DIR}/.clang-tidy)
		set_target_properties(basic-calculator PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}")
	else() 
		message(WARNING "clang-tidy not found") 
	endif()
else()
	message(WARNING "clang-tidy is disabled")
endif()