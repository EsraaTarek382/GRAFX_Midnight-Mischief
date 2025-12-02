# Required Assets for Midnight Mischief

This game relies on external 3D models (`.3ds`) and textures (`.bmp`). Since these files are not included in the repository, you must download or create them.

## ⚠️ Important: How to Find Compatible Models

Finding 3D models that work perfectly with legacy OpenGL loaders can be tricky. Here is a guide to ensure the models you download will load correctly:

### 1. File Format

- **Model**: Must be **`.3ds`** (3D Studio). `.obj`, `.fbx`, or `.blend` files will **NOT** work.
- **Texture**: Must be **`.bmp`** (Bitmap) or `.tga`. `.png` or `.jpg` are **NOT** supported by the current loader.

### 2. Texture Mapping Rules

The `.3ds` file contains the _names_ of the texture files it expects.

- **Same Folder**: Place the texture file in the **same folder** as the `.3ds` model.
- **Filename Match**: The texture filename on your disk must match the filename stored inside the `.3ds` file.
  - _Example_: If the model expects `wood.jpg` but you have `wood.bmp`, it won't load.
  - _Fix_: You may need to rename your texture or use a 3D tool (like Blender or Milkshape 3D) to re-export the `.3ds` file with the correct texture reference (pointing to a `.bmp`).
- **Power of 2**: Texture dimensions should ideally be powers of 2 (e.g., 256x256, 512x512) for compatibility.

### 3. Troubleshooting Textures

If a model loads but is black, white, or the wrong color:

1.  **Missing Texture**: The game can't find the texture file. Check the console output for errors.
2.  **Wrong Format**: Ensure the texture is a standard 24-bit `.bmp`.
3.  **Manual Override**: If you can't fix the model file, you can manually assign textures in the code (like we did for the Chair in `Level1.cpp`) using `setMaterialTexture`.

---

## Asset List & Paths

Place the files exactly in these paths:

### 1. Player Model

- **Path**: `assets/models/robot/robot.3ds`
- **Texture**: `assets/textures/robot_tex.bmp`

### 2. Level 1 (Living Room)

- **Sofa**: `assets/models/living_room/sofa.3ds`
- **Table**: `assets/models/living_room/table.3ds`
- **Chair**: `assets/models/chair1/Modern Chair of mine1.3ds` (Textures: `wood.bmp`, `fabric.bmp` in `assets/textures/`)
- **Battery**: `assets/models/collectibles/battery.3ds`
- **Key**: `assets/models/living_room/key.3ds`
- **Floor**: `assets/textures/floor_living.bmp`
- **Wall**: `assets/textures/wall_living.bmp`

### 3. Level 2 (Bedroom)

- **Bed**: `assets/models/bedroom/bed.3ds`
- **Desk**: `assets/models/bedroom/desk.3ds`
- **Toy**: `assets/models/bedroom/toy.3ds`
- **Gear**: `assets/models/collectibles/gear.3ds`
- **Toy Box**: `assets/models/bedroom/toybox.3ds`
- **Floor**: `assets/textures/floor_bedroom.bmp`
- **Wall**: `assets/textures/wall_bedroom.bmp`

### 4. Sounds (`.wav`)

- `assets/sounds/background.wav`
- `assets/sounds/collect.wav`
- `assets/sounds/win.wav`
- `assets/sounds/lose.wav`
- `assets/sounds/bump.wav`
- `assets/sounds/levelup.wav`

## Common Errors

### "Unknown DIB Error" or "Unknown DIP"

This error occurs when the game tries to load a `.bmp` texture that is not in a standard format.

- **Cause**: The BMP file might be 32-bit, compressed, or have a modern header that the legacy `glaux` loader doesn't understand.
- **Fix**: Open the BMP file in Microsoft Paint and save it as **24-bit Bitmap (.bmp)**. This usually fixes the header compatibility.
