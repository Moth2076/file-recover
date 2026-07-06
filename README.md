# file-recover
A file recovery tool in C++ to extract lost/deleted files from a .raw usb image by scanning byte by byte looking for unique file identifiers.

Files support: jpg, pdf, gif, png.

### Limitations:
Assumes contiguous unfragmented file that starts at a 512 byte block and may end anywhere.

### How to use:
Prerequisites: C++ compiler supporting atleast C++17

1. Clone the repo:
```bash
git clone https://github.com/moth2076/file-recover.git
cd file-recover
```
2. Compile source files:
```bash
g++ -std=c++17 main.cpp -o file-recover
```

3. Run and pass raw file as an command line argument:
```bash
./file-recover path/to/image.raw
```

### Improvements to be made:
1. Flexible Sector offsets: Support files starting from anywhere in the 512 byte block.
2. Support for fragmented files.
3. Extensive error handling.
4. Extend to more file signatures.