# Player

Lecteur d'images décodées par mpeg2dec fichiers .pgm en YUV 4:2:0 avec conversion YUV -> RGB, cadencement, et désentrelacement (bob ou adaptatif).

## Compilation

```
make
```

## Utilisation

Décoder une vidéo avec mpeg2dec patché (voir ../mpeg2dec.patch) :

```
mkdir pendulum && cd pendulum
mpeg2dec ../../videos/elementary/pendulum.m2v -o pgm 2> log.txt
cd ..
```

Lancer le player sur le dossier :

```
./player pendulum
```

Le player lit la cadence et les flags de chaque image dans log.txt
(25 images/s par défaut s'il n'y a pas de log).

## Options

--ppm: écrit les images dans out_ppm/ au lieu de les afficher
--framerate <ips>: force la cadence
--relative_wait: attente relative au lieu de l'horloge absolue
--progressive / --interlaced:  force progressive_frame à 1 / 0
--tff / --bff: force top_field_first à 1 / 0
--rff / --no_rff: force repeat_first_field à 1 / 0
--adaptive: désentrelaceur adaptatif au lieu du bob
--threshold <int>: seuil immobile / en mouvement (0 10)
--block <n>: taille des zones en pixels (défaut 16)
--debug: colore en rouge les zones détectées en mouvement

Appuyer sur une touche pour quitter.
