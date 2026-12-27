#include "pch.h"
#include "ScriptTestRunner.hpp"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <typeinfo>
#include <utility>
#include <vector>

namespace postanvil::test {

namespace {

struct Expectation {
	int line = 0;
	std::string command;
	std::vector<std::string> args;
};

struct InstanceDef {
	int line = 0;
	std::optional<std::string> cls_name;
	double x = 0.0;
	double y = 0.0;
	double w = 0.0;
	double h = 0.0;
	double conf = 0.0;
};

struct AddToDef {
	int line = 0;
	std::string cls_name;
	std::size_t id = 0;
};

struct ImportDef {
	int line = 0;
	Type type = Type::T_ERROR;
	std::string name;
	std::string literal;
};

struct ScriptCase {
	std::filesystem::path path;
	std::string source;
	Image image{ 200.0, 200.0 };
	bool has_image = false;
	std::vector<InstanceDef> instances;
	std::vector<AddToDef> memberships;
	std::vector<ImportDef> imports;
	std::vector<Expectation> expectations;
};

[[noreturn]]
void fail_case(const std::filesystem::path& path, int line, const std::string& message)
{
	if (line > 0) {
		throw std::runtime_error(std::format("{}:{}: {}", path.generic_string(), line, message));
	}
	throw std::runtime_error(std::format("{}: {}", path.generic_string(), message));
}

std::string ascii_upper(std::string text)
{
	for (char& ch : text) {
		ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
	}
	return text;
}

std::string ascii_lower(std::string text)
{
	for (char& ch : text) {
		ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
	}
	return text;
}

std::string trim_left(std::string_view text)
{
	std::size_t index = 0;
	while (index < text.size() && (text[index] == ' ' || text[index] == '\t')) {
		++index;
	}
	return std::string(text.substr(index));
}

std::vector<std::string> tokenize(
	const std::filesystem::path& path,
	int line,
	std::string_view text)
{
	std::vector<std::string> tokens;
	std::size_t index = 0;
	while (index < text.size()) {
		while (index < text.size() && std::isspace(static_cast<unsigned char>(text[index]))) {
			++index;
		}
		if (index >= text.size()) {
			break;
		}

		std::string token;
		if (text[index] == '"') {
			++index;
			bool closed = false;
			while (index < text.size()) {
				const char ch = text[index++];
				if (ch == '"') {
					closed = true;
					break;
				}
				if (ch == '\\') {
					if (index >= text.size()) {
						break;
					}
					const char escaped = text[index++];
					switch (escaped) {
					case 'n': token.push_back('\n'); break;
					case 'r': token.push_back('\r'); break;
					case 't': token.push_back('\t'); break;
					case '\\': token.push_back('\\'); break;
					case '"': token.push_back('"'); break;
					default: token.push_back(escaped); break;
					}
					continue;
				}
				token.push_back(ch);
			}
			if (!closed) {
				fail_case(path, line, "unterminated quoted metadata value");
			}
		}
		else {
			const std::size_t begin = index;
			while (index < text.size() && !std::isspace(static_cast<unsigned char>(text[index]))) {
				++index;
			}
			token.assign(text.substr(begin, index - begin));
		}
		tokens.emplace_back(std::move(token));
	}
	return tokens;
}

double parse_number(
	const std::filesystem::path& path,
	int line,
	const std::string& text,
	std::string_view what)
{
	double value = 0.0;
	const char* begin = text.data();
	const char* end = begin + text.size();
	const auto result = std::from_chars(begin, end, value);
	if (result.ec != std::errc{} || result.ptr != end) {
		fail_case(path, line, std::format("{} is not a number: '{}'", what, text));
	}
	return value;
}

std::size_t parse_size(
	const std::filesystem::path& path,
	int line,
	const std::string& text,
	std::string_view what)
{
	std::size_t value = 0;
	const char* begin = text.data();
	const char* end = begin + text.size();
	const auto result = std::from_chars(begin, end, value);
	if (result.ec != std::errc{} || result.ptr != end) {
		fail_case(path, line, std::format("{} is not a non-negative integer: '{}'", what, text));
	}
	return value;
}

bool parse_bool(
	const std::filesystem::path& path,
	int line,
	const std::string& text,
	std::string_view what)
{
	const auto lower = ascii_lower(text);
	if (lower == "true" || lower == "1" || lower == "yes") {
		return true;
	}
	if (lower == "false" || lower == "0" || lower == "no") {
		return false;
	}
	fail_case(path, line, std::format("{} is not a boolean: '{}'", what, text));
}

Type parse_type(
	const std::filesystem::path& path,
	int line,
	const std::string& text)
{
	const auto upper = ascii_upper(text);
	if (upper == "NUM") return Type::T_NUM;
	if (upper == "STR") return Type::T_STR;
	if (upper == "BOOL") return Type::T_BOOL;
	if (upper == "INST") return Type::T_INST;
	if (upper == "ANY") return Type::T_ANY;
	fail_case(path, line, std::format("unknown import type '{}'", text));
}

void require_args(
	const ScriptCase& test,
	const Expectation& expectation,
	std::size_t expected_count)
{
	if (expectation.args.size() != expected_count) {
		fail_case(test.path, expectation.line, std::format(
			"@expect {} expects {} argument(s), got {}",
			expectation.command, expected_count, expectation.args.size()));
	}
}

void require_args_range(
	const ScriptCase& test,
	const Expectation& expectation,
	std::size_t minimum_count,
	std::size_t maximum_count)
{
	if (expectation.args.size() < minimum_count || expectation.args.size() > maximum_count) {
		fail_case(test.path, expectation.line, std::format(
			"@expect {} expects {}..{} argument(s), got {}",
			expectation.command, minimum_count, maximum_count, expectation.args.size()));
	}
}

std::string join_args(const std::vector<std::string>& args, std::size_t begin = 0)
{
	std::string result;
	for (std::size_t index = begin; index < args.size(); ++index) {
		if (!result.empty()) result.push_back(' ');
		result += args[index];
	}
	return result;
}

void expect_number(
	const ScriptCase& test,
	int line,
	std::string_view label,
	double expected,
	double actual,
	double tolerance)
{
	if (!std::isfinite(actual) || std::abs(expected - actual) > tolerance) {
		fail_case(test.path, line, std::format(
			"{} mismatch: expected {}, got {} (tolerance {})",
			label, expected, actual, tolerance));
	}
}

void expect_text(
	const ScriptCase& test,
	int line,
	std::string_view label,
	std::string_view expected,
	std::string_view actual)
{
	if (expected != actual) {
		fail_case(test.path, line, std::format(
			"{} mismatch: expected '{}', got '{}'", label, expected, actual));
	}
}

const Instance& class_instance_at(
	const ScriptCase& test,
	const Scene& scene,
	int line,
	std::string_view cls_name,
	std::size_t one_based_index)
{
	const auto& ids = scene.cls_insts(cls_name);
	if (one_based_index == 0 || one_based_index > ids.size()) {
		fail_case(test.path, line, std::format(
			"class '{}' index {} is out of range (count {})",
			cls_name, one_based_index, ids.size()));
	}
	return scene.inst_at(ids[one_based_index - 1]);
}

bool lowered_equals(std::string_view lhs, std::string_view rhs)
{
	std::string a(lhs);
	std::string b(rhs);
	return ascii_lower(std::move(a)) == ascii_lower(std::move(b));
}

ScriptCase parse_script_case(const std::filesystem::path& path)
{
	std::ifstream input(path, std::ios::binary);
	if (!input) {
		throw std::runtime_error(std::format("Cannot open semantic case '{}'", path.generic_string()));
	}
	std::ostringstream buffer;
	buffer << input.rdbuf();
	ScriptCase test;
	test.path = path;
	test.source = buffer.str();
	if (test.source.starts_with("\xEF\xBB\xBF")) {
		test.source.erase(0, 3);
	}

	std::istringstream lines(test.source);
	std::string line;
	int line_number = 0;
	while (std::getline(lines, line)) {
		++line_number;
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}

		const auto trimmed = trim_left(line);
		if (!trimmed.starts_with('#')) {
			continue;
		}
		std::string_view after_comment = std::string_view(trimmed).substr(1);
		while (!after_comment.empty() &&
			   (after_comment.front() == ' ' || after_comment.front() == '\t')) {
			after_comment.remove_prefix(1);
		}
		if (!after_comment.starts_with('@')) {
			continue;
		}

		after_comment.remove_prefix(1);
		// 说明文字不参与 token 解析，允许任意内容。
		const auto command_end = after_comment.find_first_of(" \t");
		const auto command_text = command_end == std::string_view::npos
			? after_comment
			: after_comment.substr(0, command_end);
		if (ascii_lower(std::string(command_text)) == "description") {
			continue;
		}

		auto tokens = tokenize(path, line_number, after_comment);
		if (tokens.empty()) {
			fail_case(path, line_number, "empty metadata directive");
		}
		const auto command = ascii_lower(tokens.front());
		tokens.erase(tokens.begin());

		if (command == "image") {
			if (test.has_image) {
				fail_case(path, line_number, "duplicate @image directive");
			}
			if (tokens.size() != 2 && tokens.size() != 3) {
				fail_case(path, line_number, "@image expects W H [path]");
			}
			test.image.width = parse_number(path, line_number, tokens[0], "image width");
			test.image.height = parse_number(path, line_number, tokens[1], "image height");
			if (tokens.size() == 3) test.image.path = tokens[2];
			test.has_image = true;
			continue;
		}

		if (command == "instance") {
			if (tokens.size() != 6) {
				fail_case(path, line_number,
					"@instance expects CLASS X Y W H CONF (use '-' for an orphan instance)");
			}
			InstanceDef def;
			def.line = line_number;
			if (tokens[0] != "-") {
				def.cls_name = tokens[0];
			}
			def.x = parse_number(path, line_number, tokens[1], "instance x");
			def.y = parse_number(path, line_number, tokens[2], "instance y");
			def.w = parse_number(path, line_number, tokens[3], "instance width");
			def.h = parse_number(path, line_number, tokens[4], "instance height");
			def.conf = parse_number(path, line_number, tokens[5], "instance confidence");
			test.instances.emplace_back(std::move(def));
			continue;
		}

		if (command == "add_to") {
			if (tokens.size() != 2) {
				fail_case(path, line_number, "@add_to expects CLASS INSTANCE_ID");
			}
			AddToDef def;
			def.line = line_number;
			def.cls_name = tokens[0];
			def.id = parse_size(path, line_number, tokens[1], "instance id");
			test.memberships.emplace_back(std::move(def));
			continue;
		}

		if (command == "import") {
			if (tokens.size() != 3) {
				fail_case(path, line_number, "@import expects TYPE NAME VALUE");
			}
			ImportDef def;
			def.line = line_number;
			def.type = parse_type(path, line_number, tokens[0]);
			def.name = ascii_upper(tokens[1]);
			def.literal = tokens[2];
			test.imports.emplace_back(std::move(def));
			continue;
		}

		if (command == "expect") {
			if (tokens.empty()) {
				fail_case(path, line_number, "@expect requires a command and its arguments");
			}
			Expectation expectation;
			expectation.line = line_number;
			expectation.command = ascii_lower(tokens[0]);
			expectation.args.assign(tokens.begin() + 1, tokens.end());
			test.expectations.emplace_back(std::move(expectation));
			continue;
		}

		fail_case(path, line_number, std::format("unknown metadata directive '@{}'", command));
	}

