# Fields
This project implements the functionality of linking fields of structures and classes with their string names and various algorithms for them.

# Example
This functionality is well suited for working with external sources. For example, it allows you to perform serialization/deserialization for transmission over the network or the creation and reading of SQL queries.

```C++
#include <format>
#include <iostream>

#include <field/algorithm.h>

struct ShortUserData {
  ENABLE_FIELDS

  FIELD(long, ID)
  FIELD(std::string, Name)
};

struct UserData {
  ENABLE_FIELDS

  FIELD(long, ID)
  FIELD(std::string, Name)
  FIELD(std::string, Login)
  FIELD(long, Score)
};

template <typename T>
std::string GetSQLQuery() {
  if (fld::Size<T>() == 0)
    return {};

  std::string target_list;

  fld::ForeachName<T>(
      [&](std::string_view name) { target_list.append(name).append(","); });

  target_list.pop_back();

  return std::format(R"#(SELECT {} FROM "User" WHERE "ID" = $1)#", target_list);
}

int main() {
  std::cout << GetSQLQuery<ShortUserData>() << std::endl;
  std::cout << GetSQLQuery<UserData>() << std::endl;
}
```
