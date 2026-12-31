#include "uincampus/traceur.hpp"
#include <print>
#include <vector>

int main() {
  std::vector<Traceur> v;
#ifdef AVEC_RESERVE
  v.reserve(3);
#endif
#ifdef EMPLACE
  v.emplace_back("A");
  v.emplace_back("B");
  v.emplace_back("C");
#else
  v.push_back(Traceur{"A"});
  v.push_back(Traceur{"B"});
  v.push_back(Traceur{"C"});
#endif
  std::println("fin du remplissage");
}