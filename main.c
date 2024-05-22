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
*  Nom du fichier : main.c                                                    *
*                                                                             *
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "fichier_ip.h"

int main() {
    char ip_mask[50];
    printf("Entrez l'adresse IP et le masque CIDR (ex: 192.168.1.1/24) : ");
    scanf("%49s", ip_mask);

    if (!is_valid_ip_mask_format(ip_mask)) {
        printf("Format d'adresse IP ou de masque CIDR invalide.\n");
        return 1;
    }

    printf("Format d'adresse IP et de masque CIDR valide.\n");

    char *ip_parts[5];
    int num_ip_parts = split_string(ip_mask, ip_parts, "/", 5);
    if (num_ip_parts <= 0) {
        printf("Erreur lors de la division de l'adresse IP.\n");
        return 1;
    }

    int ip_numeric_parts[5];
    if (convert_ip_parts_to_numeric(ip_parts, ip_numeric_parts, num_ip_parts - 1) != 0) {
        printf("Erreur de conversion des parties de l'adresse IP en valeurs numériques.\n");
        for (int i = 0; i < num_ip_parts; i++) {
            free(ip_parts[i]);
        }
        return 1;
    }

    int cidr_mask = atoi(ip_parts[num_ip_parts - 1]);
    for (int i = 0; i < num_ip_parts - 1; i++) {
        free(ip_parts[i]);
    }

    bool is_private;
    char ip_class;

    ip_class = decode_ip(ip_numeric_parts, &is_private);
    printf("Classe IP : %c\n", ip_class);
    printf("L'adresse IP est %s\n", is_private ? "privée" : "publique");

    unsigned int network, host;
    calculer_adresse_reseau_hote(ip_numeric_parts, cidr_mask, &network, &host);

    // Imprimer l'adresse du réseau
    printf("Adresse du réseau : %d.%d.%d.%d\n",
        (network >> 24) & 0xFF,
        (network >> 16) & 0xFF,
        (network >> 8) & 0xFF,
        network & 0xFF);

    // Imprimer l'adresse de l'hôte
    printf("Adresse de l'hôte : %d.%d.%d.%d\n",
        (host >> 24) & 0xFF,
        (host >> 16) & 0xFF,
        (host >> 8) & 0xFF,
        host & 0xFF);

    return 0;
}