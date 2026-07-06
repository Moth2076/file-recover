#include"libraries.h"
#include<iostream>
#include"headcheck.h"
#include"endcheck.h"

using namespace std;

map<string, int> count = {{".jpg", 0}, {".pdf", 0}, {".png", 0}, {".zip", 0},
                            {".gif", 0}};

int main(int argc, char *argv[])
{
    // file opening/ error checks
    if (argc != 2)
    {
        cout << "Correct usage: recover filename.raw\n";
        return 1;
    }

    ifstream card(argv[1], ios::binary);
    if (!card.is_open())
    {
        cout << "Error: can't open" << argv[1] << "for reading\n";
        return 1;
    }
    
    ofstream file; // recovered file (.jpg/ .pdf etc)
    uint8_t buffer[512];

    string ext; // extension
    bool writing = false;

    // read input .raw 512 bytes at a time
    while(card.read((char*) (buffer), 512))
    {
        if (jpg_header(buffer, ext) || (pdf_header(buffer, ext))
        || (png_header(buffer, ext)) || (zip_header(buffer, ext))
        || (gif_header(buffer, ext)))
        {
            // if previously recovered file still open
            if (file.is_open()) file.close();

            // set formatted string name using stringstream
            // format is like 001.jpg
            stringstream name;
            name << setw(3) << setfill('0') << count[ext]++ << ext;

            // open file for writing in file folder
            file.open("files/" + name.str(), ios::binary);
            
            if (!file.is_open())
            {
                cout << "Error: file can't be opened\n";
                return 1;
            }
            writing = true;
        }

        if (writing == true)
        {
            int end_i = 512;
            bool end_found = false;

            if (ext == ".pdf")
                pdf_end_check(buffer, end_found, end_i);

            else if (ext == ".jpg")
                jpg_end_check(buffer, end_found, end_i);

            else if (ext == ".png")
                png_end_check(buffer, end_found, end_i);

            else if (ext == ".zip")
                zip_end_check(buffer, end_found, end_i);

            else if (ext == ".gif")
                gif_end_check(buffer, end_found, end_i);

            if (end_found == true)
            {
                file.write((char*) (buffer), end_i);
                file.close();
                writing = false;
            }
            else file.write((char*) (buffer), 512);
        }
    }

    if (file.is_open())
        file.close();
    card.close();
    cout << "Recovered: \n" << count[".jpg"] << " jpgs\n";
    cout << count[".pdf"] << " pdfs\n";
    cout << count[".png"] << " pngs\n";
    cout << count[".zip"] << " zips\n";
    cout << count[".gif"] << " gifs\n";

}