// main.cpp — TP9 UIN-Campus (C++23)
#include <cstdlib> // EXIT_SUCCESS, EXIT_FAILURE
#include <format>  // std::format
#include <print>   // std::println
#include <stdexcept>
#include <string>
#include <utility> // std::move
#include <vector>

#include "uincampus/calculs.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/version.hpp"

using uin::UE;

// À ADAPTER : constructeur réel de UE (voir la commande grep plus bas)
UE saisirUE(int numero) {
  std::println("\nUE {}", numero);
  std::string code = uin::lireTexteNonVide(" Code : ");
  std::string intitule = uin::lireTexteNonVide(" Intitulé : ");
  const int credits = uin::lireEntier(" Crédits : ", 1, 30);
  return UE{code, intitule, credits};
}

// À ADAPTER : version simplifiée, à remplacer par ton relevé complet
void afficherReleve(const uin::Etudiant &e) {
  std::println("{} — moyenne {:.2f} — {}", e.nomComplet(),
               uin::arrondir(e.moyenne()), uin::libelle(e.mention()));
}

void afficherClassement(const uin::Promotion &promotion) {
  std::println("\n{:=<64}", "");
  std::println("Classement — {} ({} étudiant(s))", promotion.nom(),
               promotion.effectif());
  std::println("{:=<64}", "");

  int rang{1};
  for (const uin::Etudiant *e : promotion.classement()) {
    std::println("{:>3}. {:<32} {:>6.2f} {}", rang, e->nomComplet(),
                 uin::arrondir(e->moyenne()), uin::libelle(e->mention()));
    ++rang;
  }
}

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  try {
    std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());

    uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

    // 1. Les UE du semestre, saisies une seule fois
    const int nbUE =
        uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
    std::vector<UE> ues;
    ues.reserve(static_cast<std::size_t>(nbUE));
    for (int i{1}; i <= nbUE; ++i) {
      ues.push_back(saisirUE(i));
    }

    // 2. Les étudiants et leurs notes
    const int nbEtudiants =
        uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);

    for (int i{1}; i <= nbEtudiants; ++i) {
      std::println("\nÉtudiant {}", i);

      uin::Etudiant etudiant{{
          .matricule = uin::lireTexteNonVide(" Matricule : "),
          .nom = uin::lireTexteNonVide(" Nom : "),
          .prenom = uin::lireTexteNonVide(" Prénom : "),
      }};

      for (const UE &ue : ues) {
        const double note =
            uin::lireNote(std::format("\nNote en {} : ", ue.code()));
        etudiant.enregistrerResultat(ue, uin::Note{note});
      }

      try {
        promotion.inscrire(std::move(etudiant));
      } catch (const std::invalid_argument &e) {
        std::println(stderr, "  {} — étudiant ignoré", e.what());
      }
    }

    // 3. Relevés individuels et classement
    for (const uin::Etudiant &e : promotion.etudiants()) {
      afficherReleve(e);
    }
    afficherClassement(promotion);

  } catch (const std::exception &e) {
    std::println(stderr, "Erreur : {}", e.what());
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}