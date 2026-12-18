// A case whose name CTest splits at ';' (SMB-M87/Kinetra-Lab#997). doctest_discover_tests
// registers it by name, the split gives filters that match no case, and the shared main()
// must fail that run; CMakeLists.txt marks the discovered entries WILL_FAIL. Run directly,
// without a filter, the case passes. Keep the ';' in the name: it is what this suite tests.
#include <doctest/doctest.h>

TEST_CASE("a name split by CTest; never runs and so must fail") {
    CHECK(true);
}
