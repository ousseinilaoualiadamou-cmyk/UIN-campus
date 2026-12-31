#pragma once
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

/// Une ligne de notes, telle qu'elle figure dans le fichier CSV.
struct NoteCsv {
  std::string matricule;
  std::string nom;
  std::string codeUE;
  double note;
};

/// Résultat d'une lecture : lignes valides et erreurs, avec leur numéro de
/// ligne.
struct ResultatLecture {
  std::vector<NoteCsv> notes;
  std::vector<std::string> erreurs;
};

/// Écrit un fichier CSV : BOM UTF-8, séparateur « ; », virgule décimale.
/// Écriture sûre : fichier temporaire, puis remplacement.
/// @throws ErreurFichier si l'écriture échoue
void ecrireCsv(const std::filesystem::path &chemin,
               const std::vector<NoteCsv> &notes);

/// Lit un fichier CSV produit par ecrireCsv (ou saisi à la main).
/// @throws ErreurFichier si le fichier ne peut pas être ouvert
/// @throws FormatInvalide si l'en-tête est inattendu
[[nodiscard]] ResultatLecture lireCsv(const std::filesystem::path &chemin);

} // namespace uin
