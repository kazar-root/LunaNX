// LunaNX — client Amazon Luna non officiel pour Nintendo Switch.
// Copyright (C) 2026 KazaR-RooT — licence GPL-3.0 (voir LICENSE).
//
// Raccourcis du menu HOME : une icône par jeu, qui démarre LunaNX directement sur
// ce jeu, et une icône pour LunaNX lui-même. Idée proposée par sdiraimondo.
#pragma once

#include "luna/luna_models.hpp"

#include <optional>
#include <string>

namespace lunanx::shortcuts
{

// La clé d'un jeu pour son raccourci (son ASIN, à défaut son identifiant), vide
// si ce jeu ne peut pas en avoir.
std::string GameKey(const luna::Game& game);

// Lit les arguments de lancement : le chemin du .nro (que les raccourcis
// démarrent) et le jeu demandé par un raccourci (« -g <clé> »).
void ReadLaunchArguments(int argc, char** argv);
// Le jeu demandé au lancement, une seule fois : vide ensuite.
std::string TakeRequestedGame();

// Crée le raccourci d'un jeu, avec sa jaquette pour icône. Renvoie le message
// d'erreur à afficher, vide si le raccourci est créé. Long : hors du fil de l'interface.
std::string CreateGameShortcut(const luna::Game& game);
// Crée le raccourci de LunaNX lui-même, même retour.
std::string CreateLauncherShortcut();

// Le jeu enregistré à la création de son raccourci, pour le lancer même s'il
// n'est pas dans le catalogue affiché.
std::optional<luna::Game> SavedGame(const std::string& key);

} // namespace lunanx::shortcuts
