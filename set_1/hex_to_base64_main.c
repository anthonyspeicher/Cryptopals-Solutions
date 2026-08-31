/**
 * Author: Anthony Speicher
 * Date: 6/14/2026
 * Description: converts hex string to base 64 with no external libraries
**/

/// test: 49276d206b696c6c696e6720796f757220627261696e206c696b65206120706f69736f6e6f7573206d757368726f6f6d
/// should produce: SSdtIGtpbGxpbmcgeW91ciBicmFpbiBsaWtlIGEgcG9pc29ub3VzIG11c2hyb29t

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

int main() {
  char hex[258];
  char decoded[91];

  uint8_t current;

  printf("Enter hexidecimal string to be converted: ");
  scanf("%257s", hex);
  int hex_length = strlen(hex);

  /// hex string size verification
  if (hex_length % 2 != 0) {
    printf("Invalid hexidecimal number.");
    exit(1);
  }

  hex_to_base64(hex, decoded, hex_length);
  printf("The converted string is: %s\n", decoded);

  return 0;
}
