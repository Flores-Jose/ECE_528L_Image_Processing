"""Convert an image (JPG, PNG, BMP, ...) into a C array for ST7735_DrawBitmap().

Produces the same pixel format as Valvano's BmpConvert16.exe:
  - 16 bits per pixel: (blue5 << 11) | (green6 << 5) | red5
    (BGR order, matching ST7735_InitR(INITR_REDTAB))
  - rows stored bottom to top, left to right (standard .bmp order)

Unlike BmpConvert16.exe, any image format and size is accepted: the image is
scaled down (keeping its aspect ratio) to fit within the maximum size.

Usage:
    python image_to_st7735.py <image> <name> <project_dir> [max_width] [max_height]

Example:
    python image_to_st7735.py ../img/cat.jpg cat ../ece528L_image_processing/Image_Processing 128 142

Writes:
    <project_dir>/src/<name>.c   const uint16_t <name>[] = {...};
    <project_dir>/inc/<name>.h   extern declaration and <NAME>_WIDTH / <NAME>_HEIGHT
    <name>_preview.png           (current folder) what the LCD will show, for checking

Requires Pillow (pip install pillow).
"""
import os
import sys

from PIL import Image

NUMBERS_PER_LINE = 16


def to_bgr565(red, green, blue):
    # Same formula as BmpConvert.cpp
    return ((blue & 0xF8) << 8) | ((green & 0xFC) << 3) | ((red & 0xF8) >> 3)


def from_bgr565(color):
    # Inverse conversion, used only for the preview image
    blue = (color >> 11) & 0x1F
    green = (color >> 5) & 0x3F
    red = color & 0x1F
    return (red << 3 | red >> 2, green << 2 | green >> 4, blue << 3 | blue >> 2)


def main():
    if len(sys.argv) not in (4, 6):
        print(__doc__)
        sys.exit(1)

    image_path, name, project_dir = sys.argv[1], sys.argv[2], sys.argv[3]
    max_width = int(sys.argv[4]) if len(sys.argv) == 6 else 128
    max_height = int(sys.argv[5]) if len(sys.argv) == 6 else 160

    if not name.isidentifier():
        sys.exit(f"'{name}' is not a valid C identifier")

    image = Image.open(image_path).convert("RGB")
    original_size = image.size

    # Scale down to fit, keeping the aspect ratio
    scale = min(max_width / image.width, max_height / image.height, 1.0)
    width = max(1, round(image.width * scale))
    height = max(1, round(image.height * scale))
    image = image.resize((width, height), Image.LANCZOS)

    # Convert pixels, bottom row first
    pixels = image.load()
    data = []
    for y in range(height - 1, -1, -1):
        for x in range(width):
            data.append(to_bgr565(*pixels[x, y]))

    upper = name.upper()
    base = os.path.basename(image_path)

    # ---- .c file
    lines = [
        f"// {name}.c",
        f"// Image converted from {base} ({original_size[0]} x {original_size[1]}) by image_to_st7735.py",
        f"// {width} x {height} pixels, 16-bit BGR565, rows stored bottom to top",
        f"// Draw with: ST7735_DrawBitmap(x, y, {name}, {upper}_WIDTH, {upper}_HEIGHT);",
        f"// where (x, y) is the bottom-left corner of the image",
        "",
        "#include <stdint.h>",
        f'#include "../inc/{name}.h"',
        "",
        f"const uint16_t {name}[{upper}_WIDTH * {upper}_HEIGHT] = {{",
    ]
    for i in range(0, len(data), NUMBERS_PER_LINE):
        chunk = data[i:i + NUMBERS_PER_LINE]
        lines.append(" " + " ".join(f"0x{c:04X}," for c in chunk))
    lines.append("};")
    lines.append("")

    c_path = os.path.join(project_dir, "src", f"{name}.c")
    with open(c_path, "w", newline="\r\n") as f:
        f.write("\n".join(lines))

    # ---- .h file
    guard = f"INC_{upper}_H_"
    header = f"""// {name}.h
// Image converted from {base} by image_to_st7735.py
// {width} x {height} pixels, 16-bit BGR565, rows stored bottom to top

#ifndef {guard}
#define {guard}

#include <stdint.h>

#define {upper}_WIDTH       {width}
#define {upper}_HEIGHT      {height}

extern const uint16_t {name}[{upper}_WIDTH * {upper}_HEIGHT];

#endif /* {guard} */
"""
    h_path = os.path.join(project_dir, "inc", f"{name}.h")
    with open(h_path, "w", newline="\r\n") as f:
        f.write(header)

    # ---- preview: decode the array back into an image
    preview = Image.new("RGB", (width, height))
    i = 0
    for y in range(height - 1, -1, -1):
        for x in range(width):
            preview.putpixel((x, y), from_bgr565(data[i]))
            i += 1
    preview_path = f"{name}_preview.png"
    preview.save(preview_path)

    print(f"{base}: {original_size[0]} x {original_size[1]} -> {width} x {height}")
    print(f"{len(data)} pixels, {len(data) * 2} bytes of flash")
    print(f"wrote {c_path}")
    print(f"wrote {h_path}")
    print(f"wrote {preview_path}")


if __name__ == "__main__":
    main()
