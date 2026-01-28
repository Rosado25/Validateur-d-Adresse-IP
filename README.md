Validateur d'Adresse IP et Masque CIDR et Calculateur de Réseau
Objectif

Cette application valide les adresses IP et les masques CIDR, détermine la classe des adresses IP, et calcule les adresses de réseau et d'hôte à partir des entrées fournies.

## Auteurs
Mathis Lacrampe et
Alexandre Valente Rosado
Lien du dépôt GIT : https://gitlab.info.iut-tlse3.fr/lcm4857a/miniprojet

## Utilisation

Pour compiler le programme, utilisez :
gcc -o ip_calculator fichier_ipr.c
Pour exécuter le programme :
./ip_calculator

Le programme demande une adresse IP et un masque CIDR au format xxx.xxx.xxx.xxx/xx, valide l'entrée, fournit des informations sur la classe de l'adresse IP, détermine si elle est privée ou publique, et calcule les adresses de réseau et d'hôte.

## Documentation des Fonctions

## Fonction : split_string
Divise une chaîne en parties en fonction d'un délimiteur.

Paramètres :
const char *str : Chaîne d'entrée.
char *parts[] : Tableau pour stocker les parties résultantes.
const char delimiter : Caractère utilisé pour diviser la chaîne.
int max_parts : Nombre maximum de parties.
Retourne : int : Nombre de parties obtenues, ou -1 si des paramètres invalides sont fournis.

## Fonction : is_valid_ip_mask_format
Valide le format d'une adresse IP et d'un masque CIDR.

Paramètres :
const char *ip_mask : Chaîne d'entrée.
Retourne : bool : true si le format est valide, false sinon.

## Fonction : decode_ip
Détermine la classe d'une adresse IP et si elle est privée ou publique.

Paramètres :
int ip_numeric_parts[] : Parties numériques de l'adresse IP.
bool *is_private : Indique si l'IP est privée.
Retourne : char : Classe de l'adresse IP.

## Fonction : convert_ip_parts_to_numeric
Convertit les parties en chaîne d'une adresse IP en valeurs numériques.

Paramètres :
char *ip_parts[] : Parties en chaîne de l'adresse IP.
int ip_numeric_parts[] : Tableau pour les valeurs numériques.
int num_parts : Nombre de parties à convertir.
Retourne : int : 0 si réussi, -1 si une partie est invalide.

## Fonction : calculer_adresse_reseau_hote
Calcule les adresses de réseau et d'hôte à partir d'une adresse IP et d'un masque CIDR.

Paramètres :
int ip_numeric_parts[] : Parties numériques de l'adresse IP.
int cidr_mask : Masque CIDR.
unsigned int *network_out : Adresse du réseau.
unsigned int *host_out : Adresse de l'hôte.
Retourne : Aucun (fonction void).

## Cas d'erreur
Format IP ou Masque CIDR invalide : Si la chaîne d'entrée est invalide, le programme affiche un message d'erreur.
Échec d'allocation mémoire : Si l'allocation mémoire échoue, le programme gère l'erreur correctement.
Conversion numérique IP invalide : Si une partie de l'adresse IP est hors de la plage (0-255), le programme affiche une erreur.

