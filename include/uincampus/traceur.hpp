#pragma once
#include <print>
#include <string>
#include <utility>

class Traceur {
public:
  explicit Traceur(std::string nom) : nom_{std::move(nom)} {
    std::println("+{}", nom_);
  }

  Traceur(const Traceur &autre) : nom_{autre.nom_} {
    std::println(" = copie : {}", nom_);
  }

  Traceur(Traceur &&autre) noexcept : nom_{std::move(autre.nom_)} {
    autre.nom_ = "(déplacé)";
    std::println(" ~ déplacement : {}", nom_);
  }

  ~Traceur() { std::println("-{}", nom_); }

private:
  std::string nom_;
};