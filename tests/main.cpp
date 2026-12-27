#include "pch.h"
#include "ScriptTestRunner.hpp"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {

constexpr std::string_view USAGE =
	"Usage: postanvil_tests [--unit | --semantic | --case <file.pa> | --list-cases]\n"
	"  no arguments  Run C++ unit tests and every standalone DSL semantic case\n"
	"  --unit        Run only the C++ host/API unit tests\n"
	"  --semantic    Run every standalone DSL semantic case\n"
	"  --case FILE   Run one standalone DSL semantic case\n"
	"  --list-cases  Print the available semantic case names\n";

std::filesystem::path resolve_case_path(std::string_view argument)
{
	const std::filesystem::path supplied(argument);
	if (std::filesystem::exists(supplied)) {
		return supplied;
	}

	const auto from_cases_root = std::filesystem::path(POSTANVIL_TEST_CASES_DIR) / supplied;
	if (std::filesystem::exists(from_cases_root)) {
		return from_cases_root;
	}
	throw std::runtime_error("Semantic case not found: " + std::string(argument));
}

} // namespace

int main(int argc, char** argv)
{
	using namespace postanvil::test;

	try {
		if (argc == 1) {
			const int unit_status = framework::run_all_tests();
			const int semantic_status = run_all_script_cases();
			return unit_status == 0 && semantic_status == 0 ? 0 : 1;
		}

		const std::string_view command = argv[1];
		if (command == "--help" || command == "-h") {
			std::cout << USAGE;
			return 0;
		}
		if (command == "--unit" && argc == 2) {
			return framework::run_all_tests();
		}
		if (command == "--semantic" && argc == 2) {
			return run_all_script_cases();
		}
		if (command == "--list-cases" && argc == 2) {
			for (const auto& path : semantic_case_files()) {
				std::cout << semantic_case_name(path) << '\n';
			}
			return 0;
		}
		if (command == "--case" && argc == 3) {
			return run_script_suite({ resolve_case_path(argv[2]) });
		}

		std::cerr << "Invalid arguments.\n" << USAGE;
		return 2;
	}
	catch (const std::exception& error) {
		std::cerr << "PostAnvil test runner error: " << error.what() << '\n';
		return 1;
	}
}
