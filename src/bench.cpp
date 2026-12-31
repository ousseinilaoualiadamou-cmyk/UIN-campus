#include "uincampus/tableau_notes.hpp"
#include <chrono>
#include <cstdio>
#include <vector>

int main() {
  using Horloge = std::chrono::steady_clock;
  const auto debut = Horloge::now();

  std::vector<TableauNotes> v; // sans reserve
  for (int i{0}; i < 1000; ++i) {
    v.push_back(TableauNotes{10'000});
  }

  const auto fin = Horloge::now();
  const auto ms =
      std::chrono::duration_cast<std::chrono::milliseconds>(fin - debut);
  std::printf("%zu éléments : %lld ms\n", v.size(),
              static_cast<long long>(ms.count()));
}