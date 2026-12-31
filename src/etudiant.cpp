#include "uincampus/etudiant.hpp"

#include <algorithm>
#include <cassert>
#include <format>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)} {
  // Le matricule est déjà valide : c'est Matricule qui le garantit.
  if (identite_.nom.empty() || identite_.prenom.empty()) {
    throw std::invalid_argument(
        std::format("Étudiant {} : le nom et le prénom sont obligatoires",
                    identite_.matricule));
  }
}

Etudiant::Etudiant(Identite identite,
                   std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
  for (const ResultatUE &resultat : resultats) {
    enregistrerResultat(resultat.ue, resultat.note);
  }
}

std::string Etudiant::nomComplet() const {
  return std::format("{} {}", identite_.prenom, identite_.nom);
}

void Etudiant::enregistrerResultat(UE ue, Note note) {
  for (ResultatUE &resultat : resultats_) {
    if (resultat.ue.code() == ue.code()) {
      resultat.note = note; // l'invariant « un résultat par UE » est préservé
      return;
    }
  }
  resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}

const ResultatUE &Etudiant::meilleurResultat() const {
  assert(aDesResultats() && "Etudiant::meilleurResultat() : aucun résultat");
  return *std::ranges::max_element(resultats_, {}, &ResultatUE::note);
}

double Etudiant::moyenne() const {
  assert(aDesResultats() && "Etudiant::moyenne() : aucun résultat");

  double sommePonderee{0.0};
  double sommeCoefficients{0.0};
  for (const ResultatUE &resultat : resultats_) {
    sommePonderee += resultat.note.valeur() * resultat.ue.coefficient();
    sommeCoefficients += resultat.ue.coefficient();
  }
  return sommePonderee / sommeCoefficients;
}

int Etudiant::creditsObtenus() const {
  int total{0};
  for (const ResultatUE &resultat : resultats_) {
    if (resultat.note.estValidante()) {
      total += resultat.ue.credits();
    }
  }
  return total;
}

int Etudiant::creditsInscrits() const {
  int total{0};
  for (const ResultatUE &resultat : resultats_) {
    total += resultat.ue.credits();
  }
  return total;
}

Mention Etudiant::mention() const { return mentionPour(moyenne()); }

} // namespace uin