#include <field/property.h>

class TestClass {
  ENABLE_PROPERTIES

  TestClass() : mPropery(10) {}

  PROPERTY(int, Propery)
};

int name(int argc, char* argv[]) {
  if (TestClass::Name<0>() != "Propery")
    return 1;

  if (fld::Name<TestClass, 0>() != "Propery")
    return 1;

  return 0;
}
