#include <cstdint>
using namespace std;

void jpg_end_check(uint8_t buffer[], bool &end_found, int &end_i)
{
    for (int i = 0; i < 511; i++)
    {
        if (buffer[i] == 0xFF && buffer[i + 1] == 0xD9)
        {
            end_i = i + 2;
            end_found = true;
            break;
        }
    }
}

void pdf_end_check(uint8_t buffer[], bool &end_found, int &end_i)
{
    for (int i = 0; i < 508; i++)
    {
        if (buffer[i] == 0x25 && buffer[i + 1] == 0x45 && buffer[i + 2] == 0x4F &&
            buffer[i + 3] == 0x46)
        {
            end_i = i + 4;
            end_found = true;
            break;
        }
    }
}

void png_end_check(uint8_t buffer[], bool &end_found, int &end_i)
{
    for (int i = 0; i < 512 - 7; i++)
    {
        if (buffer[i] == 0x49 && buffer[i + 1] == 0x45 && buffer[i + 2] == 0x4E &&
            buffer[i + 3] == 0x44 && buffer[i + 4] == 0xAE && buffer[i + 5] == 0x42
            && buffer[i+6] == 0x60 && buffer[i+7] == 0x82)
        {
            end_i = i + 8;
            end_found = true;
            break;
        }
    }
}

void zip_end_check(uint8_t buffer[], bool &end_found, int &end_i)
{
    for (int i = 0; i < 508; i++)
    {
        if (buffer[i] == 0x50 && buffer[i + 1] == 0x4B && buffer[i + 2] == 0x05 &&
            buffer[i + 3] == 0x06)
        {
            end_i = i + 4;
            end_found = true;
            break;
        }
    }
}

void gif_end_check(uint8_t buffer[], bool &end_found, int &end_i)
{
    for (int i = 0; i < 512; i++)
    {
        if (buffer[i] == 0x3B)
        {
            end_i = i + 1;
            end_found = true;
            break;
        }
    }
}