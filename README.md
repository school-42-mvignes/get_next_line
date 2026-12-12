# get_next_line

Une fonction C qui lit un descripteur de fichier **ligne par ligne** : chaque appel renvoie la ligne suivante, quel que soit le nombre d'octets lus à la fois (projet de l'école 42).
Elle fonctionne sur un fichier, sur l'entrée standard, et même sur un flux qui ne s'arrête jamais comme `/dev/random`.

![get_next_line sur /dev/random](assets/dev_random.gif)

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Démonstration : /dev/random](#démonstration--devrandom)
- [Fonctionnement](#fonctionnement)
- [Défauts connus et leur cause](#défauts-connus-et-leur-cause)
- [Structure du projet](#structure-du-projet)

## Fonctionnalités

- `char *get_next_line(int fd)` : renvoie la ligne suivante, `'\n'` compris, ou `NULL` à la fin du fichier et en cas d'erreur.
- La taille de lecture se choisit à la compilation avec `-D BUFFER_SIZE=n` (42 par défaut). Le résultat est le même avec 1, 42 ou 10 000 000.
- La dernière ligne est renvoyée même si elle ne se termine pas par `'\n'`.
- Une seule variable statique, pas de variable globale.
- Bonus : plusieurs descripteurs lus en alternance, chacun gardant sa position.

## Installation

Il n'y a pas de Makefile ni de bibliothèque : on compile les fichiers avec son programme. Seule dépendance, un compilateur C.

```sh
git clone https://github.com/school-42-mvignes/get_next_line.git
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c \
    get_next_line/get_next_line.c get_next_line/get_next_line_utils.c \
    -I get_next_line -o programme
```

Pour la version bonus, on remplace les deux fichiers par `get_next_line_bonus.c` et `get_next_line_utils_bonus.c`, et l'en-tête par `get_next_line_bonus.h`.

| Macro | Défaut | Rôle |
|---|---|---|
| `BUFFER_SIZE` | 42 | nombre d'octets demandés à chaque `read` |
| `MAX_FD` (bonus) | 1024 | nombre de descripteurs suivis en même temps |

## Utilisation

```c
#include "get_next_line.h"

int	main(void)
{
	char	*line;
	int		fd;

	fd = open("poeme.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Avec un fichier de trois lignes dont la deuxième est vide et la dernière sans retour à la ligne :

```
[premiere ligne
][
][troisieme ligne, sans retour a la fin]
```

Chaque ligne renvoyée est allouée : c'est à l'appelant de la libérer.

### Bonus : plusieurs descripteurs

Avec `get_next_line_bonus.c`, on peut alterner les appels entre plusieurs fichiers ouverts. Ici `a.txt` (3 lignes) et `b.txt` (2 lignes), lus une ligne chacun à tour de rôle :

```
fd 3 : A1
fd 4 : B1
fd 3 : A2
fd 4 : B2
fd 3 : A3
```

Un descripteur négatif ou supérieur ou égal à `MAX_FD` renvoie `NULL`.

## Démonstration : /dev/random

Le programme de la vidéo est une simple boucle, comme celle de la section [Utilisation](#utilisation) : il ouvre le fichier reçu en argument et affiche chaque ligne renvoyée par `get_next_line`.

```sh
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
./gnl get_next_line.h     # un fichier texte : il ressort tel quel
./gnl /dev/random         # un flux infini, arrêté avec Ctrl-C au bout de 2 secondes
```

`/dev/random` est un bon test : le flux ne s'arrête jamais, n'a aucune structure, et un `'\n'` y apparaît au hasard. La fonction rend bien la main à chaque `'\n'`, sans attendre une fin de fichier qui n'arrivera pas, et le programme tourne jusqu'à ce qu'on l'interrompe. Ce test a aussi une limite, expliquée [plus bas](#les-octets-nuls-coupent-les-données-binaires).

## Fonctionnement

Le reste de la lecture précédente est gardé dans une chaîne statique, la *stash*. Chaque appel se fait en trois étapes, une fonction par étape :

1. **`ft_read_and_stash`** : tant que la stash ne contient pas de `'\n'`, lire `BUFFER_SIZE` octets et les ajouter à la fin.
2. **`ft_extract_line`** : copier le début de la stash, jusqu'au `'\n'` compris. C'est la ligne renvoyée.
3. **`ft_update_stash`** : garder ce qui suit le `'\n'` pour l'appel suivant, ou libérer la stash s'il ne reste rien.

J'ai d'abord commencé avec une liste chaînée (un maillon par lecture), puis je suis reparti de zéro avec une simple chaîne : les deux premières étapes de l'historique des commits le montrent.

Pour le bonus, la stash devient un tableau `static char *stash[MAX_FD]`, indexé par le descripteur. Le reste du code est identique.

## Défauts connus et leur cause

### Une longue ligne coûte cher avec un petit `BUFFER_SIZE`

À chaque lecture, `ft_strjoin` alloue une nouvelle stash et recopie **toute** l'ancienne, puis `ft_strchr` la reparcourt depuis le début pour chercher le `'\n'`. Pour une ligne de `n` octets, on fait `n / BUFFER_SIZE` lectures, et chacune recopie tout ce qui a déjà été lu : le temps augmente avec le carré de la longueur de la ligne.

Mesure sur une seule ligne de 1 Mo :

| `BUFFER_SIZE` | Temps |
|---|---|
| 42 | 6,35 s |
| 4096 | 0,06 s |

### Les octets nuls coupent les données binaires

Tout le code manipule des chaînes C, terminées par `'\0'`. Si un bloc lu contient un octet nul, `ft_strjoin` s'arrête dessus et le reste du bloc est perdu. Sur un fichier texte, cela n'arrive jamais. Sur `/dev/random`, si : la fonction ne plante pas et continue de rendre des lignes, mais elles ne contiennent pas tous les octets du flux.

Mesure sur 1 Mo de données aléatoires (3 824 octets nuls) :

| `BUFFER_SIZE` | Octets rendus |
|---|---|
| 1 | 99,6 % (tout sauf les octets nuls) |
| 42 | 92 % |
| 4096 | 6 % |

Plus le bloc est grand, plus il a de chances de contenir un octet nul, et plus on en perd. Corriger cela demande de garder la longueur renvoyée par `read` au lieu de la recalculer avec `ft_strlen`.

### La stash reste allouée si on s'arrête avant la fin

La stash n'est libérée que lorsque la lecture atteint la fin du fichier. Si le programme arrête d'appeler `get_next_line` avant, comme dans la démonstration sur `/dev/random`, le reste gardé en mémoire n'est jamais libéré (valgrind le signale en *still reachable*). La fonction n'offre aucun moyen de demander ce nettoyage.

### Autres points

- La version bonus réserve un tableau de `MAX_FD` pointeurs, même si un seul fichier est ouvert, et refuse tout descripteur au-delà.
- Les fichiers `_bonus` recopient presque tout le code de la partie obligatoire.

### Ce que je changerais

Un **buffer de lecture dynamique** : commencer petit, puis doubler la taille demandée à chaque lecture tant que la ligne n'est pas terminée, jusqu'à une taille maximale. Une longue ligne serait lue en quelques grands blocs au lieu de milliers de petits, sans pour autant réserver un buffer énorme pour un fichier de 200 ko. La taille maximale sert de garde-fou : sans elle, le doublement finirait par demander des gigaoctets.

## Structure du projet

```
get_next_line.c              les trois étapes et get_next_line
get_next_line_utils.c        ft_strlen, ft_strchr, ft_strjoin, ft_substr
get_next_line.h              prototypes et BUFFER_SIZE par défaut
get_next_line_bonus.c        version à plusieurs descripteurs
get_next_line_utils_bonus.c
get_next_line_bonus.h        ajoute MAX_FD
assets/                      GIF de ce README
```

## Auteur

Matthieu Vignes (`mvignes`) — École 42 Paris.
