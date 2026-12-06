# L.U.M FLASHER V1

Web flasher for the M5StickC Plus2 plus a "Hello World" test firmware.

```
LUM-FLASHER-V1/
├── index.html                  ← the flasher website
├── manifest.json               ← tells the website which .bin to flash
├── firmware/                   ← put your compiled .bin here
└── firmware-source/
    └── hello_world/
        └── hello_world.ino     ← the Stick program (Arduino)
```

## 1. Compile the Hello World firmware

1. Install **Arduino IDE 2**.
2. *File → Preferences → Additional boards manager URLs*, add:
   `https://static-cdn.m5stack.com/resource/arduino/package_m5stack_index.json`
3. *Tools → Board → Boards Manager*: install **M5Stack**.
4. *Tools → Manage Libraries*: install **M5Unified** (accept its dependencies).
5. Open `firmware-source/hello_world/hello_world.ino`.
6. *Tools → Board → M5Stack → M5StickCPlus2*.
7. *Sketch → Export Compiled Binary*.
   This creates a `build/` folder next to the sketch.
8. Find the file ending in **`.ino.merged.bin`**, rename it to
   `hello_world.merged.bin`, and copy it into the `firmware/` folder.

(Optional: plug in the Stick and click *Upload* in Arduino IDE first to check that
the sketch works.)

### No `.merged.bin` file?
Older board packages only make separate files. Copy them into `firmware/` and
change `manifest.json` to:

```json
"parts": [
  { "path": "firmware/hello_world.ino.bootloader.bin", "offset": 4096 },
  { "path": "firmware/hello_world.ino.partitions.bin", "offset": 32768 },
  { "path": "firmware/boot_app0.bin",                  "offset": 57344 },
  { "path": "firmware/hello_world.ino.bin",            "offset": 65536 }
]
```
(`boot_app0.bin` is in the Arduino ESP32 core folder under `tools/partitions/`.)

## 2. Put the website online (needs HTTPS)

Web Serial only works over `https://` or `http://localhost`. It does not work
if you double-click `index.html`.

**Test locally:** in the `LUM-FLASHER-V1` folder run
`python -m http.server 8000`, then open `http://localhost:8000` in Chrome.

**Free hosting with GitHub Pages:**
1. Create a GitHub repository and upload everything in this folder.
2. *Settings → Pages → Deploy from branch → main / root*.
3. Your flasher is now at `https://<username>.github.io/<repo>/`.

## 3. Flash

Open the page in **Chrome / Edge / Opera** on a computer. Plug in the Stick,
tick **Erase first** if you want, and click **CONNECT & FLASH**.

## Updating the firmware later
Replace the `.bin` in `firmware/` and increase `"version"` in `manifest.json`.
