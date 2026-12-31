#include "uincampus/note.hpp"
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <string>

namespace uin {

namespace {

/// Vrai si la valeur est dans [noteMin ; noteMax]. Rejette aussi NaN, car toute
/// comparaison avec NaN est fausse.
bool dansBareme(double valeur) {
  return valeur >= noteMin && valeur <= noteMax;
}

} // namespace

Note::Note(double valeur) : valeur_{valeur} {
  if (!dansBareme(valeur_)) {
    throw std::invalid_argument("Note hors barème : " + std::to_string(valeur) +
                                " (attendu entre " + std::to_string(noteMin) +
                                " et " + std::to_string(noteMax) + ")");
  }
}

Note Note::depuisBareme(double valeur, double bareme) {
  if (!(bareme > 0.0) || !std::isfinite(bareme)) {
    throw std::invalid_argument("Barème invalide : " + std::to_string(bareme));
  }
  if (!(valeur >= 0.0 && valeur <= bareme)) {
    throw std::invalid_argument("Note obtenue hors du barème " +
                                std::to_string(bareme) + " : " +
                                std::to_string(valeur));
  }
  return Note{valeur * noteMax / bareme};
}

std::ostream &operator<<(std::ostream &flux, const Note &note) {
  return flux << note.valeur_;
}

namespace litteraux {

Note operator""_note(long double valeur) {
  return Note{static_cast<double>(valeur)};
}

Note operator""_note(unsigned long long valeur) {
  return Note{static_cast<double>(valeur)};
}

} // namespace litteraux

} // namespace uin