## Introduction
Le programme est une simulation de boite de petri dans laquelle il est possible d'ajouter des bactéries de types différent dont :
1. Bactérie simple 
2. Bactéries à comportement de groupe 
3. Bactéries à grapin
4. Bactéries lachant du poisons

Les bactéries sont dotées de paramètres particuliers tels que la vitesse pour les bactéries simple par exemple, ces paramètres peuvent muter au cours du temps.
Les bactéries survivent dans l'assiette grâce à des sources de nutriments (de Type A et B) qui sont générées aléatoirement, s'il elle n'ont plus de vie elles meurent et disparaissent donc de l'assiette, elles peuvent se cloner si elles possèdes une quantité d'énergie nécessaire. La température permet de contrôler le développement des nutriments (température idéale pour laquelle un nutriment se développe).
Il est également possible de contrôler la température et la perception du gradient dans l'assiette. 

Finallement en bas de l'écran se trouve différents graphiques qui permette de voir les stats des bactéries (combiens de bactéries du type SimpleBacterium par exemple ) ou encore de voir comment la vitesse évolue au cours du temps.

## Compilation et execution
* en ligne de commande :
    - dans le dossier build: cmake ../src
    - make nom_cible pour la génération de la cible

* QT creator : 
1. Lancer QT
2. Ouvrir un projet
3. Aller dans le dossier du projet /partie5/src
4. Sélectionner CMakeLists.txt
5. Sélectionner uniquement build et mettre le chemin de compilation souhaité
6. Presser sur compile ou sur la flèche verte pour compiler et executer

## Fichier de configuration
Pour la partie 5, on trouve le fichier de configuration sous /partie5/res/app.json. 
Le fichier est au format JSON et il est possible de le modifier afin d'influencer la simulation.
Il contient les paramètres suivants : 
- Taille de la fenêtre
- Titre de la fenêtre
- Données de bases de chaques type de bactéries comme par exemple la couleur la consomation d'énergie, ...
- Température par défaut, minimale et maximale
- etc

Il y a des paramètres en plus dus au fonctionnalités ajoutées:
- Un nutriment poison a été ajouté, il est nommée "Poison" dans le json et les différents paramètres qui le composent sont : croissance (vitesse, température maximal, température minimale), facteur nutritif, facteur poison, quantité minimale et maximale, facteur de resistance ainsi que la texture ( qui est ne fait une image modifiée des autres nutriments)
- Bactérie poison, nomées "poison bacterium" dans le fichier. Les paramètres sont : couleur, différents éléments sur l'énergie (division, etc), rayon, poison ( release energy = énergie à laquelle la bactérie lache du poison, min et max énergie sont les valeurs min et max, respectivement de la quantité qu'a le poison)

## Cibles et tests
Il y a différentes cibles dans le projet : 
- Application : Application principale/ finale ou on peut tester le comportement des bactéries sous diverses conditions
- GripTest -> test du grapin
- autres test
## Commandes et contrôles
Les commandes et contrôles sont indiqués à gauche sur la fenêtre principale 
## Modification de la conception
Le code du projet suis l'énoncé, il n'y a pas de modification particulière mis à part les ajouts.
##EXTENSIONS
Deux extensions ont été ajoutées : 
- Ajout de bactéries poison qui lachent du poison dés qu'elles atteignent une certaine quantité nécessaire (qui peut être changée dans le fichier de configuration). La quantité de poison libérée est tirée aléatoirement entre le min et le max spécifiés dans le json. Le poison libéré empoisonne la plupart des autres bactéries (sauf les  Poison Bacterium qui ont juste une resistance à la consommation)
- Ajout d'obstacles, les bactéries peuvent encore évaluer le gradient de l'autre côté de l'obstacle.
##Conditions de stabilité
Voici une petite études des conditions de stabilité à ajouter au fichier read.me

    Concernant les conditions de stabilités. Elles on été étutudiée selon les valeurs du fichier json
    qui ont été données par l'enseignant, excepté pour les bactérie empoisonneuse. 
    Voir le fichier json pour de plus amples informations.

Pour l'étude on a quatre intervalles de températures selon ce même fichier


                ->30°C et <-80°C     [30°C; 50°C[        [50°C; 60°C[        [60°C; 80°C[

    A:          ne grandit pas         grandit             grandit             grandit
    B:          ne grandit pas      ne grandit pas         grandit             grandit
    Poison:     ne grandit pas      ne grandit pas         grandit          ne grandit pas


Les conditions de stabilité pour une assiette de petri n'ayant qu'un seul type de bactérie.



- Bactéries simples:


    ->30°C et <-80°C 

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend vers zéro.

    [30°C; 50°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend à augmenter.

    [50°C; 60°C[

        Le point de stabilité est lorsque le nb de bactérie est de 11.
        
    [60°C; 80°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend à augmenter.



- Bactéries à Grapin:

    ->30°C et <-80°C 

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend vers zéro.

    [30°C; 50°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend à augmenter.

    [50°C; 60°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend vers zéro.
        
    [60°C; 80°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend à augmenter.



- Bactéries à comportement de groupe:

    ->30°C et <-80°C 

        Il n'existe pas de situation de stabilité. Il existe une stabilité avec une bactérie, 
        mais elle tend à disparaitre. Le nombre de bactérie tend vers zéro.

    [30°C; 50°C[

        Le point de stabilité est lorsque le nb de bactérie est de 30.

    [50°C; 60°C[

        Le point de stabilité est lorsque le nb de bactérie est de 7.
        
    [60°C; 80°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend à augmenter.

- Bactéries à poisonous:

        Pour toutes température le nombre de bactéries tend à disparaitre.



- Les conditions de stabilité pour une assiette de petri ayant tout les types de bactéries.

    ->30°C et <-80°C

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend vers zéro.

    [30°C; 50°C[

        Il n'existe pas de situation de stabilité. Le nombre de bactérie tend à augmenter.

    [50°C; 60°C[

        Les conditions d'équilibre dépendent des conditions de départ.
        =>on remarque que si les swarm bacteria sont dans le même coin que les poisons bacteria.
        
    [60°C; 80°C[

        Tout tend à disparaitre.
