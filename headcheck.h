#include <cstdint>
#include <string>
using namespace std;

bool jpg_header(uint8_t buffer[], string& ext)
{
    if ((buffer[0] == 0xFF) && (buffer[1] == 0xD8) &&
        (buffer[2] == 0xFF) && ((buffer[3] & 0xF0) == 0xE0))
    {
        ext = ".jpg";
        return true;
    }
    return false;
}


bool pdf_header(uint8_t buffer[], string& ext)
{
    if (buffer[0] == 0x25 && buffer[1] == 0x50 && buffer[2] == 0x44
        && buffer[3] == 0x46 && buffer[4] == 0x2D)
    {
        ext = ".pdf";
        return true;
    }
    return false;
}

bool png_header(uint8_t buffer[], string& ext)
{
    if (buffer[0] == 0x89 && buffer[1] == 0x50 && buffer[2] == 0x4E
        && buffer[3] == 0x47 && buffer[4] == 0x0D && buffer[5] == 0x0A
        && buffer[6] == 0x1A && buffer[7] == 0x0A)
    {
        ext = ".png";
        return true;
    }
    return false;
}

bool zip_header(uint8_t buffer[], string& ext)
{
    if ((buffer[0] == 0x50) && (buffer[1] == 0x4B) &&
        (buffer[2] == 0x03) && (buffer[3] == 0x04))
    {
        ext = ".zip";
        return true;
    }
    return false;
}

bool gif_header(uint8_t buffer[], string& ext)
{
    if (buffer[0] == 0x47 && buffer[1] == 0x49 && buffer[2] == 0x46
        && buffer[3] == 0x38 && ((buffer[4] == 0x37) || (buffer[4] == 0x39))
        && buffer[5] == 0x61)
    {
        ext = ".gif";
        return true;
    }
    return false;
}