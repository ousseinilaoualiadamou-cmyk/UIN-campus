#include "uincampus/traceur.hpp"
#include <print>
#include <vector>

int main() {
  std::vector<Traceur> v;
  v.push_back(Traceur{"A"});
  v.push_back(Traceur{"B"});
  v.push_back(Traceur{"C"});
  std::println("fin du remplissage");
}