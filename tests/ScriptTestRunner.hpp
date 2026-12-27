#pragma once

#include <filesystem>
#include <vector>

namespace postanvil::test {

/** @brief 返回 tests/cases 下全部 .pa 语义用例，按路径排序。 */
std::vector<std::filesystem::path> semantic_case_files();

/** @brief 返回相对 tests/cases 的用例名，例如 filter/basic_confidence.pa。 */
std::string semantic_case_name(const std::filesystem::path& path);

/** @brief 解析并执行一个 .pa 语义用例，失败时抛出 std::exception。 */
void run_script_case(const std::filesystem::path& path);

/** @brief 逐个运行语义用例并打印统一汇总，返回进程退出码。 */
int run_script_suite(const std::vector<std::filesystem::path>& cases);

/** @brief 运行全部 .pa 语义用例。 */
int run_all_script_cases();

} // namespace postanvil::test
