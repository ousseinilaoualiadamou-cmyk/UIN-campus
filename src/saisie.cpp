#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"

#include <iostream>
#include <print>
#include <string>

namespace uin {

std::string lireTexte(std::string_view invite) {
  std::print("{}", invite);
  std::string valeur;
  std::getline(std::cin, valeur);
  return valeur;
}

int lireEntier(std::string_view invite, int min, int max) {
  while (true) {
    std::print("{}", invite);
    int valeur{};
    if (std::cin >> valeur && valeur >= min && valeur <= max) {
      std::string reste;
      std::getline(std::cin, reste);
      return valeur;
    }
    std::cin.clear();
    std::string reste;
    std::getline(std::cin, reste);
    std::println("Valeur invalide, entre {} et {}.", min, max);
  }
}

double lireNote(std::string_view invite) {
  while (true) {
    std::print("{}", invite);
    double valeur{};
    if (std::cin >> valeur && estNoteValide(valeur)) {
      std::string reste;
      std::getline(std::cin, reste);
      return valeur;
    }
    std::cin.clear();
    std::string reste;
    std::getline(std::cin, reste);
    std::println("Note invalide, entre {} et {}.", noteMin, noteMax);
  }
}

} // namespace uin