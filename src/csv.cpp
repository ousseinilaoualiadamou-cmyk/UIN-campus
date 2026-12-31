#include "uincampus/csv.hpp"
#include "uincampus/erreurs.hpp"
#include <algorithm>
#include <expected>
#include <format>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

namespace uin {

namespace fs = std::filesystem;

namespace {

constexpr std::string_view bom = "\xEF\xBB\xBF";
constexpr std::string_view enTete = "matricule;nom;ue;note";

/// Protège un champ : guillemets si nécessaire, guillemets doublés à
/// l'intérieur.
std::string champCsv(std::string_view texte) {
  if (texte.find_first_of(";\"\r\n") == std::string_view::npos) {
    return std::string{texte};
  }
  std::string resultat{"\""};
  for (char c : texte) {
    if (c == '"') {
      resultat += '"';
    }
    resultat += c;
  }
  resultat += '"';
  return resultat;
}

/// Formate un réel avec deux décimales et une virgule décimale.
std::string reelCsv(double valeur) {
  std::string texte = std::format("{:.2f}", valeur);
  std::ranges::replace(texte, '.', ',');
  return texte;
}

/// Découpe une ligne en champs, en respectant les guillemets.
std::expected<std::vector<std::string>, std::string>
decouperCsv(std::string_view ligne) {
  std::vector<std::string> champs;
  std::string courant;
  bool entreGuillemets{false};

  for (std::size_t i{0}; i < ligne.size(); ++i) {
    const char c = ligne[i];
    if (entreGuillemets) {
      if (c == '"') {
        if (i + 1 < ligne.size() && ligne[i + 1] == '"') {
          courant += '"'; // guillemet doublé : guillemet littéral
          ++i;
        } else {
          entreGuillemets = false;
        }
      } else {
        courant += c;
      }
    } else if (c == '"') {
      entreGuillemets = true;
    } else if (c == ';') {
      champs.push_back(std::move(courant));
      courant.clear();
    } else {
      courant += c;
    }
  }

  if (entreGuillemets) {
    return std::unexpected("guillemet non fermé");
  }
  champs.push_back(std::move(courant));
  return champs;
}

/// Analyse une ligne de données : 4 champs, note lisible dans [0 ; 20].
std::expected<NoteCsv, std::string> analyserLigne(std::string_view ligne) {
  const auto champs = decouperCsv(ligne);
  if (!champs) {
    return std::unexpected(champs.error());
  }
  if (champs->size() != 4) {
    return std::unexpected(
        std::format("4 champs attendus, {} trouvés", champs->size()));
  }

  std::string texteNote = (*champs)[3];
  std::ranges::replace(texteNote, ',', '.');
  std::istringstream flux{texteNote};
  double note{};
  char reste{};
  if (!(flux >> note) || (flux >> reste)) {
    return std::unexpected(std::format("note illisible « {} »", (*champs)[3]));
  }
  if (note < 0.0 || note > 20.0) {
    return std::unexpected(std::format("note hors barème {}", note));
  }

  return NoteCsv{(*champs)[0], (*champs)[1], (*champs)[2], note};
}

} // namespace

void ecrireCsv(const fs::path &chemin, const std::vector<NoteCsv> &notes) {
  std::string contenu{bom};
  contenu += enTete;
  contenu += '\n';
  for (const NoteCsv &n : notes) {
    contenu +=
        std::format("{};{};{};{}\n", champCsv(n.matricule), champCsv(n.nom),
                    champCsv(n.codeUE), reelCsv(n.note));
  }

  fs::path temporaire = chemin;
  temporaire += ".tmp";
  {
    std::ofstream flux{temporaire, std::ios::binary};
    if (!flux) {
      throw ErreurFichier{
          std::format("Impossible de créer {}", temporaire.string())};
    }
    flux << contenu;
    flux.close();
    if (!flux) {
      throw ErreurFichier{
          std::format("Échec de l'écriture de {}", temporaire.string())};
    }
  }

  std::error_code ec;
  fs::rename(temporaire, chemin, ec);
  if (ec) {
    fs::remove(temporaire, ec);
    throw ErreurFichier{
        std::format("Impossible de remplacer {}", chemin.string())};
  }
}

ResultatLecture lireCsv(const fs::path &chemin) {
  std::ifstream flux{chemin, std::ios::binary};
  if (!flux) {
    throw ErreurFichier{std::format("Impossible d'ouvrir {}", chemin.string())};
  }

  ResultatLecture resultat;
  std::string ligne;
  std::size_t numero{0};

  while (std::getline(flux, ligne)) {
    ++numero;
    if (!ligne.empty() && ligne.back() == '\r') {
      ligne.pop_back(); // fin de ligne Windows
    }

    if (numero == 1) {
      if (ligne.starts_with(bom)) {
        ligne.erase(0, bom.size());
      }
      if (ligne != enTete) {
        throw FormatInvalide{
            std::format("{} : en-tête CSV inattendu", chemin.string())};
      }
      continue;
    }

    if (ligne.empty()) {
      continue;
    }

    if (auto note = analyserLigne(ligne)) {
      resultat.notes.push_back(std::move(*note));
    } else {
      resultat.erreurs.push_back(
          std::format("ligne {} : {}", numero, note.error()));
    }
  }
  return resultat;
}

} // namespace uin
