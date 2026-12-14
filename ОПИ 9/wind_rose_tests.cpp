#ifdef WIND_NATIVE_TESTS
#include <CppUnitTest.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(WindRoseTests) {
public:
    TEST_METHOD(TestMethod1) {}
};
#else
int main() {
    return 0;
}
#endif
