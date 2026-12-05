#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char base64_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

char *base64_encoder(const unsigned char *text, size_t input_n);

// Parses the CLI argument, encodes it to Base64, and prints the result.
int main(int argc, char *argv[]) {
    if (argc != 2) {
        const char *prog = (argc > 0 && argv[0] != NULL) ? argv[0] : "encoder";
        fprintf(stderr, "Usage: %s <text_to_encode>\n", prog);
        return 1;
    }

    const char *text = argv[1];
    char *encoded_text = base64_encoder((const unsigned char *)text, strlen(text));
    if (encoded_text == NULL) {
        fprintf(stderr, "Error: failed to encode input.\n");
        return 1;
    }

    printf("Original text: %s\n", text);
    printf("Encoded text : %s\n", encoded_text);

    free(encoded_text);
    return 0;
}

// Encodes input bytes into a newly allocated Base64 string (caller must free).
char *base64_encoder(const unsigned char *text, size_t input_n) {
    if (text == NULL) {
        return NULL;
    }

    if (input_n > ((SIZE_MAX - 1) / 4) * 3) {
        return NULL;
    }

    size_t output_n = 4 * ((input_n + 2) / 3);
    char *encoded_data = malloc(output_n + 1);
    if (encoded_data == NULL) {
        return NULL;
    }

    for (size_t i = 0, j = 0; i < input_n; i += 3, j += 4) {
        unsigned char b1 = text[i];
        unsigned char b2 = (i + 1 < input_n) ? text[i + 1] : 0;
        unsigned char b3 = (i + 2 < input_n) ? text[i + 2] : 0;

        encoded_data[j] = base64_chars[(b1 >> 2) & 0x3F];
        encoded_data[j + 1] = base64_chars[((b1 & 0x03) << 4) | ((b2 >> 4) & 0x0F)];
        encoded_data[j + 2] = base64_chars[((b2 & 0x0F) << 2) | ((b3 >> 6) & 0x03)];
        encoded_data[j + 3] = base64_chars[b3 & 0x3F];
    }

    if (input_n % 3 == 1) {
        encoded_data[output_n - 1] = '=';
        encoded_data[output_n - 2] = '=';
    } else if (input_n % 3 == 2) {
        encoded_data[output_n - 1] = '=';
    }

    encoded_data[output_n] = '\0';
    return encoded_data;
}
