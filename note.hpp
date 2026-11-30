#pragma once
class Note {
public:
explicit Note(double valeur);
double valeur() const { return valeur_; }
bool estValidante() const;
private:
double valeur_;
};