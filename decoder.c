#include <stdio.h>

int main()
{
    FILE *file = fopen("secret.bmp", "rb");
    unsigned char header[14];
    size_t bytes_read = fread(header, 1, 14, file);
    unsigned long offset = (unsigned long)header[10] |
                           (unsigned long)header[11] << 8 | 
                           (unsigned long)header[12] << 16 |
                           (unsigned long)header[13] << 24;

    fseek(file, (long)offset, SEEK_SET);
    unsigned char group[4];
    while (1)
    {
        unsigned char symbol = 0;
        for (int i = 0; i < 8; i++)
        {
            bytes_read = fread(group, 1, 4, file);
            if (bytes_read != 4)
            {
                fprintf(stderr, "Файл закончился до конца сообщения\n");
                fclose(file);
                return 1;
            }
            unsigned char bit = group[0] & 1;
            symbol = symbol << 1 | bit;
        }
        if (symbol == 0)
            break;
        putchar(symbol);
    }
    printf("\n");
    fclose(file);
    return 0;
}