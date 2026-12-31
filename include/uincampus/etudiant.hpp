#pragma once
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace uin {

/// Identité d'un étudiant : données passées au constructeur.
struct Identite {
  Matricule matricule;
  std::string nom;
  std::string prenom;
};
/// Note obtenue par un étudiant dans une UE. L'UE est partagée (semestre,
/// autres étudiants).
struct ResultatUE {
  std::shared_ptr<const UE> ue;
  Note note;
};

/// Étudiant inscrit à l'UIN.
/// Invariants : ceux de Personne ; au plus un résultat par code d'UE.
class Etudiant : public Personne {
public:
  /// @throws std::invalid_argument si le nom ou le prénom est vide
  explicit Etudiant(Identite identite);

  /// Constructeur à liste : crée un étudiant avec ses résultats en une
  /// instruction.
  Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

  [[nodiscard]] const Matricule &matricule() const { return matricule_; }
  // nom(), prenom(), nomComplet() : hérités de Personne
  [[nodiscard]] std::string_view statut() const override { return "Étudiant"; }

  /// Enregistre la note obtenue dans une UE (remplace la note si l'UE est déjà
  /// présente).
  /// L'étudiant partage l'UE (paramètre puits).
  /// @throws std::invalid_argument si ue est nul
  void enregistrerResultat(std::shared_ptr<const UE> ue, Note note);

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
  Matricule matricule_;
  std::vector<ResultatUE> resultats_;
};

// Le filet de sécurité : Matricule et Etudiant doivent rester déplaçables sans
// exception.
static_assert(std::is_nothrow_move_constructible_v<Matricule>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);
static_assert(std::is_nothrow_move_assignable_v<Etudiant>);

} // namespace uin
