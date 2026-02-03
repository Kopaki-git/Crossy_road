# Développement d'une application de jeu Crossy Road

## Description

Ce dépôt contient le projet de jeu "Crossy Road" développé en langage C dans le cadre d'un projet pédagogique. Le jeu propose deux interfaces : une version textuelle pour le terminal et une version graphique utilisant la librairie SDL2. Le projet inclut également un module d'intelligence artificielle permettant de laisser l'IA jouer au jeu.

## Auteurs

Simon Cadenne, Nolan Provost, Clément Persianni, Dorian Geneste

## Fonctionnalités

- Version textuelle (terminal) avec contrôle clavier.
- Version graphique basée sur SDL2 (affichage des textures, gestion des événements).
- Module d'IA pour jouer automatiquement et enregistrer les scores.
- Tests unitaires simples pour les composants critiques (map, hitbox).

## Prérequis

- Compilateur C (gcc ou clang)
- `make`
- Pour la version graphique (SDL2) : `libsdl2-dev`, `libsdl2-image-dev`, `libsdl2-ttf-dev`
- Pour la version terminal : `libncurses5-dev` ou équivalent

Exemple (Debian/Ubuntu) :

```bash
sudo apt update
sudo apt install build-essential clang make libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libncurses5-dev
```

## Compilation

Depuis la racine du projet, lancez :

```bash
make
```

Cibles utiles générées par le `Makefile` :

- `sdl_display` : binaire de la version graphique (liaison SDL2).
- `terminal_display` : version principale pour le terminal (ncurses).
- `terminal_display_bis` : variante textuelle alternative.
- `test_map`, `test_hitbox` : exécutables de test.

Vous pouvez lancer la version graphique après compilation :

```bash
make run_sdl
# ou directement
./sdl_display
```

Ou la version terminal :

```bash
make run_terminal
# ou
./terminal_display
```

Et lancer les tests :

```bash
make test
```

## Structure du dépôt

- `modules/` : code source principal organisé par fonctionnalités (display, components, ai, tools, etc.).
- `images/` : ressources graphiques (textures, sprites).
- `settings/` : configuration et paramètres du jeu.
- `tests/` : tests unitaires.
- `sdl_display`, `display/`, `modules/sdl/` : code lié à l'affichage SDL.

## Configuration

Les paramètres du jeu (tailles, vitesse, chemins de fichiers) se trouvent dans `settings/settings.h` et peuvent être ajustés puis recompilés.

## Exécution & utilisation

- Contrôles (terminal / SDL) : utilisez les touches fléchées pour déplacer le joueur. Les détails d'input sont définis dans `modules/controls`.
- Scores : les scores sont stockés dans `highscore.txt` et `ai_scores.txt` selon la source (joueur / IA).

## Développement et contribution

- Respectez la structure existante : ajoutez les nouveaux modules sous `modules/`.
- Ajoutez des tests pour toute nouvelle fonctionnalité critique et mettez à jour le `Makefile` si nécessaire.
- Proposez des pull requests avec une description claire des changements.

