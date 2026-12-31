// main.cpp — UIN-Campus, TP15 : gestion des erreurs
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <format>
#include <memory>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "uincampus/administratif.hpp"
#include "uincampus/calculs.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/erreurs.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/evaluation.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/semestre.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/version.hpp"

[[nodiscard]] std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation() {
  std::println(" Mode d'évaluation : 1. Examen seul  2. Contrôle continu + "
               "examen  3. Moyenne de devoirs");
  switch (uin::lireEntier(" Choix (1 à 3) : ", 1, 3)) {
  case 1:
    return std::make_unique<uin::ExamenSeul>();
  case 2: {
    const int pourcentage =
        uin::lireEntier(" Poids du contrôle continu en % (10 à 90) : ", 10, 90);
    return std::make_unique<uin::ControleContinuEtExamen>(pourcentage / 100.0);
  }
  default: {
    const int nombre = uin::lireEntier(" Nombre de devoirs (2 à 10) : ", 2, 10);
    return std::make_unique<uin::MoyenneDesDevoirs>(nombre);
  }
  }
}

[[nodiscard]] uin::UE saisirUE(int numero) {
  std::println("\nUE {}", numero);
  std::string code = uin::lireTexteNonVide(" Code : ");
  std::string intitule = uin::lireTexteNonVide(" Intitulé : ");
  const int credits = uin::lireEntier(" Crédits (1 à 30) : ", 1, 30);
  const int coefficient =
      uin::lireEntier(" Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);
  std::unique_ptr<uin::ModeEvaluation> evaluation = saisirModeEvaluation();
  return uin::UE{std::move(code), std::move(intitule), credits,
                 static_cast<double>(coefficient == 0 ? credits : coefficient),
                 std::move(evaluation)};
}

[[nodiscard]] uin::EtatCivil saisirEtatCivil() {
  return {
      .nom = uin::lireTexteNonVide(" Nom : "),
      .prenom = uin::lireTexteNonVide(" Prénom : "),
  };
}

[[nodiscard]] uin::Grade saisirGrade() {
  std::println(" 1. Assistant  2. Maître-assistant  3. Maître de conférences  "
               "4. Professeur");
  return static_cast<uin::Grade>(uin::lireEntier(" Grade (1 à 4) : ", 1, 4) -
                                 1);
}

/// Saisit un matricule : Entrée = attribution automatique, sinon format
/// UIN-AAAA-NNN.
[[nodiscard]] uin::Matricule
saisirMatricule(uin::Matricule::Generateur &generateur) {
  while (true) {
    const std::string saisie =
        uin::lireTexte(" Matricule (Entrée = attribution automatique) : ");
    if (saisie.empty()) {
      uin::Matricule attribue = generateur.suivant();
      std::println(" → matricule attribué : {}", attribue);
      return attribue;
    }
    if (uin::Matricule::estValide(saisie)) {
      return uin::Matricule{saisie};
    }
    std::println(" Format attendu : {}-AAAA-NNN (ex. {}-2026-001)",
                 uin::Matricule::prefixe, uin::Matricule::prefixe);
  }
}

/// Saisit les notes d'épreuves d'une UE et renvoie sa note finale.
[[nodiscard]] uin::Note saisirNoteFinale(const uin::UE &ue) {
  const uin::ModeEvaluation &evaluation = ue.evaluation();
  std::vector<uin::Note> epreuves;
  epreuves.reserve(evaluation.nombreEpreuves());
  for (std::size_t k{0}; k < evaluation.nombreEpreuves(); ++k) {
    epreuves.emplace_back(uin::lireNote(
        std::format(" {} — {} : ", ue.code(), evaluation.libelleEpreuve(k))));
  }
  return ue.noteFinale(epreuves);
}

void afficherSignataire(std::string_view role, const uin::Personne &personne) {
  std::println("{:<26}{} ({})", role, personne.nomComplet(), personne.statut());
}

void afficherAnnuaire(std::span<const uin::Personne *const> personnes) {
  std::println("\n{:=<64}", "");
  std::println("Annuaire ({} personnes)", personnes.size());
  std::println("{:=<64}", "");
  for (const uin::Personne *p : personnes) {
    std::println("{:<26}{}", p->statut(), p->nomComplet());
  }
}

void afficherReleve(const uin::Etudiant &etudiant,
                    const uin::Enseignant &responsable,
                    const uin::Administratif &agent) {
  std::println("\n{:=<72}", "");
  std::println("Relevé de notes — {} ({})", etudiant.nomComplet(),
               etudiant.matricule());
  std::println("{:=<72}", "");
  std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef",
               "Crédits", "Note", "Statut");
  std::println("{:-<72}", "");

  for (const auto &[ue, note] : etudiant.resultats()) {
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue->code(),
                 ue->intitule(), ue->coefficient(), ue->credits(), note,
                 note.estValidante() ? "Validée" : "Non validée");
  }
  std::println("{:-<72}", "");

  if (etudiant.aDesResultats()) {
    const auto &meilleur = etudiant.meilleurResultat();
    std::println("Moyenne : {:.2f}\nCrédits : {} / {}\nMention : {}",
                 uin::arrondir(etudiant.moyenne()), etudiant.creditsObtenus(),
                 etudiant.creditsInscrits(), etudiant.mention());
    std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue->code(),
                 meilleur.note);
  }

  std::println("{:-<72}", "");
  afficherSignataire("Visa du responsable :", responsable);
  afficherSignataire("Établi par :", agent);
}

