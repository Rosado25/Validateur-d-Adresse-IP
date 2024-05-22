#ifndef FICHIER_IP_H
#define FICHIER_IP_H

#include <stdbool.h>

int split_string(const char *str, char *parts[], const char delimiter, int max_parts);
bool is_valid_ip_mask_format(const char *ip_mask);
int convert_ip_parts_to_numeric(char *ip_parts[], int ip_numeric_parts[], int num_parts);
char decode_ip(int ip_numeric_parts[], bool *is_private);
void calculer_adresse_reseau_hote(int ip_numeric_parts[], int cidr_mask, unsigned int *network_out, unsigned int *host_out);

#endif /* FICHIER_IP_H */