# SAMC21J18A Xplained Pro --- Linux Build and Flash User Manual

## 1. Purpose

This manual explains how to build firmware for the **ATSAMC21J18A**
microcontroller using the Atmel Start/GCC project, and how to program
the resulting firmware using a SEGGER J-Link probe over SWD.

The workflow uses these commands:

``` bash
make clean && make
/opt/SEGGER/JLink/JLinkExe -device ATSAMC21J18A -if SWD -speed 4000 -CommanderScript flash.jlink
```

Run the commands from the directory containing the project's `Makefile`
and `flash.jlink` file. In the example project, this is typically the
`gcc` directory.

## 2. Prerequisites

Before building or programming, check that:

-   The SAM C21 Xplained Pro board is connected and powered as intended.
-   The J-Link probe is connected to the target's SWD interface.
-   The Linux machine can access the J-Link probe.
-   The ARM GNU toolchain and `make` are installed.
-   The project contains a valid GCC `Makefile`.
-   `flash.jlink` exists in the directory from which the J-Link command
    will be run.
-   The device selection matches the actual MCU: `ATSAMC21J18A`.

Useful checks:

``` bash
pwd
ls
which make
arm-none-eabi-gcc --version
/opt/SEGGER/JLink/JLinkExe
```

The final command starts J-Link Commander; exit it with `q` if it opens
interactively.

## 3. Build the firmware

### Command

``` bash
make clean && make
```

### What each part means

  -----------------------------------------------------------------------
  Part                                Explanation
  ----------------------------------- -----------------------------------
  `make`                              Runs build instructions defined in
                                      the `Makefile`.

  `clean`                             Runs the Makefile's `clean` target,
                                      normally removing generated object
                                      files and previous build outputs.

  `&&`                                Shell operator: run the command on
                                      the right only if the command on
                                      the left succeeds.

  second `make`                       Starts a fresh build after
                                      cleaning.
  -----------------------------------------------------------------------

### Why use `make clean && make`?

During development, source files and compiler options change. Old object
files can otherwise remain in the build directory. Cleaning first helps
ensure that the project is rebuilt from its source files.

The `&&` is important: if `make clean` fails, the build command will not
run. If compilation or linking fails, the shell reports the failure and
you should not proceed to flash an old or incomplete output.

### Typical build stages

The exact sequence depends on the project's Makefile, but an embedded
GCC build commonly performs:

1.  **Compile:** converts each C source file into an object file (`.o`).
2.  **Assemble:** converts assembly source into object code (often
    invoked internally by the compiler driver).
3.  **Link:** combines object files, startup code, libraries and the
    linker script to create an ELF executable.
4.  **Post-build conversion:** may create HEX or BIN files from the ELF
    if the Makefile defines those steps.

Common output files include:

  -----------------------------------------------------------------------
  File                                Purpose
  ----------------------------------- -----------------------------------
  `.o`                                Object file produced from a source
                                      file.

  `.elf`                              Executable with program sections
                                      and debugging information; commonly
                                      used by J-Link.

  `.hex`                              Intel HEX representation of the
                                      firmware image.

  `.bin`                              Raw binary firmware image.

  `.lss`                              Disassembly listing, if generated
                                      by the Makefile.
  -----------------------------------------------------------------------

The actual filenames are determined by the project configuration. Do not
assume a file was generated merely because it is listed here.

### Check the build result

After a successful build, inspect the output directory:

``` bash
ls -lh
```

If your project generates `AtmelStart.elf`, verify it:

``` bash
ls -lh AtmelStart.elf
```

You can inspect the ELF file type with:

``` bash
file AtmelStart.elf
```

If your build generates a differently named ELF, use that exact filename
in the J-Link script.

## 4. J-Link programming

### Command

``` bash
/opt/SEGGER/JLink/JLinkExe -device ATSAMC21J18A -if SWD -speed 4000 -CommanderScript flash.jlink
```

This launches SEGGER J-Link Commander with the target and connection
settings supplied on the command line, then executes the commands in
`flash.jlink`.

### Explanation of the options

  -----------------------------------------------------------------------
  Option                              Explanation
  ----------------------------------- -----------------------------------
  `/opt/SEGGER/JLink/JLinkExe`        Full path to the J-Link Commander
                                      executable.

  `-device ATSAMC21J18A`              Selects the target MCU so J-Link
                                      uses the appropriate device
                                      definition.

  `-if SWD`                           Selects Serial Wire Debug as the
                                      target debug interface.

  `-speed 4000`                       Sets the SWD communication speed to
                                      4000 kHz (4 MHz). If connection is
                                      unreliable, try a lower speed such
                                      as 1000 kHz.

  `-CommanderScript flash.jlink`      Runs the J-Link Commander commands
                                      stored in `flash.jlink`.
  -----------------------------------------------------------------------

The `flash.jlink` path is relative to the current working directory. Run
the command from the directory containing that file, or provide its
absolute path.

