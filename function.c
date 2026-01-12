#include <stdio.h>
#include <stdlib.h>
#include "function.h"
#define MAX(a,b) ((a > b) ? a : b)
#define MIN(a,b) ((a < b) ? a : b)

extern int pixel_start, width, height;

status single_channel(image* img, FILE *fptr)
{
    rewind(fptr);

    int gray;
    unsigned char header[img->pixel_start];

    FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        //free(img->data);
        return failure;
    }

    //to read and write header files
    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1 ,optr);

    //read all pixel to buffer
    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }

    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m|                      Enter color option                     |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("| 1.\033[1;34mBlue\033[0m                                                      |\n");
    printf("| 2.\033[1;32mGreen\033[0m                                                     |\n");
    printf("| 3.\033[1;31mRed\033[0m                                                       |\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf(" Enter the choice : ");
    scanf("%d",&gray);
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    getchar();

    switch(gray)
    {
        case 1:
            
            for(long long i=0; i<img->tot_pixel; i=i+3)
            {
                unsigned char gray_value = img->data[i];
                img->data[i+1] = gray_value;
                img->data[i+2] = gray_value;
            }

            fwrite(img->data, img->tot_pixel, 1, optr);

            printf("\033[1;32mSuccessfully converted to Single-channel Blue gray scale\033[0m\n");
            printf("Final image is available in output.bmp\n");
            break;
        
         case 2:
            
            for(long long i=0; i<img->tot_pixel; i=i+3)
            {
                unsigned char gray_value = img->data[i+1];
                img->data[i] = gray_value;
                img->data[i+2] = gray_value;
            }

            fwrite(img->data, img->tot_pixel, 1, optr);

            printf("\033[1;32mSuccessfully converted to Single-channel Green gray scale\033[0m\n");
            printf("Final image is available in output.bmp\n");
            break;
        
        case 3:
            
            for(long long i=0; i<img->tot_pixel; i=i+3)
            {
                unsigned char gray_value = img->data[i+2];
                img->data[i] = gray_value;
                img->data[i+1] = gray_value;
            }

            fwrite(img->data, img->tot_pixel, 1, optr);

            printf("\033[1;32mSuccessfully converted to Single-channel Red gray scale\033[0m\n");
            printf("Final image is available in output.bmp\n");
            break;
        
        default:
            printf("Invalid color option\n");
            //free(img->data);
            return failure;

    }
    //free(img->data);
    return success;
}

status lightness(image *img, FILE *fptr)
{
    rewind(fptr);

    FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        //free(img->data);
        return failure;
    }

    //to read and write header files
    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1 ,optr);

    //read all pixel to buffer
    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }

    for(long long i=0; i<img->tot_pixel; i=i+3)
    {
        unsigned char b = img->data[i];
        unsigned char g = img->data[i+1];
        unsigned char r = img->data[i+2];

        unsigned char max = MAX(b, MAX(g, r));
        unsigned char min = MIN(b, MIN(g, r));

        unsigned char gray = (max + min)/2;

        img->data[i] = gray;
        img->data[i+1] = gray;
        img->data[i+2] = gray;
    }

    fwrite(img->data, img->tot_pixel, 1, optr);

    printf("\033[1;32mSuccessfully converted to Lightness gray scale\033[0m\n");
    printf("Final image is available in output.bmp\n");

    //free(img->data);
    return success;
}

status average(image *img, FILE *fptr)
{
    rewind(fptr);

   FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        //free(img->data);
        return failure;
    }

    //to read and write header files
    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1 ,optr);

    //read all pixel to buffer
    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }

    for(long long i=0; i<img->tot_pixel; i=i+3)
    {
        unsigned char gray = (img->data[i] + img->data[i+1] + img->data[i+2])/3;

        img->data[i] = gray;
        img->data[i+1] = gray;
        img->data[i+2] = gray;
    }

    fwrite(img->data, img->tot_pixel, 1, optr);

    printf("\033[1;32mSuccessfully converted to Average gray scale\033[0m\n");
    printf("Final image is available in output.bmp\n");

    //free(img->data);
    return success;
}

