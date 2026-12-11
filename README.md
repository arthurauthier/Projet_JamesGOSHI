# JAMESgoshi

JAMESgoshi est un jeu de soin de créature inspiré des jeux de type Tamagotchi. la créature commence comme bébé et évolue en adulte selon la manière dont tu t’occupes de lui.

## Compilation et lancement du jeu

```bash
cmake -B build
cmake --build build -j4
./build/Cesichi
```

## Pour compiler et lancer les tests :

```bash
cmake -B build
cmake --build build --target Tests
./build/Tests
```

## Règles du jeu


La créature a trois besoins affichés sous forme de jauges. Chaque jauge va de 0 à 100, diminue avec le temps et peut être remontée avec une action :

- **Faim** : baisse de 2 points par seconde de jeu. Le bouton **Nourrir** ajoute 30 points.
- **Propreté** : baisse de 1 point par seconde de jeu. Le bouton **Nettoyer** ajoute 40 points.
- **Humeur** : baisse de 1,5 point par seconde de jeu. Jouer ajoute 30 points en cas de victoire ou 10 points en cas de défaite.

Les valeurs sont plafonnées entre 0 et 100. Les besoins ne diminuent pas pendant un mini-jeu ni en mode démo.

### États de la créature

- À 90 ou plus, la créature est nourri, propre ou heureux, selon la jauge concernée.
- À 25 ou moins, il a faim, est sale ou est triste.
- Il est en forme si aucune jauge n’est à 25 ou moins et si la moyenne des trois besoins atteint au moins 75.
- Dès qu’une jauge atteint 0, il est malade.
- Si les trois jauges atteignent 0, il est mourant. Une dernière chance de 3 secondes réelles permet de remonter au moins un besoin. Sinon, la partie se termine. Appuie sur **R** pour recommencer.

## Mini-jeux

Le bouton **Jouer** ouvre le choix des mini-jeux. Les résultats du Chifoumi et du Morpion font varier l’humeur. Une égalité ne termine pas le jeu.

### Chifoumi

Choisis pierre, feuille ou ciseaux contre l’ordinateur : la pierre bat les ciseaux, les ciseaux battent la feuille et la feuille bat la pierre. Si les deux choix sont identiques, rejoue. Une victoire rapporte 30 points d’humeur ; une défaite en rapporte 10.

### Morpion

Tu joues les croix sur une grille de 3 × 3, contre les ronds de l’ordinateur. Aligne trois croix en ligne, en colonne ou en diagonale pour gagner. L’ordinateur essaie de gagner, de bloquer une victoire immédiate, puis de prendre le centre si possible ; sinon, il joue une case libre au hasard. En cas d’égalité, la grille recommence après une courte pause. Une victoire ou une défaite modifie l’humeur comme au Chifoumi.

### Doom

Doom est disponible uniquement lorsque la créature est devenu un adulte défavorable. Ce mini-jeu ne modifie pas ses besoins. Il se joue dans la fenêtre SFML :

- **Flèches** : se déplacer et tourner
- **Ctrl** ou clic gauche : tirer
- **Espace** : utiliser
- **Échap** : naviguer dans les menus de Doom
- **Ctrl + Retour arrière** : revenir à JAMESgoshi

## Évolution de la créature

Après **120 secondes de jeu**, le bébé évolue une seule fois en adulte. La qualité de l’évolution est déterminée par la moyenne des trois besoins au moment de l’évolution :

```text
(faim + propreté + humeur) / 3
```

- **Moyenne de 70 ou plus** : forme adulte favorable.
- **Moyenne de 40 à moins de 70** : forme adulte neutre.
- **Moyenne inférieure à 40** : forme adulte défavorable.

Une moyenne exactement égale à 70 donne une forme favorable ; une moyenne de 40 donne une forme neutre. Les adultes n’évoluent pas une seconde fois.

La forme adulte affecte la vitesse de baisse des besoins :

- **Favorable** : les besoins diminuent dix fois plus lentement qu’au stade bébé.
- **Neutre** : ils diminuent à la vitesse normale.
- **Défavorable** : ils diminuent 1,5 fois plus vite.

Il est donc utile de maintenir les trois jauges hautes à l’approche des 120 secondes : c’est leur moyenne à cet instant qui compte.
    