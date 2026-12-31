#pragma once
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include <initializer_list>
#include <string>
#include <type_traits>
#include <vector>

namespace uin {

/// Identité d'un étudiant. Le matricule est un type fort : il est forcément
/// bien formé.
struct Identite {
  Matricule matricule;
  std::string nom;
  std::string prenom;
};

/// Une UE et la note obtenue dans cette UE.
struct ResultatUE {
  UE ue;
  Note note;
};

/// Étudiant inscrit à l'UIN.
/// Invariants : nom et prénom non vides ; au plus un résultat par code d'UE.
class Etudiant {
public:
  /// @throws std::invalid_argument si le nom ou le prénom est vide
  explicit Etudiant(Identite identite);

  /// Constructeur à liste : crée un étudiant avec ses résultats en une
  /// instruction.
  Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

  [[nodiscard]] const Matricule &matricule() const {
    return identite_.matricule;
  }
  [[nodiscard]] const std::string &nom() const { return identite_.nom; }
  [[nodiscard]] const std::string &prenom() const { return identite_.prenom; }
  [[nodiscard]] std::string nomComplet() const;

  /// Enregistre la note obtenue dans une UE (remplace la note si l'UE est déjà
  /// présente). L'UE est un paramètre puits : passer un temporaire ou un
  /// std::move évite la copie.
  void enregistrerResultat(UE ue, Note note);

  [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }

  /// Tous les résultats, dans l'ordre d'enregistrement.
  [[nodiscard]] const std::vector<ResultatUE> &resultats() const {
    return resultats_;
  }

  /// Résultat dont la note est la plus haute (le premier en cas d'égalité).
  /// @pre aDesResultats()
  [[nodiscard]] const ResultatUE &meilleurResultat() const;

  /// Moyenne pondérée par les coefficients des UE. Précondition :
  /// aDesResultats().
  [[nodiscard]] double moyenne() const;
  [[nodiscard]] Mention mention() const;

  /// Crédits des UE validées (note validante).
  [[nodiscard]] int creditsObtenus() const;
  /// Crédits de toutes les UE où l'étudiant a un résultat.
  [[nodiscard]] int creditsInscrits() const;

private:
  Identite identite_;
  std::vector<ResultatUE> resultats_;
};

// Le filet de sécurité : Matricule et Etudiant doivent rester déplaçables sans
// exception.
static_assert(std::is_nothrow_move_constructible_v<Matricule>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);
static_assert(std::is_nothrow_move_assignable_v<Etudiant>);

} // namespace uin