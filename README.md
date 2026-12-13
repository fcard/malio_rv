# Mario in RARS (RISC-V Simulator)

<img width="1918" height="1022" alt="image" src="https://github.com/user-attachments/assets/f3e1a055-5cf2-4881-ac55-9fbfd2230867" />

A small game screen that can run on RARS that emulates a tiny portion of the original super mario bros. NES game (to an extent)

## Instructions

Compile with:

```
gcc -E main.asm.h -o main.asm
```

Run it with RARS, the RISC-V simulator, with the Bitmap Display tool set at 256x256 resolution (or 512x512 with pixel width/height 2, or 1024x1024 with pixel width/height 4) and the Keyboard MMIO Simulator tool.
With both connected, start the game, and press keys on the Keyboard MMIO to send inputs to the game.

Controls:

* a - move left
* d - move right
* j - fireball
* k - jump
* shift + a / d - run
