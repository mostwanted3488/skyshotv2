# SKYSHOT 2.0 — VST3

Jeu de trickshot au sniper à la première personne, jouable directement dans ton DAW. Par @buyorbealoser.

## Installer (Windows)

1. Ouvre l'onglet **Actions** du dépôt, puis le dernier build vert « Build VST3 (Windows) ».
2. Télécharge l'artefact **SKYSHOT-2.0-VST3-Windows** et décompresse-le.
3. Copie le dossier `SKYSHOT 2.0.vst3` dans `C:\Program Files\Common Files\VST3\`.
4. Dans FL Studio : Options > Manage plugins > Find more plugins, puis ajoute SKYSHOT 2.0 sur une piste d'effet.

## Notes

- L'audio de la piste passe sans modification : le plugin sert juste à jouer.
- Le moteur 3D (three.js) est chargé depuis internet au lancement : il faut être connecté.
- La manette marche directement. Pour le clavier, clique dans la fenêtre du plugin.
- Pseudo, réglages et arme choisie sont gardés dans `%APPDATA%\BUYORBEALOSER\SkyshotV2`.

## Mettre le jeu à jour

Remplace `game/index.html` (et les fichiers d'images / sons si besoin), puis pousse sur `main` : le build se relance tout seul.