void afficherClassement(const uin::Promotion &promotion,
                        const uin::Enseignant &responsable) {
  std::println("\n{:=<64}", "");
  std::println("Classement — {} ({} étudiant(s))", promotion.nom(),
               promotion.effectif());
  std::println("Responsable : {} ({})", responsable.nomComplet(),
               responsable.grade());
  std::println("{:=<64}", "");

  for (const auto &[rang, etudiant] : promotion.classement()) {
    std::println("{:>3}. {:<32} {:>6.2f} {:<12}", rang, etudiant->nomComplet(),
                 uin::arrondir(etudiant->moyenne()), etudiant->mention());
  }
}

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  try {
    std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());

    uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

    // 1. Responsable pédagogique et agent de scolarité
    std::println("\nResponsable pédagogique");
    uin::EtatCivil etatCivilResponsable = saisirEtatCivil();
    const uin::Grade grade = saisirGrade();
    const uin::Enseignant responsable{std::move(etatCivilResponsable), grade,
                                      uin::lireTexteNonVide(" Spécialité : ")};

    std::println("\nAgent de scolarité");
    const uin::Administratif agent{saisirEtatCivil(), "Scolarité",
                                   uin::lireTexteNonVide(" Fonction : ")};

    // 2. Programme du semestre : UE partagées
    uin::Semestre semestre{
        uin::lireTexteNonVide("\nSemestre (ex. B2 Informatique — S3) : ")};
    const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
    for (int i{1}; i <= nbUE; ++i) {
      try {
        semestre.ajouterUE(saisirUE(i));
      } catch (const uin::ConflitDonnees &e) {
        std::println(stderr, " {} — UE ignorée", e.what());
      }
    }

    std::println("\nProgramme — {} ({} crédits)", semestre.libelle(),
                 semestre.totalCredits());
    for (const auto &ue : semestre.ues()) {
      std::println(" {:<8} {:<30} {:>2} cr. {}", ue->code(), ue->intitule(),
                   ue->credits(), ue->evaluation().description());
    }

    // 3. Générateur de matricules
    const int annee =
        uin::lireEntier("Année d'inscription (2000 à 2100) : ", 2000, 2100);
    uin::Matricule::Generateur generateur{annee};

    // 4. Étudiants : identité, puis note finale de chaque UE partagée
    const int nbEtudiants =
        uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);

    for (int i{1}; i <= nbEtudiants; ++i) {
      std::println("\nÉtudiant {}", i);

      uin::Etudiant etudiant{{
          .matricule = saisirMatricule(generateur),
          .nom = uin::lireTexteNonVide(" Nom : "),
          .prenom = uin::lireTexteNonVide(" Prénom : "),
      }};

      for (const auto &ue : semestre.ues()) {
        etudiant.enregistrerResultat(ue, saisirNoteFinale(*ue));
      }

      try {
        promotion.inscrire(std::move(etudiant));
      } catch (const uin::ConflitDonnees &e) {
        std::println(stderr, " {} — étudiant ignoré", e.what());
      }
    }

    // 5. Relevés, classement, puis annuaire
    for (const uin::Etudiant &e : promotion.etudiants()) {
      afficherReleve(e, responsable, agent);
    }
    afficherClassement(promotion, responsable);

    std::vector<const uin::Personne *> annuaire{&responsable, &agent};
    for (const uin::Etudiant &e : promotion.etudiants()) {
      annuaire.push_back(&e);
    }
    afficherAnnuaire(annuaire);

  } catch (const uin::SaisieInterrompue &e) {
    std::println(stderr, "\n{}", e.what());
    return 2;
  } catch (const uin::ErreurUIN &e) {
    std::println(stderr, "Erreur : {}", e.what());
    return EXIT_FAILURE;
  } catch (const std::exception &e) {
    std::println(stderr, "Erreur inattendue : {}", e.what());
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}