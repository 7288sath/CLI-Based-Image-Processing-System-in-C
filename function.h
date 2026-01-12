#ifndef FUNCTION_H
#define FUNCTION_H

typedef enum{
    success,
    failure
}status;

typedef struct
{
    long pixel_start;
    long width;
    long height;
    long long tot_pixel;

    unsigned char *header;
    unsigned char *data;
}image;


status single_channel(image* img,FILE *fptr);
status lightness(image* img, FILE *fptr);
status average(image *img, FILE *fptr);
status luminosity(image *img, FILE *fptr);
status image_inversion(image *img, FILE *fptr);
status brightness(image *img, FILE *fptr);
status blackpoint(image *img, FILE *fptr);
status rotation(image *img, FILE *fptr);
status crop(image *img, FILE *fptr);
status crop_rectangle(image *img, FILE *fptr);


#endif
