#include <field/property.h>

class TestClass {
  ENABLE_PROPERTIES

  TestClass() : mPropery(10) {}

  PROPERTY(int, Propery)
};

int get_by_method(int argc, char* argv[]) {
  const TestClass test_calss;

  using result_type = decltype(test_calss.GetPropery());

  if (!std::is_lvalue_reference_v<result_type>)
    return 1;

  if (!std::is_const_v<std::remove_reference_t<result_type>>)
    return 1;

  if (test_calss.GetPropery() != 10)
    return 1;

  return 0;
}