	if (test.expectations.empty()) {
		fail_case(path, 0, "semantic case has no @expect assertions");
	}
	bool has_compile_expectations = false;
	bool has_runtime_expectation = false;
	for (const auto& expectation : test.expectations) {
		if (expectation.command.starts_with("compile_")) {
			has_compile_expectations = true;
		}
		if (expectation.command.starts_with("runtime_")) {
			has_runtime_expectation = true;
		}
	}
	if (has_compile_expectations && has_runtime_expectation) {
		fail_case(path, 0, "a case cannot expect both compile and runtime errors");
	}
	if (has_compile_expectations) {
		for (const auto& expectation : test.expectations) {
			if (!expectation.command.starts_with("compile_")) {
				fail_case(path, expectation.line,
					"compile-error cases may only contain compile_* expectations");
			}
		}
	}
	if (has_runtime_expectation) {
		for (const auto& expectation : test.expectations) {
			if (expectation.command != "runtime_error"
				&& expectation.command != "runtime_what_contains") {
				fail_case(path, expectation.line,
					"runtime-error cases may only contain runtime error expectations");
			}
		}
	}
	return test;
}

Scene make_input_scene(const ScriptCase& test)
{
	Scene scene(test.image);
	for (const auto& def : test.instances) {
		const auto handle = scene.inst_add(
			Instance(def.x, def.y, def.w, def.h, def.conf));
		if (def.cls_name.has_value()) {
			scene.cls_add_inst(*def.cls_name, handle.id);
		}
	}
	for (const auto& def : test.memberships) {
		if (def.id == 0 || !scene.inst_exists(def.id)) {
			fail_case(test.path, def.line,
				std::format("@add_to refers to missing instance id {}", def.id));
		}
		scene.cls_add_inst(def.cls_name, def.id);
	}
	for (const auto& def : test.imports) {
		Val value;
		switch (def.type) {
		using enum Type;
		case T_NUM:
			value = Val(parse_number(test.path, def.line, def.literal, "import value"));
			break;
		case T_BOOL:
			value = Val(parse_bool(test.path, def.line, def.literal, "import value"));
			break;
		case T_STR:
			value = Val(def.literal);
			break;
		case T_INST: {
			if (!def.literal.starts_with('#') || def.literal.size() == 1) {
				fail_case(test.path, def.line,
					"INST imports use a handle reference such as #3");
			}
			const auto id = parse_size(test.path, def.line,
				def.literal.substr(1), "import instance id");
			if (!scene.inst_exists(id)) {
				fail_case(test.path, def.line,
					std::format("@import refers to missing instance id {}", id));
			}
			value = Val(scene.inst_handle(static_cast<double>(id)));
			break;
		}
		case T_ANY:
			fail_case(test.path, def.line, "ANY imports are intentionally not supported by the fixture");
		default:
			fail_case(test.path, def.line, "invalid import type");
		}
		scene.io_import(def.name, std::move(value));
	}
	return scene;
}

PACompileError::Kind parse_compile_error_kind(
	const ScriptCase& test,
	const Expectation& expectation)
{
	if (expectation.args.empty()) {
		fail_case(test.path, expectation.line, "@expect compile_error expects a kind");
	}
	const auto kind = ascii_lower(expectation.args[0]);
	if (kind == "syntax") return PACompileError::Kind::Syntax;
	if (kind == "semantic") return PACompileError::Kind::Semantic;
	if (kind == "internal") return PACompileError::Kind::Internal;
	fail_case(test.path, expectation.line,
		std::format("unknown compile error kind '{}'", expectation.args[0]));
}

void check_number_expectation(
	const ScriptCase& test,
	const Expectation& expectation,
	const Val& actual,
	std::size_t expected_index)
{
	require_args_range(test, expectation, expected_index + 1, expected_index + 2);
	const double expected = parse_number(
		test.path, expectation.line, expectation.args[expected_index], "expected number");
	double tolerance = 1e-9;
	if (expectation.args.size() == expected_index + 2) {
		tolerance = parse_number(
			test.path, expectation.line, expectation.args[expected_index + 1], "tolerance");
	}
	expect_number(test, expectation.line, expectation.command, expected, actual.as_num(), tolerance);
}

void check_compile_expectation(
	const ScriptCase& test,
	const Expectation& expectation,
	const PACompileError& error)
{
	const auto& command = expectation.command;
	if (command == "compile_error") {
		const auto kind = parse_compile_error_kind(test, expectation);
		if (error.kind() != kind) {
			fail_case(test.path, expectation.line, std::format(
				"compile error kind mismatch: expected {}, got {}",
				PACompileError::kind_name(kind), PACompileError::kind_name(error.kind())));
		}
		if (expectation.args.size() > 1) {
			const auto needle = join_args(expectation.args, 1);
			const std::string what = error.what();
			if (what.find(needle) == std::string::npos) {
				fail_case(test.path, expectation.line, std::format(
					"compile error text does not contain '{}': {}", needle, what));
			}
		}
		return;
	}
	if (command == "compile_line") {
		require_args(test, expectation, 1);
		const auto expected = parse_number(test.path, expectation.line, expectation.args[0], "line");
		if (static_cast<double>(error.line()) != expected) {
			fail_case(test.path, expectation.line,
				std::format("compile error line mismatch: expected {}, got {}", expected, error.line()));
		}
		return;
	}
	if (command == "compile_column") {
		require_args(test, expectation, 1);
		const auto expected = parse_number(test.path, expectation.line, expectation.args[0], "column");
		if (static_cast<double>(error.column()) != expected) {
			fail_case(test.path, expectation.line,
				std::format("compile error column mismatch: expected {}, got {}", expected, error.column()));
		}
		return;
	}
	if (command == "compile_source_line") {
		require_args(test, expectation, 1);
		if (!error.has_source_line()) {
			fail_case(test.path, expectation.line, "compile error did not include a source line");
		}
		expect_text(test, expectation.line, "compile source line", expectation.args[0], error.source_line());
		return;
	}
	if (command == "compile_hint_contains") {
		require_args(test, expectation, 1);
		if (error.hint().find(expectation.args[0]) == std::string::npos) {
			fail_case(test.path, expectation.line, std::format(
				"compile hint does not contain '{}': {}", expectation.args[0], error.hint()));
		}
		return;
	}
	if (command == "compile_message_contains") {
		require_args(test, expectation, 1);
		if (error.message().find(expectation.args[0]) == std::string::npos) {
			fail_case(test.path, expectation.line, std::format(
				"compile message does not contain '{}': {}", expectation.args[0], error.message()));
		}
		return;
	}
	if (command == "compile_what_contains") {
		require_args(test, expectation, 1);
		const std::string what = error.what();
		if (what.find(expectation.args[0]) == std::string::npos) {
			fail_case(test.path, expectation.line, std::format(
				"compile error text does not contain '{}': {}", expectation.args[0], what));
		}
		return;
	}
	if (command == "compile_what_not_contains") {
		require_args(test, expectation, 1);
		const std::string what = error.what();
		if (what.find(expectation.args[0]) != std::string::npos) {
			fail_case(test.path, expectation.line, std::format(
				"compile error text unexpectedly contains '{}': {}", expectation.args[0], what));
		}
		return;
	}
	if (command == "compile_raw_nonempty") {
		require_args(test, expectation, 0);
		if (error.raw_message().empty()) {
			fail_case(test.path, expectation.line, "compile error has empty raw_message");
		}
		return;
	}
	if (command == "compile_has_source_line") {
		require_args(test, expectation, 1);
		if (error.has_source_line() != parse_bool(
				test.path, expectation.line, expectation.args[0], "has source line")) {
			fail_case(test.path, expectation.line,
				std::format("compile error has_source_line mismatch: got {}", error.has_source_line()));
		}
		return;
	}
	fail_case(test.path, expectation.line,
		std::format("unknown compile expectation '{}'", command));
}

void check_output_expectation(
	const ScriptCase& test,
	const Expectation& expectation,
	const Scene& output)
{
	const auto& cmd = expectation.command;
	const auto& args = expectation.args;

	if (cmd == "count") {
		require_args(test, expectation, 2);
		const auto expected = parse_size(test.path, expectation.line, args[1], "count");
		const auto actual = output.cls_inst_count(args[0]);
		if (actual != expected) {
			fail_case(test.path, expectation.line, std::format(
				"class '{}' count mismatch: expected {}, got {}", args[0], expected, actual));
		}
		return;
	}
	if (cmd == "inst_count") {
		require_args(test, expectation, 1);
		const auto expected = parse_size(test.path, expectation.line, args[0], "instance count");
		if (output.inst_count() != expected) {
			fail_case(test.path, expectation.line, std::format(
				"instance count mismatch: expected {}, got {}", expected, output.inst_count()));
		}
		return;
	}
	if (cmd == "class_exists") {
		require_args(test, expectation, 2);
		const bool expected = parse_bool(test.path, expectation.line, args[1], "class exists");
		const bool actual = output.cls_exists(args[0]);
		if (actual != expected) {
			fail_case(test.path, expectation.line, std::format(
				"class '{}' exists mismatch: expected {}, got {}", args[0], expected, actual));
		}
		return;
	}
	if (cmd == "ids") {
		require_args_range(test, expectation, 1, 100000);
		const auto& actual = output.cls_insts(args[0]);
		std::vector<InstId> expected;
		expected.reserve(args.size() - 1);
		for (std::size_t index = 1; index < args.size(); ++index) {
			expected.emplace_back(
				parse_size(test.path, expectation.line, args[index], "instance id"));
		}
		if (actual != expected) {
			auto render = [](const std::vector<InstId>& ids) {
				std::string text;
				for (const auto id : ids) {
					if (!text.empty()) text.push_back(',');
					text += std::to_string(id);
				}
				return text;
			};
			fail_case(test.path, expectation.line, std::format(
				"class '{}' ids mismatch: expected [{}], got [{}]",
				args[0], render(expected), render(actual)));
		}
		return;
	}
	if (cmd == "class_num" || cmd == "class_bool" || cmd == "class_str") {
		require_args_range(test, expectation, 3, 4);
		const auto value = output.cls_prop(args[0], ascii_upper(args[1]));
		if (cmd == "class_num") {
			check_number_expectation(test, expectation, value, 2);
		}
		else if (cmd == "class_bool") {
			const bool expected = parse_bool(test.path, expectation.line, args[2], "boolean value");
			if (value.as_bool() != expected) {
				fail_case(test.path, expectation.line, std::format(
					"class '{}' property '{}' mismatch: expected {}, got {}",
					args[0], args[1], expected, value.as_bool()));
			}
		}
		else {
			expect_text(test, expectation.line,
				std::format("class '{}' property '{}'", args[0], args[1]),
				args[2], value.as_str());
		}
		return;
	}
	if (cmd == "inst_num" || cmd == "inst_bool" || cmd == "inst_str") {
		require_args_range(test, expectation, 4, 5);
		const auto index = parse_size(test.path, expectation.line, args[1], "class index");
		const auto handle = output.cls_inst_at(args[0], static_cast<double>(index));
		const auto value = output.inst_prop(handle, ascii_upper(args[2]));
		if (cmd == "inst_num") {
			check_number_expectation(test, expectation, value, 3);
		}
		else if (cmd == "inst_bool") {
			const bool expected = parse_bool(test.path, expectation.line, args[3], "boolean value");
			if (value.as_bool() != expected) {
				fail_case(test.path, expectation.line, std::format(
					"class '{}' index {} property '{}' mismatch: expected {}, got {}",
					args[0], index, args[2], expected, value.as_bool()));
			}
		}
		else {
			expect_text(test, expectation.line,
				std::format("class '{}' index {} property '{}'", args[0], index, args[2]),
				args[3], value.as_str());
		}
		return;
	}
	if (cmd == "by_id_num" || cmd == "by_id_bool" || cmd == "by_id_str") {
		require_args_range(test, expectation, 3, 4);
		const auto id = parse_size(test.path, expectation.line, args[0], "instance id");
		const auto value = output.inst_prop(
			InstanceHandle{ id, std::nullopt }, ascii_upper(args[1]));
		if (cmd == "by_id_num") {
			check_number_expectation(test, expectation, value, 2);
		}
		else if (cmd == "by_id_bool") {
			const bool expected = parse_bool(test.path, expectation.line, args[2], "boolean value");
			if (value.as_bool() != expected) {
				fail_case(test.path, expectation.line, std::format(
					"instance {} property '{}' mismatch: expected {}, got {}",
					id, args[1], expected, value.as_bool()));
			}
		}
		else {
			expect_text(test, expectation.line,
				std::format("instance {} property '{}'", id, args[1]), args[2], value.as_str());
		}
		return;
	}
	if (cmd == "export_num" || cmd == "export_bool" || cmd == "export_str") {
		require_args_range(test, expectation, 2, 3);
		const auto value = output.io_export(args[0]);
		if (cmd == "export_num") {
			check_number_expectation(test, expectation, value, 1);
		}
		else if (cmd == "export_bool") {
			const bool expected = parse_bool(test.path, expectation.line, args[1], "boolean value");
			if (value.as_bool() != expected) {
				fail_case(test.path, expectation.line, std::format(
					"export '{}' mismatch: expected {}, got {}", args[0], expected, value.as_bool()));
			}
		}
		else {
			expect_text(test, expectation.line,
				std::format("export '{}'", args[0]), args[1], value.as_str());
		}
		return;
	}
	if (cmd == "export_inst") {
		require_args(test, expectation, 2);
		const auto expected = parse_size(test.path, expectation.line, args[1], "instance id");
		const auto handle = output.io_export(args[0]).as_inst();
		if (handle.id != expected) {
			fail_case(test.path, expectation.line, std::format(
				"export '{}' instance id mismatch: expected {}, got {}",
				args[0], expected, handle.id));
		}
		return;
	}
	if (cmd == "no_export") {
		require_args(test, expectation, 1);
		try {
			(void)output.io_export(args[0]);
		}
		catch (const PARuntimeError&) {
			return;
		}
		fail_case(test.path, expectation.line,
			std::format("export '{}' unexpectedly exists", args[0]));
	}
	if (cmd == "no_import") {
		require_args(test, expectation, 1);
		if (output.io_contains(ascii_upper(args[0]))) {
			fail_case(test.path, expectation.line,
				std::format("host variable '{}' unexpectedly exists", args[0]));
		}
		return;
	}
	if (cmd == "same_instance") {
		require_args(test, expectation, 4);
		const auto index1 = parse_size(test.path, expectation.line, args[1], "class index");
		const auto index2 = parse_size(test.path, expectation.line, args[3], "class index");
		const auto& first = class_instance_at(test, output, expectation.line, args[0], index1);
		const auto& second = class_instance_at(
			test, output, expectation.line, args[2], index2);
		if (first.id() != second.id() || &first != &second) {
			fail_case(test.path, expectation.line, std::format(
				"expected the same instance, got id {} and id {}", first.id(), second.id()));
		}
		return;
	}
	fail_case(test.path, expectation.line,
		std::format("unknown output expectation '{}'", cmd));
}

void execute_case(const ScriptCase& test)
{
	const auto input = make_input_scene(test);
	bool has_compile_expectations = false;
	bool has_runtime_expectation = false;
	for (const auto& expectation : test.expectations) {
		if (expectation.command.starts_with("compile_")) has_compile_expectations = true;
		if (expectation.command.starts_with("runtime_")) has_runtime_expectation = true;
	}

	if (has_compile_expectations) {
		try {
			(void)Compiler{}.compile(test.source);
		}
		catch (const PACompileError& error) {
			for (const auto& expectation : test.expectations) {
				check_compile_expectation(test, expectation, error);
			}
			return;
		}
		catch (const std::exception& error) {
			fail_case(test.path, 0, std::format(
				"expected PACompileError, got {}: {}", typeid(error).name(), error.what()));
		}
		fail_case(test.path, 0, "expected compilation to fail, but it succeeded");
	}

	Program program = [&]() {
		try {
			return Compiler{}.compile(test.source);
		}
		catch (const PACompileError& error) {
			fail_case(test.path, 0, std::format("unexpected compile error: {}", error.what()));
		}
	}();

	if (has_runtime_expectation) {
		try {
			(void)program.evaluate(input);
		}
		catch (const PARuntimeError& error) {
			for (const auto& expectation : test.expectations) {
				if (expectation.command == "runtime_error") {
					const auto needle = join_args(expectation.args);
					if (!needle.empty() && std::string_view(error.what()).find(needle) == std::string_view::npos) {
						fail_case(test.path, expectation.line, std::format(
							"runtime error text does not contain '{}': {}", needle, error.what()));
					}
				}
				else if (expectation.command == "runtime_what_contains") {
					const auto needle = join_args(expectation.args);
					if (std::string_view(error.what()).find(needle) == std::string_view::npos) {
						fail_case(test.path, expectation.line, std::format(
							"runtime error text does not contain '{}': {}", needle, error.what()));
					}
				}
			}
			return;
		}
		catch (const std::exception& error) {
			fail_case(test.path, 0, std::format(
				"expected PARuntimeError, got {}: {}", typeid(error).name(), error.what()));
		}
		fail_case(test.path, 0, "expected evaluation to fail, but it succeeded");
	}

	Scene output = [&]() {
		try {
			return program.evaluate(input);
		}
		catch (const std::exception& error) {
			fail_case(test.path, 0, std::format("unexpected runtime error: {}", error.what()));
		}
	}();

	for (const auto& expectation : test.expectations) {
		check_output_expectation(test, expectation, output);
	}
}

std::filesystem::path cases_root()
{
	return std::filesystem::path(POSTANVIL_TEST_CASES_DIR);
}

} // namespace

