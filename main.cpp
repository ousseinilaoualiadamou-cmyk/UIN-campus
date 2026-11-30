#include "note.hpp"
#include <print>
int main()
{
const Note n{14.5};
std::println("{} : {}", n.valeur(), n.estValidante() ? "validée" : "non validée");
}