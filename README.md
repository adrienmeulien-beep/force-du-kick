# Force du kick

Effet de ducking stéréo pour **Akai Force 3.11.0**, par **Adrichou**.

![Interface MAIN de Force du kick](docs/screenshot-main.png)

Ducking synchronisé au tempo/PPQ, enveloppe Pumper avec Attack/Hold/Release/Depth, modes ms/tempo, presets synchronisés avec l’écran et lissage anti-craquement.

## Statut

- Plugin natif Akai SDK pour Force 3.11.0
- Interface MAIN et rappel des presets testés sur Force
- Builds ARM32/ARM64, tests du host simulateur et CI : réussis

Le plugin est un plugin natif compatible avec l’interface VST 2.4 du [MPC Plugin SDK officiel](https://github.com/inmusic-software/mpc-plugin-builder-sdk), pas un VST3 générique.

## Fonctionnement

- Ducking synchronisé au tempo et à la grille PPQ du projet
- Pas d’entrée sidechain audio et pas de MIDI pour les effets Force
- Enveloppe **Pumper DSP** avec Attack, Hold, Release et Depth, contrôlée par les widgets standard
- Lissage anti-craquement : gain final de 8 ms, attack minimal de 5 ms, release minimal de 20 ms et transitions douces au transport
- Presets cohérents avec l’écran : Attack/Release restent des valeurs continues pour le host et affichent la division avec leur valeur normalisée entre parenthèses
- Les contrôles se rafraîchissent automatiquement lors du chargement d’un preset
- **Time Mode** :
  - `Ms` : Attack et Release en millisecondes
  - `Tempo` : Attack et Release en divisions de note
- Division de la période, offset et gain master
- Presets : **Pump**, **Duck**, **Deep**, **Manual ms**

Le widget PUMPER avancé a été retiré de l’interface car il empêchait l’affichage sur Force. Les maquettes restent des références de conception.

## Maquettes

### 01 — Pump simple

![Maquette Pump simple](docs/mockups/01-pump-simple.png)

### 02 — Duck court

![Maquette Duck court](docs/mockups/02-duck-court.png)

### 03 — Courbe libre initiale

![Maquette Courbe libre](docs/mockups/03-courbe-libre.png)

### 04 — Pumper tactile, référence de conception

![Maquette Pumper tactile](docs/mockups/04-pumper-tactile.png)

## Paramètres

| Paramètre | Fonction |
| --- | --- |
| Gain | Gain master en dB |
| Depth | Profondeur du ducking en dB |
| Attack | Attaque en ms ou division note |
| Hold | Maintien au niveau maximal en ms |
| Release | Retour au gain normal en ms ou division note |
| Division | Période du ducking synchronisée au projet |
| Offset | Décalage de la grille en ms |
| Time Mode | Choix `Ms` ou `Tempo` pour Attack/Release |

## Build et test

Depuis la racine de ce dépôt, avec le SDK Akai cloné ailleurs :

```bash
SDK=/chemin/vers/mpc-plugin-builder-sdk
python3 "$SDK/tools/build.py" "plugins/Force du kick"
"$SDK/.sdk-tools/host_sim" "plugins/Force du kick/build/native/force-du-kick.so" test --playing --seconds 2 --wav "plugins/Force du kick/build/test.wav"
```

Le build produit :

```text
plugins/Force du kick/build/Adrichou - VST - Force du kick/
```

## Installation sur Force

Copier le dossier produit dans `VST2 Plugins` à la racine d’une clé USB ou d’une carte SD, puis sur Force :

1. Utiliser MPC OS 3.10.1 ou supérieur ; la cible de ce projet est 3.11.0.
2. Activer **Preferences → Enhancements (Beta) → Enable Enhancements**.
3. Activer **External Plugin Support**.
4. Rescanner les plugins et charger **Force du kick** comme insert.

L’interface utilise les contrôles standard **MAIN**. Le widget PUMPER avancé n’est pas inclus dans cette version compatible.
