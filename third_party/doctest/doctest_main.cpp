// Provides main() and the test runner for all doctest executables.
//
// A run in which no test case passes the filters fails. CTest runs each case through a
// `--test-case=<name>` filter, and CMake splits a name at `;` into two filters that match
// nothing; without this check such a test passed without running (SMB-M87/Kinetra-Lab#997).
#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>

#include <cstdio>

namespace {

// Test cases that passed the filters in the last run; doctest reports it only to reporters.
unsigned g_cases_run = 0;
bool g_run_ended = false;

/// A listener that keeps the number of test cases that passed the filters.
struct CaseCounter final : doctest::IReporter {
    explicit CaseCounter(const doctest::ContextOptions & /*options*/) {}
    void report_query(const doctest::QueryData & /*data*/) override {}
    void test_run_start() override {}
    void test_run_end(const doctest::TestRunStats &stats) override {
        g_cases_run = stats.numTestCasesPassingFilters;
        g_run_ended = true;
    }
    void test_case_start(const doctest::TestCaseData & /*data*/) override {}
    void test_case_reenter(const doctest::TestCaseData & /*data*/) override {}
    void test_case_end(const doctest::CurrentTestCaseStats & /*stats*/) override {}
    void test_case_exception(const doctest::TestCaseException & /*exception*/) override {}
    void subcase_start(const doctest::SubcaseSignature & /*signature*/) override {}
    void subcase_end() override {}
    void log_assert(const doctest::AssertData & /*data*/) override {}
    void log_message(const doctest::MessageData & /*data*/) override {}
    void test_case_skipped(const doctest::TestCaseData & /*data*/) override {}
};

} // namespace

REGISTER_LISTENER("kinetra_case_counter", 0, CaseCounter);

int main(int argc, char **argv) {
    doctest::Context context(argc, argv);
    const int result = context.run();
    if (context.shouldExit() || !g_run_ended)
        return result; // a query such as --list-test-cases, or --help
    if (g_cases_run == 0) {
        std::fputs("[kinetra] no test case passes the filters: a name with ';' is split by CTest, "
                   "rename it (SMB-M87/Kinetra-Lab#997)\n",
                   stderr);
        return result == 0 ? 1 : result;
    }
    return result;
}
