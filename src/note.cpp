#include "uincampus/note.hpp"
#include <cmath>
#include <expected>
#include <format>
#include <ostream>
#include <stdexcept>
#include <string>

namespace uin {

namespace {

/// Vrai si la valeur est dans [noteMin ; noteMax]. Rejette aussi NaN.
bool dansBareme(double valeur) {
  return valeur >= noteMin && valeur <= noteMax;
}

std::string messageNoteInvalide(double valeur) {
  return std::format("Note invalide : {} (attendu entre {} et {})", valeur,
                     noteMin, noteMax);
}

} // namespace

Note::Note(double valeur) : valeur_{valeur} {
  if (!dansBareme(valeur_)) {
    throw std::invalid_argument(messageNoteInvalide(valeur_));
  }
}

std::expected<Note, std::string> Note::essayer(double valeur) {
  if (!dansBareme(valeur)) {
    return std::unexpected(messageNoteInvalide(valeur));
  }
  return Note{valeur};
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