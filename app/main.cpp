#include <cstdlib>
#include <print>
#include <span>
#include <string_view>
#include <vector>

#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/version.hpp"

void afficherAide() {
  std::println("Usage : uincampus [options]");
  std::println(
      "  --version     affiche la version et les informations de construction");
  std::println("  --aide        affiche cette aide");
  std::println("  --interactif  mode interactif");
  std::println("  --seuil <moyenne> <seuil>  teste si admis");
}

int main(int argc, char *argv[]) {
  std::vector<std::string_view> arguments;
  for (int i = 0; i < argc; ++i)
    arguments.emplace_back(argv[i]);

  if (arguments.size() <= 1) {
    afficherAide();
    return EXIT_SUCCESS;
  }

  if (arguments[1] == "--version") {
    std::println("Version {}", uin::version());
    std::println("{}", uin::informationsConstruction());
    return EXIT_SUCCESS;
  }

  if (arguments[1] == "--aide") {
    afficherAide();
    return EXIT_SUCCESS;
  }

  if (arguments[1] == "--interactif") {
    const int seuil = uin::lireEntier("Entrez le seuil de reussite : ", 0, 20);
    const int nb = uin::lireEntier("Combien de notes ? ", 1, 20);

    std::vector<double> notes;
    for (int i = 0; i < nb; ++i) {
      notes.push_back(uin::lireNote("Entrez la note : "));
    }

    double somme = 0;
    for (double n : notes)
      somme += n;
    const double moyenne = somme / static_cast<double>(notes.size());
    std::println("Moyenne : {:.2f}", moyenne);
    std::println("Mention : {}", uin::libelle(uin::mentionPour(moyenne)));

    if (moyenne >= seuil) {
      std::println("Admis");
    } else {
      std::println("Non admis");
    }
    return EXIT_SUCCESS;
  }

  if (arguments[1] == "--seuil") {
    if (arguments.size() < 4) {
      std::println(stderr, "Usage : uincampus --seuil <moyenne> <seuil>");
      return EXIT_FAILURE;
    }
    const double moyenne = std::stod(std::string(arguments[2]));
    const int seuil = std::stoi(std::string(arguments[3]));

    std::println("Mention : {}", uin::libelle(uin::mentionPour(moyenne)));
    if (moyenne >= seuil) {
      std::println("Admis");
    } else {
      std::println("Non admis");
    }
    return EXIT_SUCCESS;
  }

  std::println(stderr, "Option inconnue : {}", arguments[1]);
  afficherAide();
  return EXIT_FAILURE;
}