## 5. J-Link Commander script

A typical `flash.jlink` file for this project is:

``` text
r
h
loadfile AtmelStart.elf
g
q
```

Use the actual ELF filename produced by your Makefile. For example, if
the output is `atmel_start.elf`, change the `loadfile` line to:

``` text
loadfile atmel_start.elf
```

### Explanation of each script command

  -----------------------------------------------------------------------
  J-Link command                      Explanation
  ----------------------------------- -----------------------------------
  `r`                                 Resets the target MCU.

  `h`                                 Halts the CPU.

  `loadfile AtmelStart.elf`           Loads the specified firmware file
                                      into the target. J-Link programs
                                      the applicable flash contents from
                                      the ELF file.

  `g`                                 Starts or resumes target execution.

  `q`                                 Exits J-Link Commander.
  -----------------------------------------------------------------------

The order matters: reset and halt the target, program the firmware,
start execution, and then exit the Commander session.

### Create or inspect the script

To create the file from the terminal:

``` bash
cat > flash.jlink << 'EOF'
r
h
loadfile AtmelStart.elf
g
q
EOF
```

The closing `EOF` must be typed by itself on a new line. It is the
shell's heredoc terminator; it is not part of the J-Link script.

Inspect the file:

``` bash
cat flash.jlink
```

## 6. Complete build-and-flash procedure

Open a terminal and change to the directory containing the project's
Makefile and flash script. For example:

``` bash
cd ~/Downloads/"My Project"/gcc
```

Then follow these steps:

### Step 1 --- Build

``` bash
make clean && make
```

Wait for the command to finish. Resolve any compiler or linker errors
before continuing.

### Step 2 --- Confirm the ELF exists

``` bash
ls -lh AtmelStart.elf
```

If the file has another name, use that name in `flash.jlink`.

### Step 3 --- Program and run

``` bash
/opt/SEGGER/JLink/JLinkExe -device ATSAMC21J18A -if SWD -speed 4000 -CommanderScript flash.jlink
```

### Step 4 --- Check the result

Look for J-Link messages indicating that the target was connected and
the file was downloaded/programmed successfully. Confirm that the
application behaves as expected on the board.

## 7. Troubleshooting

### `make: command not found`

Install the build tools:

``` bash
sudo apt update
sudo apt install build-essential
```

### `arm-none-eabi-gcc: command not found`

Install the ARM embedded GCC toolchain if it is not already installed:

``` bash
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi
```

### `No rule to make target 'clean'`

You may not be in the project directory, or the Makefile may not define
a `clean` target.

Check:

``` bash
pwd
ls -l Makefile
grep -n 'clean:' Makefile
```

### ELF file not found

Check which ELF file the build generated:

``` bash
find . -maxdepth 3 -type f -name '*.elf'
```

Update the `loadfile` line in `flash.jlink` to match the actual file and
path.

### J-Link executable not found

Check the configured path:

``` bash
ls -l /opt/SEGGER/JLink/JLinkExe
```

If J-Link is installed elsewhere, use the actual executable path.

### Cannot connect to target

Check that:

-   The board and J-Link are connected correctly.
-   Target ground is common with the debug probe.
-   SWDIO and SWCLK are connected to the correct SWD signals.
-   The target is powered and its target-voltage reference is available
    to J-Link.
-   The selected device is `ATSAMC21J18A`.
-   No other application is holding the J-Link probe.

If the connection is unstable, reduce the SWD speed, for example:

``` bash
/opt/SEGGER/JLink/JLinkExe -device ATSAMC21J18A -if SWD -speed 1000 -CommanderScript flash.jlink
```

### Flashing fails

Read the complete J-Link output. Confirm the ELF is valid and was built
for the selected target. Do not assume that a successful compilation
means programming succeeded.

## 8. Useful development commands

  -----------------------------------------------------------------------
  Command                             Use
  ----------------------------------- -----------------------------------
  `pwd`                               Show the current directory.

  `ls -lh`                            List files and sizes.

  `make`                              Build the project.

  `make clean`                        Remove outputs defined by the
                                      Makefile's clean target.

  `make clean && make`                Clean and rebuild.

  `cat flash.jlink`                   Display the J-Link script.

  `git status`                        Show modified and staged Git files.

  `git add <file>`                    Stage a file for the next commit.

  `git commit -m "message"`           Create a local Git commit.

  `git push`                          Push commits to the configured
                                      remote branch.
  -----------------------------------------------------------------------

## 9. Quick reference

From the project `gcc` directory:

``` bash
# Clean and build
make clean && make

# Program the ATSAMC21J18A and run the application
/opt/SEGGER/JLink/JLinkExe -device ATSAMC21J18A -if SWD -speed 4000 -CommanderScript flash.jlink
```

**Important:** Build first and confirm the ELF filename matches the
`loadfile` command in `flash.jlink`. Only treat the operation as
successful after J-Link reports successful programming and the target
application runs as expected.
