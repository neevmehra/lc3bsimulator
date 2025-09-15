
# LC-3b Simulator (Lab 2)

This repo contains my LC-3b microarchitecture simulator for UT ECE Lab 2 (`lc3bsim2.c`), plus a comprehensive sanity test program (`lab2_sanity.asm`) and helper docs.

## Repo Layout
```
.
├── lc3bsim2.c             # Simulator implementation
├── lab2_sanity.asm        # One-file ISA test program (covers edge cases)
├── README.md              # You are here
├── README_TESTING.md      # Step-by-step expected states for the sanity test
└── .gitignore
```

## Build
Use a modern C compiler. On Linux/macOS:
```bash
# compile
gcc -std=c99 -O2 -o simulate lc3bsim2.c
# if you see linker errors about math, add -lm
# gcc -std=c99 -O2 -o simulate lc3bsim2.c -lm
```

## Run the Sanity Test
Assemble the test with your course assembler, then simulate.
```bash
# assemble test (produces a file like "isaprogram")
./assembler.linux lab2_sanity.asm

# run
./simulate isaprogram
```
Inside the simulator shell:
```
LC-3b-SIM> run 1   # step one instruction
LC-3b-SIM> rdump   # inspect PC, registers, CCs
```

See **README_TESTING.md** for expected checkpoints (e.g., LEA must not set CCs, LDB sign-extends 0x80 to 0xFF80, SHF LSHF/RSHFL/RSHFA behaviors, JSR saving PC† in R7, TRAP x25 halting via vector 0).

## Grading/Autograder Notes
- Use **PC†** (incremented PC) as base for PC-relative ops.
- Shift word offsets/PC offsets by **1** where required.
- **LEA does not set CCs**; stores do not set CCs.
- Sign-extend immediates properly: imm5 (ADD/AND/XOR), boffset6 (byte ops), etc.
- For SHF LSHF, cast to unsigned before shifting to avoid UB.

## Troubleshooting
- If the shell exits immediately: you probably set PC to 0 (that’s expected on TRAP x25 using a zeroed vector table).
- If `BR` seems wrong: Make sure you used **N/Z/P flags as bits** and combined them correctly against the instruction’s nzp mask.
- If loads/stores are off by two: double-check shifting of **woff6** and **PCoffset**.

## License
MIT (or course submission policy).
