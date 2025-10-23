#include <field/property.h>

#include "logger.h"

class TestClass {
  ENABLE_PROPERTIES

  TestClass(fld::test::Log& log) : mLogger(log) {}

  PROPERTY(fld::test::Logger, Logger)
};

int set_by_name(int argc, char* argv[]) {
  {
    fld::test::Log copy_log;

    {
      TestClass test_calss(copy_log);

      fld::test::Logger new_logger(copy_log);

      test_calss.Set<"Logger">(new_logger);
    }

    if (copy_log.Ctors() != 2 || copy_log.CopyCtors() != 0 ||
        copy_log.MoveCtors() != 0 || copy_log.Copies() != 1 ||
        copy_log.Moves() != 0 || copy_log.Dtors() != 2)
      return 1;
  }

  {
    fld::test::Log copy_log;

    {
      TestClass test_calss(copy_log);

      fld::test::Logger new_logger(copy_log);

      fld::Set<"Logger">(test_calss, new_logger);
    }

    if (copy_log.Ctors() != 2 || copy_log.CopyCtors() != 0 ||
        copy_log.MoveCtors() != 0 || copy_log.Copies() != 1 ||
        copy_log.Moves() != 0 || copy_log.Dtors() != 2)
      return 1;
  }

  {
    fld::test::Log copy_log;

    {
      TestClass test_calss(copy_log);

      fld::test::Logger new_logger(copy_log);

      test_calss.Set<"Logger">(std::move(new_logger));
    }

    if (copy_log.Ctors() != 2 || copy_log.CopyCtors() != 0 ||
        copy_log.MoveCtors() != 0 || copy_log.Copies() != 0 ||
        copy_log.Moves() != 1 || copy_log.Dtors() != 2)
      return 1;
  }

  {
    fld::test::Log copy_log;

    {
      TestClass test_calss(copy_log);

      fld::test::Logger new_logger(copy_log);

      fld::Set<"Logger">(test_calss, std::move(new_logger));
    }

    if (copy_log.Ctors() != 2 || copy_log.CopyCtors() != 0 ||
        copy_log.MoveCtors() != 0 || copy_log.Copies() != 0 ||
        copy_log.Moves() != 1 || copy_log.Dtors() != 2)
      return 1;
  }

  return 0;
}
