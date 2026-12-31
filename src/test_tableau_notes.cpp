#include "uincampus/tableau_notes.hpp"
#include <cassert>
#include <type_traits>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

int main() {
  TableauNotes a{3};
  a[0] = 12.0;
  a[1] = 15.0;
  a[2] = 9.0;

  TableauNotes b = a; // copie
  b[0] = 20.0;
  assert(a[0] == 12.0); // copie profonde

  TableauNotes c{1};
  c = a; // affectation par copie
  assert(c.taille() == 3 && c[2] == 9.0);

  c = c; // auto-affectation
  assert(c.taille() == 3 && c[2] == 9.0);

  TableauNotes d = std::move(c); // déplacement
  assert(d.taille() == 3 && c.taille() == 0);

  d = std::move(d); // auto-affectation par déplacement
  assert(d.taille() == 3 && d[2] == 9.0);

  c = std::move(d); // affectation par déplacement
  assert(c.taille() == 3 && d.taille() == 0);

  std::vector<TableauNotes> v; // réallocations multiples
  for (int i{0}; i < 100; ++i) {
    v.push_back(TableauNotes{50});
  }
  assert(v.size() == 100 && v[99].taille() == 50);
  // destructions en fin de programme, dont celles des objets déplacés (taille
  // 0)
}
