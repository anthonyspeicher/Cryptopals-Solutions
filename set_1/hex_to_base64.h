#ifndef HEX_TO_BASE
#define HEX_TO_BASE

int hex_to_number(char hex) {
  if (hex <= '9') return hex - '0';
  if (hex >= 'A' && hex <= 'F') return hex - 'A' + 10;
  if (hex >= 'a' && hex <= 'f') return hex - 'a' + 10;
  return -1;
}

int base64_to_number(char hex) {

}

void hex_to_base64(char hex[], char decoded[], int hex_length) {
  char base64_alphabet[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  int decoded_length = 0;
  char padding[4] = {};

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
}

#endif
