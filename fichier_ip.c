/******************************************************************************
*  ASR => 4R2.04                                                              *
*******************************************************************************
*                                                                             *
*  N° de Sujet : 2                                                            *
*                                                                             *
*******************************************************************************
*                                                                             *
*  Intitulé : Analyse adresse IP                                              *
*                                                                             *
*******************************************************************************
*                                                                             *
*  Nom-prénom1 : Lacrampe Mathis                                              *
*                                                                             *
*  Nom-prénom2 : Valente Rosado Alaexandre                                    *
*                                                                             *
*******************************************************************************
*                                                                             *
*  Nom du fichier : fichier_ip.c                                              *
*                                                                             *
******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

// Fonction pour diviser une chaîne en plusieurs parties
int split_string(const char *str, char *parts[], const char delimiter, int max_parts) {
    if (str == NULL || delimiter == '\0' || parts == NULL || max_parts <= 0) {
        return -1; // Paramètres invalides
    }

    int count = 0;
    char *token = strtok((char *)str, &delimiter);
    while (token != NULL && count < max_parts) {
        // Subdiviser le token en parties plus petites
        char *subtoken = strtok(token, "./"); // Utilisation de "/" et "." comme délimiteurs
        while (subtoken != NULL) {
            parts[count++] = strdup(subtoken);
            if (count >= max_parts) {
                break;
            }
            subtoken = strtok(NULL, "./");
        }
        token = strtok(NULL, &delimiter);
    }

    return count;
}

// Fonction pour vérifier si le format d'adresse IP et de masque CIDR est valide
bool is_valid_ip_mask_format(const char *ip_mask) {
    // Vérifier si la chaîne n'est pas NULL
    if (ip_mask == NULL) {
        return false;
    }

    // Copier la chaîne ip_mask dans une nouvelle chaîne pour éviter les modifications
    char *ip_mask_copy = strdup(ip_mask);
    if (ip_mask_copy == NULL) {
        return false; // Erreur d'allocation mémoire
    }

    // Trouver la position de '/'
    char *slash = strchr(ip_mask_copy, '/');
    if (slash == NULL) {
        free(ip_mask_copy);
        return false; // Si '/' n'est pas trouvé, le format est invalide
    }

    // Diviser la chaîne en adresse IP et masque de sous-réseau
    *slash = '\0';
    char *ip = ip_mask_copy;
    char *mask = slash + 1;

    // Vérifier si l'adresse IP a un format valide
    int num_dots = 0;
    for (int i = 0; ip[i] != '\0'; i++) {
        if (!isdigit(ip[i]) && ip[i] != '.') {
            free(ip_mask_copy);
            return false; // Si un caractère n'est pas un chiffre ou un point, le format est invalide
        }
        if (ip[i] == '.') {
            num_dots++;
        }
    }
    if (num_dots != 3) {
        free(ip_mask_copy);
        return false; // L'adresse IP doit contenir exactement 3 points
    }

    // Vérifier si le masque de sous-réseau a un format valide
    int mask_val = atoi(mask);
    if (mask_val < 0 || mask_val > 32) {
        free(ip_mask_copy);
        return false; // Le masque doit être entre 0 et 32 inclusivement
    }

    // Vérifier si chaque partie de l'adresse IP est comprise entre 0 et 255 inclusivement
    char *token = strtok(ip, ".");
    while (token != NULL) {
        int num = atoi(token);
        if (num < 0 || num > 255) {
            free(ip_mask_copy);
            return false; // Chaque partie de l'adresse IP doit être comprise entre 0 et 255 inclusivement
        }
        token = strtok(NULL, ".");
    }

    // Si toutes les conditions sont remplies, le format est valide
    free(ip_mask_copy);
    return true;
}

// Fonction pour décoder la classe IP et déterminer si elle est publique ou privée
char decode_ip(int ip_numeric_parts[], bool *is_private) {
    // Extraction du premier octet de l'adresse IP
    int first_octet = ip_numeric_parts[0];

    // Déterminer la classe de l'adresse IP en fonction du premier octet
    char ip_class;
    if (first_octet >= 1 && first_octet <= 126) {
        ip_class = 'A';
    } else if (first_octet >= 128 && first_octet <= 191) {
        ip_class = 'B';
    } else if (first_octet >= 192 && first_octet <= 223) {
        ip_class = 'C';
    } else if (first_octet >= 224 && first_octet <= 239) {
        ip_class = 'D';
    } else if (first_octet >= 240 && first_octet <= 255) {
        ip_class = 'E';
    } else {
        printf("Adresse IP invalide.\n");
        return '\0';
    }

    // Déterminer si l'adresse IP est privée en fonction de la classe et du masque CIDR
    *is_private = false;
    switch (ip_class) {
        case 'A':
            *is_private = (first_octet == 10);
            break;
        case 'B':
            *is_private = (first_octet == 172 && ip_numeric_parts[1] >= 16 && ip_numeric_parts[1] <= 31);
            break;
        case 'C':
            *is_private = (first_octet == 192 && ip_numeric_parts[1] == 168);
            break;
        default:
            break;
    }

    return ip_class;
}

// Fonction pour convertir les parties de l'adresse IP en valeurs numériques
int convert_ip_parts_to_numeric(char *ip_parts[], int ip_numeric_parts[], int num_parts) {
    for (int i = 0; i < num_parts; i++) {
        int num = atoi(ip_parts[i]);
        if (num < 0 || num > 255) {
            return -1; // Partie IP invalide
        }
        ip_numeric_parts[i] = num;
    }
    return 0;
}

// Fonction pour calculer les adresses réseau et hôte
void calculer_adresse_reseau_hote(int ip_numeric_parts[], int cidr_mask, unsigned int *network_out, unsigned int *host_out) {
    unsigned int ip = (ip_numeric_parts[0] << 24) | (ip_numeric_parts[1] << 16) | (ip_numeric_parts[2] << 8) | ip_numeric_parts[3];
    unsigned int mask = 0xFFFFFFFF << (32 - cidr_mask);

    *network_out = ip & mask;
    *host_out = ip & ~mask;
}