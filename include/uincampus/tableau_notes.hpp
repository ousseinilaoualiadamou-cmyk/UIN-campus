#pragma once
#include <algorithm>
#include <cstddef>
#include <utility>

class TableauNotes {
public:
  explicit TableauNotes(std::size_t taille)
      : taille_{taille}, donnees_{new double[taille]{}} {}

  ~TableauNotes() { delete[] donnees_; }

  TableauNotes(const TableauNotes &autre)
      : taille_{autre.taille_}, donnees_{new double[autre.taille_]} {
    std::copy(autre.donnees_, autre.donnees_ + taille_, donnees_);
  }

  TableauNotes(TableauNotes &&autre) noexcept
      : taille_{std::exchange(autre.taille_, 0)},
        donnees_{std::exchange(autre.donnees_, nullptr)} {}

  friend void swap(TableauNotes &x, TableauNotes &y) noexcept {
    std::swap(x.taille_, y.taille_);
    std::swap(x.donnees_, y.donnees_);
  }

  // Opérateur unique : copie ou déplacement selon l'argument
  TableauNotes &operator=(TableauNotes autre) noexcept {
    swap(*this, autre);
    return *this;
  }

  std::size_t taille() const noexcept { return taille_; }
  double &operator[](std::size_t i) noexcept { return donnees_[i]; }
  const double &operator[](std::size_t i) const noexcept { return donnees_[i]; }

private:
  std::size_t taille_;
  double *donnees_;
};
