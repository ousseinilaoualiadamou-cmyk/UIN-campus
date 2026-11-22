#include "uincampus/calculs.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

namespace uin {

double somme(std::span<const double> valeurs) {
  return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}

double moyenne(std::span<const double> notes) {
  return somme(notes) / static_cast<double>(notes.size());
}

double moyenne(std::span<const double> notes,
               std::span<const double> coefficients) {
  double total = 0.0;
  double sommeCoef = 0.0;
  for (std::size_t i{0}; i < notes.size(); ++i) {
    total += notes[i] * coefficients[i];
    sommeCoef += coefficients[i];
  }
  return total / sommeCoef;
}

Statistiques calculerStatistiques(std::span<const double> notes) {
  const double moy = moyenne(notes);
  double variance = 0.0;
  for (double n : notes) {
    variance += (n - moy) * (n - moy);
  }
  variance /= static_cast<double>(notes.size());
  const auto [mini, maxi] = std::minmax_element(notes.begin(), notes.end());
  return {*mini, *maxi, moy, std::sqrt(variance)};
}

int compterValidees(std::span<const double> notes, double seuil) {
  int c{0};
  for (double n : notes) {
    if (n >= seuil)
      ++c;
  }
  return c;
}

double arrondir(double valeur, int decimales) {
  const double facteur = std::pow(10.0, decimales);
  return std::round(valeur * facteur) / facteur;
}

} // namespace uin