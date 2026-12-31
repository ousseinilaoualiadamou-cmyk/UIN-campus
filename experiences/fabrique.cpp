#include "uincampus/evaluation.hpp"
#include <print>
#include <stdexcept>

int main()
{
    uin::ParametresEvaluation p{.type = uin::TypeEvaluation::ControleContinuEtExamen,
                                .poidsControleContinu = 0.4};
    auto mode = uin::creerModeEvaluation(p);
    std::println("{}", mode->description());   // Contrôle continu 40 % + examen 60 %
    std::println("aller-retour : {}", mode->parametres().poidsControleContinu);

    try {
        uin::creerModeEvaluation({.type = uin::TypeEvaluation::ControleContinuEtExamen,
                                  .poidsControleContinu = 1.5});
    } catch (const std::invalid_argument& e) {
        std::println("refusé : {}", e.what());
    }
}
