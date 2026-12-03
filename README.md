# LSB-Image-Steganography
Implementation of LSB (Least Significant Bit) Image Steganography in C to hide secret messages inside BMP image files and retrieve them without significantly affecting the original image.

# Features
- Encode secret files into BMP image files.
- Decode and retrieve hidden files from stego images.
- Preserves the original image format.
- Uses LSB technique for hiding data.

# Technologies Used
- Programming Language: C
- Concepts: Pointers, File Handling, Bitwise Operations
- File Format: BMP

# Usage
- Encoding :
./a.out -e source.bmp secret_file stego.bmp
 -This embeds the secret file into the source BMP image and generates a stego image.

- Decoding :
./a.out -d stego.bmp
 -This extracts the hidden file from the stego image.

# Note
- A valid BMP image file must be provided as the source image.
- The secret file can be of different formats.
- The source image must have sufficient capacity to store the secret file.
