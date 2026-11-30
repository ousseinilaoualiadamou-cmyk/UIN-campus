#include "note.hpp"
#include <stdexcept>
Note::Note(double valeur) : valeur_{valeur}
{
if (valeur_ < 0.0 || valeur_ > 20.0) {
throw std::invalid_argument("Note hors de l'intervalle [0 ; 20]");
}
}
bool Note::estValidante() const
{
return valeur_ >= 10.0;
}