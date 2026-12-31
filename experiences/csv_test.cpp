// experiences/csv_test.cpp — TP20 : écriture et relecture CSV
#include "uincampus/csv.hpp"
#include "uincampus/erreurs.hpp"
#include <filesystem>
#include <fstream>
#include <print>
#include <vector>

int main()
{
    const std::filesystem::path chemin = std::filesystem::temp_directory_path() / "notes_inf201.csv";

    uin::ecrireCsv(chemin, {
        {"UIN-2026-001", "Aïssata Moussa", "INF201", 14.5},
        {"UIN-2026-002", "Issa \"le major\" Hama", "INF201", 17.0},
        {"UIN-2026-003", "Mariama Issoufou", "INF201", 9.75},
    });

    {
        // Trois lignes invalides ajoutées à la main
        std::ofstream ajout{chemin, std::ios::app | std::ios::binary};
        ajout << "UIN-2026-004;Hawa Souley;INF201;abc\n"
              << "UIN-2026-005;\"Abdou;INF201;12\n"
              << "UIN-2026-006;Ibrahim Garba;INF201\n";
    }

    const uin::ResultatLecture resultat = uin::lireCsv(chemin);

    std::println("{} note(s) valide(s) :", resultat.notes.size());
    for (const auto& n : resultat.notes) {
        std::println(" {} {:<24} {:>6.2f}", n.matricule, n.nom, n.note);
    }

    std::println("{} erreur(s) :", resultat.erreurs.size());
    for (const auto& e : resultat.erreurs) {
        std::println(" {}", e);
    }
}