status luminosity(image *img, FILE *fptr)
{
    rewind(fptr);

    FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        //free(img->data);
        return failure;
    }

    //to read and write header files
    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1 ,optr);

    //read all pixel to buffer
    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }

    for(long long i=0; i<img->tot_pixel; i=i+3)
    {
        unsigned char b = img->data[i];
        unsigned char g = img->data[i+1];
        unsigned char r = img->data[i+2];

        long gray = ((b * 114) + (g * 587) + (r * 299))/1000;
        gray = (unsigned char)gray;
        
        img->data[i] = gray;
        img->data[i+1] = gray;
        img->data[i+2] = gray;
    }

    fwrite(img->data, img->tot_pixel, 1, optr);

    printf("\033[1;32mSuccessfully converted to Luminosity gray scale\033[0m\n");
    printf("Final image is available in output.bmp\n");

    //free(img->data);
    return success;
}

status image_inversion(image *img, FILE *fptr)
{
    rewind(fptr);
    FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        //free(img->data);
        return failure;
    }

    //to read and write header files
    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1 ,optr);

    //read all pixel to buffer
    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }

    for(long long i=0; i<img->tot_pixel; i++)
    {
        img->data[i] = ~img->data[i];
    }

    fwrite(img->data, img->tot_pixel, 1, optr);

    printf("\033[1;32mSuccessfully completed image inversion\033[0m\n");
    printf("Final image is available in output.bmp\n");

    //free(img->data);
    return success;
}

status brightness(image *img, FILE *fptr)
{
    rewind(fptr);
    int option;
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m|                        Enter Option                         |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m| 1. Increase Brightness                                      |\033[0m\n");
    printf("\033[1;33m| 2. Decrease Brightness                                      |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf(" Enter the choice : ");
    scanf("%d",&option);
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    if(option != 1 && option != 2)
    {
        printf("Invalid option\n");
        return failure;
    }

    int percentage;
    printf("Enter percentage (0-100) : ");
    scanf("%d", &percentage);

    if(percentage < 0 || percentage > 100)
    {
        printf("Percentage value must be 0 - 100\n");
        return failure;
    }
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");

    float offset = (percentage/100.0f)*255.0f;
    
    FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        free(img->data);
        return failure;
    }

    //to read and write header files
    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1 ,optr);

    //read all pixel to buffer
    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }

    switch (option)
    {
        case 1:
            for(long long i=0; i<img->tot_pixel; i++)
            {
                float new_val = img->data[i] + offset;
                img->data[i] = (new_val > 255) ? 255 : (unsigned char)new_val;
            }
            break;
        case 2:
            for(long long i=0; i<img->tot_pixel; i++)
            {
                float new_val = img->data[i] - offset;
                img->data[i] = (new_val < 0) ? 0 : (unsigned char)new_val;
            }
            break;
    default:
        break;
    }

    fwrite(img->data, img->tot_pixel, 1, optr);

    printf("\033[1;32mSuccessfully completed image brightness\033[0m\n");
    printf("Final image is available in output.bmp\n");

    //free(img->data);
    return success;
    
}

status blackpoint(image *img, FILE *fptr)
{
    rewind(fptr);

    int threshold;
    printf("---------------------------------------------------------------\n");
    printf("Enter Black Point Threshold (0-255): ");
    printf("\n(Values below this will become pure black)\n");
    printf("---------------------------------------------------------------\n");
    printf("Enter the value : ");
    scanf("%d", &threshold);
    printf("---------------------------------------------------------------\n");
    if(threshold < 0 || threshold > 255) 
    {
        printf("Invalid threshold value\n");
        return failure;
    }

    FILE *optr = fopen("output.bmp", "wb");
    if(!optr)
    {
        printf("Error : Output file opened failed\n");
        //free(img->data);
        return failure;
    }

    fread(img->header, img->pixel_start, 1, fptr);
    fwrite(img->header, img->pixel_start, 1, optr);

    if(fread(img->data, img->tot_pixel, 1, fptr) != 1)
    {
        printf("Error : failed in reading pixel from image\n");
        return failure;
    }
    
    for(long long i = 0; i < img->tot_pixel; i++)
    {
        // If the pixel is darker than the threshold, make it to 0
        if(img->data[i] <= threshold)
        {
            img->data[i] = 0;
        }
        else
        {
           //rescaling the remaining
            long rescaled = (((long)img->data[i] - threshold) * 255) / (255 - threshold);
            if(rescaled > 255) rescaled = 255;
            if(rescaled < 0) rescaled = 0;

            img->data[i] = (unsigned char)rescaled;
        }
    }
    fwrite(img->data, img->tot_pixel, 1, optr);

    printf("\033[1;32mSuccessfully completed image blackpoint\033[0m\n");
    printf("Final image is available in output.bmp\n");

    //free(img->data);
    return success;
}