std::vector<std::filesystem::path> semantic_case_files()
{
	std::vector<std::filesystem::path> files;
	const auto root = cases_root();
	if (!std::filesystem::exists(root)) {
		return files;
	}
	for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
		if (entry.is_regular_file() && entry.path().extension() == ".pa") {
			files.emplace_back(entry.path());
		}
	}
	std::ranges::sort(files, [](const auto& lhs, const auto& rhs) {
		return lhs.generic_string() < rhs.generic_string();
	});
	return files;
}

std::string semantic_case_name(const std::filesystem::path& path)
{
	std::error_code error;
	const auto relative = std::filesystem::relative(path, cases_root(), error);
	if (!error && !relative.empty() && !relative.generic_string().starts_with("..")) {
		return relative.generic_string();
	}
	return path.filename().generic_string();
}

void run_script_case(const std::filesystem::path& path)
{
	const auto test = parse_script_case(path);
	execute_case(test);
}

int run_script_suite(const std::vector<std::filesystem::path>& cases)
{
	std::size_t passed = 0;
	for (const auto& path : cases) {
		const auto name = semantic_case_name(path);
		try {
			run_script_case(path);
			++passed;
			std::cout << framework::color_green() << "[PASS] " << framework::color_reset()
				<< "semantic/" << name << '\n';
		}
		catch (const std::exception& error) {
			std::cerr << framework::color_red() << "[FAIL] " << framework::color_reset()
				<< "semantic/" << name << ": " << error.what() << '\n';
		}
		catch (...) {
			std::cerr << framework::color_red() << "[FAIL] " << framework::color_reset()
				<< "semantic/" << name << ": unknown exception\n";
		}
	}

	const auto total = cases.size();
	const auto failed = total - passed;
	std::cout << "\nPostAnvil semantic tests: "
		<< framework::color_green() << passed << framework::color_reset() << " passed, "
		<< framework::color_red() << failed << framework::color_reset() << " failed, "
		<< total << " total\n";
	return failed == 0 ? 0 : 1;
}

int run_all_script_cases()
{
	return run_script_suite(semantic_case_files());
}

} // namespace postanvil::test
