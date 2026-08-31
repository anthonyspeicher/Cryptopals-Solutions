/**
 * Author: Anthony Speicher
 * Date: 08/31/2026
 * Description: outputs XOR combination of two fixed-length buffers
**/

/// test: 1c0111001f010100061a024b53535009181c ^ 686974207468652062756c6c277320657965
/// should produce: 746865206b696420646f6e277420706c6179

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hex_to_base64.h"

int main() {
  int hex_length;
  char hex1[64], hex2[64], decoded1[256], decoded2[256], output[256];

  printf("Enter hexidecimal string to XOR: ");
  scanf("%257s", hex1);
  hex_length = strlen(hex1);

  printf("Enter second hexidecimal string to XOR: ");
  scanf("%257s", hex2);
  if (hex_length != strlen(hex2)){
    printf("Error: String lengths do not match.");
    exit(1);
  }

  hex_to_base64(hex1, decoded1, hex_length);
  hex_to_base64(hex2, decoded2, hex_length);

  for (int i = 0; i < hex_length; i++) {
    output[i] = decoded1[i] ^ decoded2[i];
    printf("%d", output[i]);
  }

  return 0;
}
