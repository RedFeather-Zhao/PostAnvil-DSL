file(GLOB POSTANVIL_UNIT_TEST_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/unit/*.cpp")
list(SORT POSTANVIL_UNIT_TEST_SOURCES)

set(POSTANVIL_TEST_SOURCES
	ScriptTestRunner.cpp
	${POSTANVIL_UNIT_TEST_SOURCES}
	main.cpp)

add_executable(postanvil_tests ${POSTANVIL_TEST_SOURCES})
target_compile_features(postanvil_tests PRIVATE cxx_std_20)
target_include_directories(postanvil_tests PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/unit")
file(TO_CMAKE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cases" POSTANVIL_TEST_CASES_DIR_CMAKE)
target_compile_definitions(postanvil_tests PRIVATE
	"POSTANVIL_TEST_CASES_DIR=\"${POSTANVIL_TEST_CASES_DIR_CMAKE}\""
	"POSTANVIL_TEST_PROJECT_VERSION=\"${PROJECT_VERSION}\"")
target_precompile_headers(postanvil_tests PRIVATE pch.h)

if(TARGET postanvil_static)
	target_link_libraries(postanvil_tests PRIVATE PostAnvil::static)
else()
	target_link_libraries(postanvil_tests PRIVATE PostAnvil::shared)
endif()

if(MSVC)
	target_compile_options(postanvil_tests PRIVATE /utf-8 /W4)
else()
	target_compile_options(postanvil_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME postanvil.unit COMMAND postanvil_tests --unit)
set_tests_properties(postanvil.unit PROPERTIES LABELS "unit")

add_test(NAME postanvil.semantics COMMAND postanvil_tests --semantic)
set_tests_properties(postanvil.semantics PROPERTIES LABELS "semantic")

# 每个 .pa 文件本身就是一个可以单独运行的自包含语义用例。
file(GLOB_RECURSE POSTANVIL_SEMANTIC_CASE_FILES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/cases/*.pa")
list(SORT POSTANVIL_SEMANTIC_CASE_FILES)

foreach(case_path IN LISTS POSTANVIL_SEMANTIC_CASE_FILES)
	file(RELATIVE_PATH case_relative
		"${CMAKE_CURRENT_SOURCE_DIR}/cases" "${case_path}")
	get_filename_component(case_name "${case_relative}" NAME_WE)
	get_filename_component(case_directory "${case_relative}" DIRECTORY)
	if(case_directory)
		string(REPLACE "/" "." case_directory_id "${case_directory}")
		set(case_id "${case_directory_id}.${case_name}")
	else()
		set(case_id "${case_name}")
	endif()

	set(test_name "postanvil.case.${case_id}")
	add_test(NAME "${test_name}"
		COMMAND postanvil_tests --case "${case_path}")
	set_tests_properties("${test_name}" PROPERTIES LABELS "semantic")
endforeach()
