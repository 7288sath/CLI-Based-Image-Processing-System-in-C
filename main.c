#include <stdio.h>
#include <stdlib.h>
#include "function.h"
int pixel_start, width, height, option;
//rgc is stored in bmp as BGR
int main()
{
    image img;

    FILE *fptr = fopen("image.bmp", "rb");

    if(!fptr)
    {
        printf("Error in opening image file\n");
        return 0;
    }

    fseek(fptr, 10, SEEK_SET);
    fread(&img.pixel_start, 4, 1, fptr);

    fseek(fptr, 18, SEEK_SET);
    fread(&img.width, 4, 1, fptr);
    fread(&img.height, 4, 1, fptr);

    img.tot_pixel = (long long)img.height * img.width * 3;
    

    rewind(fptr);

    //Allocating memory for data and header
    img.header = malloc(img.pixel_start * sizeof(char));
    img.data = malloc(img.tot_pixel * sizeof(char));

    if (!img.header|| !img.data) 
    {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    int flag = 1;


    while(flag)
    {


        printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
        printf("\033[1;33m|                  IMAGE PROCESSING OPTIONS                   |\033[0m\n");
        printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
        printf("\033[1;33m|  1. Single-channel grayscale                                |\033[0m\n");
        printf("\033[1;33m|  2. Lightness Method grayscale                              |\033[0m\n");
        printf("\033[1;33m|  3. Average Method grayscale                                |\033[0m\n");
        printf("\033[1;33m|  4. Luminosity Method grayscale                             |\033[0m\n");
        printf("\033[1;33m|  5. Image Inversion                                         |\033[0m\n");
        printf("\033[1;33m|  6. Image Brightness                                        |\033[0m\n");
        printf("\033[1;33m|  7. Image Blackpoint                                        |\033[0m\n");
        printf("\033[1;33m|  8. Image Rotation                                          |\033[0m\n");
        printf("\033[1;33m|  9. Image Croping                                           |\033[0m\n");
        printf("\033[1;33m|  10. Rectangle image crop                                   |\033[0m\n");
        printf("\033[1;33m|  11. Exit                                                   |\033[0m\n");
        printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
        printf(" Enter your choice : ");
        scanf("%d",&option);
        printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
        switch(option)
        {
            case 1:
                if(single_channel(&img,fptr) == failure)
                {
                    return 0;
                }
                break;

            case 2:
                if(lightness(&img, fptr) == failure)
                {
                    return 0;
                }
                break;

            case 3:
                if(average(&img, fptr) == failure)
                {
                    return 0;
                }
                break;

            case 4:
                if(luminosity(&img, fptr) == failure)
                {
                    return 0;
                }
                break;

            case 5:
                if(image_inversion(&img, fptr) == failure)
                {
                    return 0;
                }
                break;
        
            case 6:
                if(brightness(&img, fptr) == failure)
                {
                    return 0;
                }
                break;
        
            case 7:
                if(blackpoint(&img, fptr) == failure)
                {
                    return 0;
                }
                break;
        
            case 8:
                if(rotation(&img, fptr) == failure)
                {
                    return 0;
                }
                break;

            case 9:
                if(crop(&img, fptr) == failure)
                {
                    return 0;
                }
                break;

            case 10:
                if(crop_rectangle(&img, fptr) == failure)
                {
                    return 0;
                }
                break;
            
            case 11:
                flag = 0;
                break;

            default :
                printf("Invalid option\n");
                flag = 0;
        }
        
    }

    free(img.data);
    free(img.header);
    fclose(fptr);
}