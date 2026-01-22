# Script to convert .ttf to .h
input_file = "Orbitron-Bold.ttf"
output_file = "FontData.h"

try:
    with open(input_file, "rb") as f:
        data = f.read()
except FileNotFoundError:
    print(f"Error: Could not find {input_file}")
    exit()

with open(output_file, "w") as f:
    f.write("#pragma once\n\n")
    f.write(f"const unsigned int font_length = {len(data)};\n")
    f.write("const unsigned char font_data[] = {")

    for i, byte in enumerate(data):
        if i % 12 == 0:
            f.write("\n    ")
        f.write(f"0x{byte:02x}, ")

    f.write("\n};\n")

print(f"Success! Created {output_file}")
