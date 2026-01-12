#include <stdio.h>
#include <stdlib.h>
#include "function.h"

status crop(image *img, FILE *fptr)
{
    rewind(fptr);

    int width = img->width;
    int height = img->height;

    int option, percentage, res;
    char buffer[138];
    FILE *ptr = fopen("crop.bmp", "w");
    if(!ptr)
    {
        printf("Output file not opened\n");
        return failure;
    }

    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m|                        Enter Option                         |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf("\033[1;33m| 1. Crop from Top                                            |\033[0m\n");
    printf("\033[1;33m| 2. Crop from left                                           |\033[0m\n");
    printf("\033[1;33m| 3. Crop from right                                          |\033[0m\n");
    printf("\033[1;33m| 4. Crop from Bottom                                         |\033[0m\n");
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    printf(" Enter the choice : ");
    scanf("%d",&option);
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");


    switch(option)
    {
        case 1:
            printf("Enter the crop percentage from top (0-100) : ");
            scanf("%d",&percentage);

            res = (height * percentage)/100;
            fread(buffer, 138, 1, fptr);

            *(int*)&buffer[22] = height-res;

            fwrite(buffer, 138, 1, ptr);
            //fseek(fptr, res*width*3, SEEK_CUR);

            for(int i=0; i<height-res; i++)
            {
                char pixel[width*3];
                fread(pixel, width*3, 1, fptr);
                fwrite(pixel, width*3, 1, ptr);
            }

            printf("The cropped image is generated in crop.bmp\n");
            break;

        case 2: // Left Crop
        {
            printf("Enter the crop percentage from left (0-100) : ");
            scanf("%d", &percentage);

            res = (width * percentage) / 100;
            int new_width = width - res;
            int row_size_bytes = new_width * 3;
            int padding = (4 - (row_size_bytes % 4)) % 4;
            int new_data_size = (row_size_bytes + padding) * height;

            fread(buffer, 138, 1, fptr);

            *(int*)&buffer[2] = 138 + new_data_size; 
            *(int*)&buffer[18] = new_width;
            *(int*)&buffer[34] = new_data_size;

            fwrite(buffer, 138, 1, ptr);

            for(int i = 0; i < height; i++)
            {
                // Start at Header + (Current Row * Old Width) + Left Skip Offset
                long row_start = 138 + (i * width * 3) + (res * 3);
                fseek(fptr, row_start, SEEK_SET);

                char pixel[row_size_bytes];
                fread(pixel, row_size_bytes, 1, fptr);
                fwrite(pixel, row_size_bytes, 1, ptr);

                unsigned char pad_byte = 0;
                for(int p = 0; p < padding; p++) 
                {
                    fwrite(&pad_byte, 1, 1, ptr);
                }
            }
            printf("The cropped image is generated in crop.bmp\n");
            break;
        }
        
        case 3: // Right Crop
        {
            printf("Enter the crop percentage from right (0-100) : ");
            scanf("%d", &percentage);

            res = (width * percentage) / 100;
            int new_width = width - res;
            int row_size_bytes = new_width * 3;
            int padding = (4 - (row_size_bytes % 4)) % 4;
            int new_data_size = (row_size_bytes + padding) * height;

            fread(buffer, 138, 1, fptr);

            *(int*)&buffer[2] = 138 + new_data_size; 
            *(int*)&buffer[18] = new_width;
            *(int*)&buffer[34] = new_data_size;

            fwrite(buffer, 138, 1, ptr);

            for(int i = 0; i < height; i++)
            {
                // Start at Header + (Current Row * Old Width)
                long row_start = 138 + (i * width * 3);
                fseek(fptr, row_start, SEEK_SET);

                char pixel[row_size_bytes];
                fread(pixel, row_size_bytes, 1, fptr);
                fwrite(pixel, row_size_bytes, 1, ptr);

                unsigned char pad_byte = 0;
                for(int p = 0; p < padding; p++) 
                {
                    fwrite(&pad_byte, 1, 1, ptr);
                }
            }
            printf("The cropped image is generated in crop.bmp\n");
            break;
        }

        case 4:
            printf("Enter the crop percentage from bottom (0-100) : ");
            scanf("%d",&percentage);

            res = (height * percentage)/100;
            fread(buffer, 138, 1, fptr);

            *(int*)&buffer[22] = height-res;

            fwrite(buffer, 138, 1, ptr);
            fseek(fptr, res*width*3, SEEK_CUR);

            for(int i=0; i<height-res; i++)
            {
                char pixel[width*3];
                fread(pixel, width*3, 1, fptr);
                fwrite(pixel, width*3, 1, ptr);
            }

            printf("The cropped image is generated in crop.bmp\n");
            break;

        default :
            printf("Invalid option. Enter the valid option\n");
            return failure;
    }

    return success;
}

status crop_rectangle(image *img, FILE *fptr)
{
    rewind(fptr);

    int width = img->width;
    int height = img->height;
    
    FILE *rptr = fopen("crop.bmp", "w");
    if(!rptr)
    {
        printf("File not opened \n");
        return failure;
    }
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    int top, bottom, left, right;
    printf("Enter crop percentage from top (0-100) : ");
    scanf("%d", &top);
    printf("Enter crop percentage from left (0-100) : ");
    scanf("%d", &left);
    printf("Enter crop percentage from right (0-100) : ");
    scanf("%d", &right);
    printf("Enter crop percentage from bottom (0-100) : ");
    scanf("%d", &bottom);
    printf("\033[1;33m---------------------------------------------------------------\033[0m\n");
    top = (height * top)/100;
    left = (width * left)/100;
    right = (width * right)/100;
    bottom = (height * bottom)/100;

    int new_width = width - left - right;
    int new_height = height - top - bottom;

    char header[138];
    fread(header, 138, 1, fptr);

    *(int*)&header[18] = new_width;
    *(int*)&header[22] = new_height;
    fwrite(header, 138, 1, rptr);
    //to crop bottom
    fseek(fptr, bottom*width*3, SEEK_CUR);

    //to crop top, left, right
    for(int i=0; i<height; i++)
    {
        //crop left
        fseek(fptr, left*3, SEEK_CUR);
        char pixel[new_width*3];
        fread(pixel, new_width*3, 1, fptr);
        fwrite(pixel, new_width*3, 1, rptr);

        //crop left
        fseek(fptr, right*3, SEEK_CUR);
    }
    printf("The cropped image is generated in crop.bmp\n");

    fclose(rptr);
    return success;
}