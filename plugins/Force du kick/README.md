# Force du kick

Plugin insert stéréo de ducking synchronisé au tempo pour **Akai Force**, par **Adrichou**.

## Fonctionnalités

- Moteur de gain piloté par la position PPQ du transport
- Enveloppe Pumper DSP : Attack, Hold, Release, Depth, accessibles par contrôles standard
- Lissage anti-craquement : gain final de 8 ms, attack minimal de 5 ms, release minimal de 20 ms et transitions douces au transport
- Presets cohérents avec l’écran : en mode Tempo, Attack/Release affichent la division et la valeur normalisée entre parenthèses
- Les contrôles se rafraîchissent automatiquement lors du chargement d’un preset
- Attack et Release en millisecondes ou en divisions de note
- Division de période et offset de grille
- Presets Pump, Duck, Deep et Manual ms
- Builds standalone ARM32 et ARM64

Les effets Force ne reçoivent pas de MIDI. Ce plugin utilise le tempo/PPQ du projet comme référence rythmique ; il n’a pas d’entrée sidechain audio.

## Fichiers

- `plugin.json` : manifeste, UID `Ag3E`, mappings des knobs
- `src/ForceDuKick.cpp` : paramètres, presets et DSP
- `ui.json` : base de la page MAIN
- `skins/` : interface standard MAIN générée par le SDK et mapping Force 8by1
- `build/` : sortie de build ignorée par Git

## Build

Avec le [MPC Plugin SDK](https://github.com/inmusic-software/mpc-plugin-builder-sdk) cloné :

```bash
SDK=/chemin/vers/mpc-plugin-builder-sdk
python3 "$SDK/tools/build.py" "plugins/Force du kick"
```

## Test simulateur

```bash
"$SDK/.sdk-tools/host_sim" "plugins/Force du kick/build/native/force-du-kick.so" test --playing --seconds 2 --wav "plugins/Force du kick/build/test.wav"
```

Résultat local : build ARM32/ARM64 valide, 20 tests host réussis, rendu de ducking vérifié avec Depth 0 et Depth 24. Le lissage réduit aussi les sauts de gain lors des changements de paramètres. `host_sim dump/state` confirme que Attack/Release restent des valeurs continues et que les presets restaurent leurs valeurs.

## Installation

Copier `build/Adrichou - VST - Force du kick/` dans `VST2 Plugins` sur une clé USB ou carte SD. Sur Force 3.11.0, activer **Enable Enhancements** et **External Plugin Support** dans **Preferences → Enhancements (Beta)**.

L’interface standard **MAIN** est utilisée pour compatibilité Force ; le widget Envelope avancé n’est pas inclus dans cette version.
