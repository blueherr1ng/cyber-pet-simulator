from PIL import Image

def image_to_array(image_path, array_name):
    img = Image.open(image_path).convert('1')
    width, height = img.size
    print(f"//Sprite: {array_name} ({width}x{height})")
    print(f"const unsigned char {array_name}[] = {{")

    current_byte = 0
    bit_count = 0
    total_bytes = 0

    for y in range(height):
        for x in range(width):
            pixel = img.getpixel((x,y))
            bit = 1 if pixel == 0 else 0

            current_byte = (current_byte<<1)|bit
            bit_count+=1

            if bit_count == 8:
                print(f"0x{current_byte:02X}, ", end="")
                current_byte = 0
                bit_count = 0
                total_bytes += 1

                if total_bytes %12 == 0:
                    print()

    print("\n};")