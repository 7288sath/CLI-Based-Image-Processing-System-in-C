#include <stdio.h>
#include <stdlib.h>
#include "function.h"

status rotation(image *img, FILE *fptr)
{
    rewind(fptr);
    int width = img->width;
    int height = img->height;
    int option;
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m|                        Enter Option                         |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m| 1. Rotate by 180 degree                                     |\033[0m\n");
    printf("\033[1;33m| 2. Rotate by 90 degree left                                 |\033[0m\n");
    printf("\033[1;33m| 3. Rotate by 90 degree right                                |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf(" Enter the choice : ");
    scanf("%d",&option);
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    unsigned char header[138];
    unsigned char pixel[3];

    char bytes[width];
    switch(option)
    {
        case 1 :
            FILE *gptr = fopen("rotation.bmp", "wb");
            if(!gptr)
            {
                printf("Output file open failed \n");
                return failure;
            }
            fread(header, 138, 1, fptr);
            fwrite(header, 138, 1, gptr);

            char **arr = malloc(height * sizeof(char*));

            for(int i=0; i<height; i++)
            {
                arr[i] = malloc((width * 3) * sizeof(char));
            }

            //writing all bytes to 2D array
            for(int i=0; i<height; i++)
            {
                
                fread(arr[i], width*3, 1, fptr);
            }

            char **rotated = malloc(height * sizeof(char*));
            for(int i=0; i<height; i++)
            {
                rotated[i] = malloc((width * 3) * sizeof(char));
            }

            for(int i=0; i<height; i++)
            {
                for(int j=0; j<width*3; j++)
                {
                    rotated[height - 1 - i][width * 3 - 1 -j] = arr[i][j];
                }
            }


            for(int i=0; i<height; i++)
            {
                for(int j=0; j<width*3; j=j+3)
                {
                    char ch = rotated[i][j];
                    rotated[i][j] = rotated[i][j+2];
                    rotated[i][j+2] = ch;
                }
            }

            for(int i=0; i<height; i++)
            {
                fwrite(rotated[i], width*3, 1, gptr);
            }

            printf("Image rotated by 180 degree, generated image is available : rotation.bmp\n");
            for(int i=0; i<height; i++)
            {
                free(rotated[i]);
            }
            for(int i=0; i<height; i++)
            {
                free(arr[i]);
            }
            free(rotated);
            free(arr);
            fclose(gptr);
            break;

         case 2:
            FILE *gptr1 = fopen("rotation.bmp", "wb");
            if(!gptr1)
            {
                printf("Output file open failed \n");
                return failure;
            }
            
            fread(header, 138, 1, fptr);

            *(int*)&header[18] = height;
            *(int*)&header[22] = width;

            fwrite(header, 138, 1, gptr1);

            
            char **arr1 = malloc(height * sizeof(char*));

            for(int i=0; i<height; i++)
            {
                arr1[i] = malloc((width * 3) * sizeof(char));
            }

            //writing all bytes to 2D array
            for(int i=0; i<height; i++)
            {
                
                fread(arr1[i], width*3, 1, fptr);
            }
            
            char **rotated1 = malloc(width * sizeof(char*));
            for(int i=0; i<width; i++)
            {
                rotated1[i] = malloc(height * 3 * sizeof(char));
            }

            for(int i=0; i<height; i++)
            {
                for(int j=0; j<width; j++)
                {
                    for(int c=0; c<3; c++)
                    {
                        rotated1[j][(height-1-i)*3 + c] = arr1[i][j*3 + c];
                    }
                }
            }

            for(int i=0; i<width; i++)
            {
                fwrite(rotated1[i], height*3, 1, gptr1);
            }
            
            printf("Image rotated by 90 degree by left, generated image is available : rotation.bmp\n");
            for(int i=0; i<width; i++)
            {
                free(rotated1[i]);
            }
            for(int i=0; i<height; i++)
            {
                free(arr1[i]);
            }
            free(rotated1);
            free(arr1);
            fclose(gptr1);
            break;

        case 3 :
            FILE *gptr2 = fopen("rotation.bmp", "wb");
            if(!gptr2)
            {
                printf("Output file open failed \n");
                return failure;
            }
            
            fread(header, 138, 1, fptr);

            *(int*)&header[18] = height;
            *(int*)&header[22] = width;

            fwrite(header, 138, 1, gptr2);


            char **arr2 = malloc(height * sizeof(char*));

            for(int i=0; i<height; i++)
            {
                arr2[i] = malloc((width * 3) * sizeof(char));
            }

            //writing all bytes to 2D array
            for(int i=0; i<height; i++)
            {
                
                fread(arr2[i], width*3, 1, fptr);
            }
            
            char **rotated2 = malloc(width * sizeof(char*));
            for(int i=0; i<width; i++)
            {
                rotated2[i] = malloc(height * 3 * sizeof(char));
            }

            for(int i=0; i<height; i++)
            {
                for(int j=0; j<width; j++)
                {
                    for(int c=0; c<3; c++)
                    {
                        rotated2[width-1-j][i*3+c] = arr2[i][j*3+c];
                    }
                }
            }

            for(int i=0; i<width; i++)
            {
                fwrite(rotated2[i], height*3, 1, gptr2);
            }
            
            printf("Image rotated by 90 degree by right, generated image is available : rotation.bmp\n");
            for(int i=0; i<width; i++)
            {
                free(rotated2[i]);
            }
            for(int i=0; i<height; i++)
            {
                free(arr2[i]);
            }
            free(rotated2);
            free(arr2);
            fclose(gptr2);
            break;

        default :
            printf("Invalid option\n");
            return failure;
    }

    return success;
}