# Image Filter Simulation

## Compilation

```bash
g++ -IInclude main.cpp src/console.cpp src/filters.cpp -o app
```

This command requires `src/filters.cpp`, which is not currently present in this checkout. The filter implementation must be available there to compile and link the program.

## About

This program, written by **ABDULLAH ANWAR**, simulates applying different image filters to a generated 5×5 image. It generates and displays the original image, lets you choose a filter, applies convolution, and displays the filtered result.

Available filters:

- Average
- Sharpen
- Edge detection

## Running

After compiling, run the generated executable:

```bash
./app
```

On Windows, run `app.exe` from the command prompt or PowerShell.
