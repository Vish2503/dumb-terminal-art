#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize2.h"

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} __attribute__((__packed__)) RGB_TRIPLE;

uint8_t grayscale(RGB_TRIPLE pixel) {
    // originally: (average of the three values)
    // uint8_t grayscale_val = (
    //     pixel.red +
    //     pixel.green +
    //     pixel.blue
    // ) / 3;

    // better: (taken from stbi__compute_y)
    return (uint8_t)(((77 * pixel.red) + (150 * pixel.green) + (29 * pixel.blue)) >> 8);
}

void ascii_art(RGB_TRIPLE *image, int width, int height) {
    const char *SYMBOLS = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
    int SYMBOLS_LEN = strlen(SYMBOLS);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int best_index = (grayscale(image[i * width + j]) * SYMBOLS_LEN) / 256;

            printf("\033[38;2;%d;%d;%dm%c\033[0m", image[i * width + j].red,
                   image[i * width + j].green, image[i * width + j].blue,
                   SYMBOLS[best_index]);
        }
        printf("\n");
    }
}

void ascii_art_grayscale(RGB_TRIPLE *image, int width, int height) {
    const char *SYMBOLS = " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
    int SYMBOLS_LEN = strlen(SYMBOLS);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int best_index = (grayscale(image[i * width + j]) * SYMBOLS_LEN) / 256;

            printf("%c", SYMBOLS[best_index]);
        }
        printf("\n");
    }
}

void block_art_heightalf_block(RGB_TRIPLE *image, int width, int height) {
    for (int i = 0; i < height; i += 2) {
        for (int j = 0; j < width; j++) {
            if (i + 1 < height) {
                printf("\033[38;2;%d;%d;%d;48;2;%d;%d;%dm▀\033[0m",
                       image[i * width + j].red, image[i * width + j].green, image[i * width + j].blue, 
                       image[(i + 1) * width + j].red, image[(i + 1) * width + j].green, image[(i + 1) * width + j].blue);
            } else {
                printf("\033[38;2;%d;%d;%dm▀\033[0m", 
                    image[i * width + j].red, image[i * width + j].green, image[i * width + j].blue);
            }
        }
        printf("\n");
    }
}

void block_art_heightalf_block_grayscale(RGB_TRIPLE *image, int width, int height) {
    for (int i = 0; i < height; i += 2) {
        for (int j = 0; j < width; j++) {
            if (i + 1 < height) {
                uint8_t grayscale_val_up = grayscale(image[i * width + j]);
                uint8_t grayscale_val_down = grayscale(image[i * width + j]);
                printf("\033[38;2;%d;%d;%d;48;2;%d;%d;%dm▀\033[0m",
                       grayscale_val_up, grayscale_val_up, grayscale_val_up,
                       grayscale_val_down, grayscale_val_down, grayscale_val_down);
            } else {
                uint8_t grayscale_val = grayscale(image[i * width + j]);
                printf("\033[38;2;%d;%d;%dm▀\033[0m", 
                       grayscale_val, grayscale_val, grayscale_val);
            }
        }
        printf("\n");
    }
}

void block_art(RGB_TRIPLE *image, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("\033[38;2;%d;%d;%dm█\033[0m", 
                image[i * width + j].red, image[i * width + j].green, image[i * width + j].blue);
        }
        printf("\n");
    }
}

void block_art_grayscale(RGB_TRIPLE *image, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            uint8_t grayscale_val = grayscale(image[i * width + j]);
            printf("\033[38;2;%d;%d;%dm█\033[0m", 
                grayscale_val, grayscale_val, grayscale_val);
        }
        printf("\n");
    }
}

char *pop_arg(int *argc, char ***argv) {
    assert(*argc > 0);

    char *res = **argv;

    *argv += 1;
    *argc -= 1;

    return res;
}

int main(int argc, char **argv) {
    char *executable_name = pop_arg(&argc, &argv);

    if (argc < 1) {
        printf("ERROR: no image_file provided.\n");
        printf("Usage: %s <image_file>\n", executable_name);
        return 1;
    }

    char *image_file = pop_arg(&argc, &argv);

    int original_width = 0;
    int original_height = 0;
    int c = 0;
    unsigned char *original_image = stbi_load(image_file, &original_width, &original_height, &c, 0);

    if (c != 3) {
        printf("ERROR: unsupported image.");
        free(original_image);
        return 1;
    }

    int resized_width = original_width;
    int resized_height = original_height;
    RGB_TRIPLE *resized_image = (RGB_TRIPLE *)stbir_resize_uint8_srgb(
        original_image, original_width, original_height, 0, 
        NULL, resized_width, resized_height, 0, 
        STBIR_RGB
    );

    // sleep(1);
    // printf("\033[0;0H");
    // fflush(stdout);
    ascii_art(resized_image, resized_width, resized_height);
    ascii_art_grayscale(resized_image, resized_width, resized_height);
    block_art(resized_image, resized_width, resized_height);
    block_art_grayscale(resized_image, resized_width, resized_height);

    free(original_image);
    free(resized_image);
    return 0;
}