#pragma once

namespace bloom {

// Parte della giornata, per il saluto.
enum class MomentoGiorno { Mattina, Pomeriggio, Sera };

// Mattina dalle 5, pomeriggio dalle 12, sera dalle 18 fino alle 5.
MomentoGiorno momentoDelGiorno(int ora);

// Situazione della giornata, da cui dipende la frase di Bloom.
enum class Giornata { SenzaAbitudini, NessunSegno, QualcheSegno, TuttoSegnato };

// Un segno al minimo vale come gli altri.
Giornata giornata(int abitudiniAttive, int abitudiniSegnate);

} // namespace bloom
