#include <field/property.h>

class EmptyClass {
  ENABLE_PROPERTIES
};

class TestClass {
  ENABLE_PROPERTIES

  TestClass() : mPropery0(10), mPropery1(10), mPropery2(10) {}

  PROPERTY(int, Propery0)
  PROPERTY(int, Propery1)
  PROPERTY(int, Propery2)
};

int size(int argc, char* argv[]) {
  if (fld::Size<EmptyClass>() != 0)
    return 1;

  if (fld::Size<TestClass>() != 3)
    return 1;

  return 0;
}
