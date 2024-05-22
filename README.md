Lien gitlab : https://gitlab.info.iut-tlse3.fr/lcm4857a/miniprojet

Validateur d'Adresse IP et Masque CIDR et Calculateur de Réseau
Objectif
Cette application est conçue pour valider les adresses IP et les masques CIDR, déterminer la classe de l'adresse IP, et calculer les adresses de réseau et d'hôte en fonction de l'entrée fournie. Le programme s'assure que l'entrée est au bon format, puis effectue diverses opérations pour décoder et analyser l'adresse IP.

Auteurs
Nom: Mathis Lacrampe, Alexandre Valente Rosado

Documentation des Fonctions
split_string
But :
Divise une chaîne en parties en fonction d'un délimiteur donné.

Paramètres :

const char *str: Chaîne d'entrée à diviser.
char *parts[]: Tableau pour stocker les parties résultantes.
const char delimiter: Caractère utilisé pour diviser la chaîne.
int max_parts: Nombre maximum de parties à diviser.
Retourne :

int: Nombre de parties obtenues, ou -1 si des paramètres invalides sont fournis.
Cas d'erreur :

Paramètres invalides (chaîne nulle, tableau parts nul, max_parts égal à zéro ou négatif).
is_valid_ip_mask_format
But :
Valide le format d'une adresse IP et d'un masque CIDR.

Paramètres :

const char *ip_mask: Chaîne d'entrée contenant l'adresse IP et le masque CIDR.
Retourne :

bool: true si le format est valide, false sinon.
Cas d'erreur :

Chaîne d'entrée nulle.
Caractères invalides dans l'adresse IP.
Nombre incorrect de points dans l'adresse IP.
Masque CIDR non compris entre 0 et 32.
Chaque partie de l'adresse IP non comprise entre 0 et 255.
decode_ip
But :
Décode la classe d'une adresse IP et détermine si elle est privée ou publique.

Paramètres :

int ip_numeric_parts[]: Parties numériques de l'adresse IP.
bool *is_private: Pointeur pour indiquer si l'IP est privée.
Retourne :

char: La classe de l'adresse IP.
Cas d'erreur :

Aucun, mais retourne \0 si la classe IP est invalide.
convert_ip_parts_to_numeric
But :
Convertit les parties en chaîne d'une adresse IP en valeurs numériques.

Paramètres :

char *ip_parts[]: Parties en chaîne de l'adresse IP.
int ip_numeric_parts[]: Tableau pour stocker les valeurs numériques.
int num_parts: Nombre de parties à convertir.
Retourne :

int: 0 si réussi, -1 si une partie est invalide.
Cas d'erreur :

Parties IP non comprises entre 0 et 255.
calculer_adresse_reseau_hote
But :
Calcule les adresses de réseau et d'hôte à partir d'une adresse IP et d'un masque CIDR.

Paramètres :

int ip_numeric_parts[]: Parties numériques de l'adresse IP.
int cidr_mask: Valeur du masque CIDR.
unsigned int *network_out: Pointeur pour stocker l'adresse du réseau.
unsigned int *host_out: Pointeur pour stocker l'adresse de l'hôte.
Retourne :

Aucun (fonction void).
Cas d'erreur :

Aucun, suppose que l'entrée est valide.
Cas d'erreur
Format IP ou Masque CIDR Invalide :
Si la chaîne d'entrée est nulle ou au format invalide, le programme se terminera avec un message d'erreur approprié.
Échecs d'Allocation Mémoire :
Si l'allocation mémoire échoue pendant la duplication de la chaîne, le programme gérera l'erreur correctement.
Conversion Numérique IP Invalide :
Si une partie de l'adresse IP est hors de la plage (0-255), le programme se terminera avec une erreur.
Compilation et Exécution
Pour compiler le programme, utilisez la commande suivante :
gcc -o ip_calculator fichier_ipr.c

Pour exécuter le programme, utilisez :
./ip_calculator

Le programme demandera une adresse IP et un masque CIDR au format xxx.xxx.xxx.xxx/xx, validera l'entrée, puis fournira des informations sur la classe de l'adresse IP, si elle est privée ou publique, et calculera les adresses de réseau et d'hôte.
