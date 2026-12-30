# Force du kick

Prototype d’effet de ducking pour **Akai Force 3.11.0**, par **Adrichou**.

## Statut

Cette première version du dépôt contient uniquement la direction artistique et les maquettes des enveloppes. Le DSP et le plugin Akai SDK seront implémentés après validation des visuels.

## Choix de conception

- **Fabricant :** Adrichou
- **Plugin :** Force du kick
- **Cible :** Akai Force, MPC OS 3.11.0
- **Mode :** ducking synchronisé au tempo et à la grille du projet
- **Inspirations :** Kickstarter 2 pour la simplicité, Duck pour un pompage court et réactif
- **Principe :** le kick sert de référence rythmique ; il ne s’agit pas d’une entrée sidechain audio

## Maquettes

### 01 — Pump simple

Courbe inspirée de Kickstarter 2 : attaque courte, release exponentielle et contrôles limités à l’essentiel.

![Maquette Pump simple](docs/mockups/01-pump-simple.png)

Réglages illustrés : depth -12 dB, attack 5 ms, release 1/4, division 1/4, offset 0 ms, sync activé.

### 02 — Duck court

Courbe inspirée de Duck : pompage plus court pour laisser davantage de place au kick.

![Maquette Duck court](docs/mockups/02-duck-court.png)

Réglages illustrés : depth -9 dB, attack 1 ms, release 1/8, division 1/4, offset 0 ms, sync activé.

### 03 — Courbe libre

Variante optionnelle avec huit points modifiables sur une division tempo.

![Maquette Courbe libre](docs/mockups/03-courbe-libre.png)

Cette variante explore l’édition tactile d’une courbe, sans préjuger de son implémentation dans le SDK.

## Commandes prévues

- **Depth :** profondeur du ducking en dB
- **Attack :** temps d’arrivée dans l’atténuation
- **Release :** temps de retour au gain normal
- **Division :** période synchronisée au projet
- **Offset :** décalage de la référence rythmique
- **Sync :** activation du suivi tempo/PPQ

## Contrainte technique Force

Le [MPC Plugin SDK officiel](https://github.com/inmusic-software/mpc-plugin-builder-sdk) produit des plugins natifs compatibles avec l’interface VST 2.4 pour MPC/Force. Ses effets ne reçoivent pas de MIDI et le host documenté expose deux entrées et deux sorties audio. Le transport fournit le tempo et la position PPQ.

Le mode **sync tempo/grid** est donc la base de ces maquettes. Un vrai sidechain audio depuis une piste kick séparée nécessiterait une validation spécifique du routing sur Force.

Pour installer un plugin natif plus tard : MPC OS 3.10.1 ou supérieur, puis **Preferences → Enhancements (Beta) → Enable Enhancements** et **External Plugin Support**.

## Validation demandée

Merci d’indiquer :

1. la courbe de départ préférée : **Pump simple**, **Duck court** ou **Courbe libre** ;
2. si l’édition libre de la courbe est indispensable ou si deux presets simples suffisent ;
3. si **Attack/Release** doivent rester en ms, en divisions tempo, ou offrir les deux modes.
