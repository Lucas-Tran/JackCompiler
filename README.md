# JackCompiler

Compile a Jack program to Nand2Tetris VM code, then run it in the browser. Start
with `Seven`: it needs no keyboard input and prints `7` on the emulator screen.

## 1. Build the compiler

From the repository root, use a C++20 compiler and standard library:

```sh
mkdir -p build
c++ -std=c++20 main.cpp assembler.cpp virtual_machine.cpp jack_tokenizer.cpp \
  compilation_engine.cpp symbol_table.cpp vm_writer.cpp -o build/JackCompiler
```

Alternatively, with CMake **4.3 or newer** and Make or Ninja, run
`cmake -S . -B build` followed by `cmake --build build --target JackCompiler`.

## 2. Choose and compile one example

Each subdirectory of [JackSource](./JackSource/) is a separate program. Set
`program` to `Seven`, `Average`, `ComplexArrays`, `ConvertToBin`, `Pong`, or `Square`:

```sh
program=Seven
./build/JackCompiler "JackSource/$program" "build/$program-vm"
ls "build/$program-vm"
```

For `Seven`, the result is `build/Seven-vm/Main.vm`. For `Square`, the same
command with `program=Square` produces `Main.vm`, `Square.vm`, and `SquareGame.vm`.
Choose the **program folder**, not the whole `JackSource` directory: the compiler
does not search subdirectories. The output folder must **not already exist**.
To repeat a build, choose a fresh output folder.

Directory mode is recommended even for `Seven` because it gives the emulator
the `.vm` filenames it expects. To compile just one file for inspection, use
`./build/JackCompiler JackSource/Seven/Main.jack`; this writes VM text to
`Main.out` in the current working directory.

## 3. Run the VM code

1. Open the [Nand2Tetris VM Emulator](https://nand2tetris.github.io/web-ide/vm/#close).
2. In **VM Code**, click the folder icon, then **Select local file**. In the
   system picker, choose the **generated output folder** (for example,
   `build/Seven-vm`) and confirm. Do not select the Jack source folder. Loading
   the output folder keeps all classes of a program such as `Pong` together.
3. Click **Run** (⏩) in **VM Code**. For `Seven`, look for `7` in the **Screen**
   panel. To follow individual VM instructions instead, use the single-step
   arrow. The emulator runs the VM code directly; no assembly step is needed.
