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

int hex_to_number(char hex) {
  if (hex <= '9') return hex - '0';
  if (hex >= 'A' && hex <= 'F') return hex - 'A' + 10;
  if (hex >= 'a' && hex <= 'f') return hex - 'a' + 10;
  return -1;
}

int main() {
  char hex[258];
  char base64_alphabet[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  char padding[4] = {};
  char decoded[91];
  int decoded_length = 0;

  uint8_t current;

  printf("Enter hexidecimal string to be converted: ");
  scanf("%257s", hex);
  int hex_length = strlen(hex);

  /// hex string size verification
  if (hex_length % 2 != 0) {
    printf("Invalid hexidecimal number.");
    exit(1);
  }

  /// add padding and normalize hex so it will always be valid
  if (hex_length % 6 == 2) {
    for (size_t i = 0; i < 4; i++) {
      hex[hex_length + i] = '0';

      if (i % 2 == 0) {
        padding[i] = '=';
      }
    }
  } else if (hex_length % 6 == 4) {
    for (size_t i = 0; i < 2; i++) {
      hex[hex_length + i] = '0';
      hex[hex_length + i + 1] = '\0';

      if (i % 2 == 0) {
        padding[i] = '=';
      }
    }
  }

  hex_length = strlen(hex);
  printf("\nHex length: %i\n", hex_length);

  for (size_t i = 0; i < hex_length; i += 3) {
    /// iterates through every char in array hex

    /// first grouping of 6 bits
    decoded[decoded_length] = base64_alphabet[
      (hex_to_number(hex[i]) << 2) | ((hex_to_number(hex[i + 1]) & 12) >> 2)
    ];
    decoded_length++;

    /// second grouping of 6 bits
    decoded[decoded_length] = base64_alphabet[
      ((hex_to_number(hex[i + 1]) & 3) << 4) | hex_to_number(hex[i + 2])
    ];
    decoded_length++;
  }

  /// add padding
  for (size_t i = 0; i < strlen(padding); i++) {
    decoded[decoded_length] = '=';
    decoded_length++;
  }

  /// output results
  decoded[decoded_length] = '\0';
  printf("The converted string is: %s\n", decoded);
}
