# FileSorter (C++17)

A small command-line utility that automatically sorts files in the Downloads folder (or any specified folder) into categories by file extension.

## Problem

Every week, the `Downloads` folder accumulates 50–150 files: PDFs, images, archives, installers, videos. Sorting them manually takes 5–10 minutes and risks overwriting files with the same name.

## Solution

A C++17 console tool `sorter.exe`. No IDE required — run it by double-clicking `run.bat` or from the terminal.

## Before / After (Time Measurement)

| Process | Manual | With Tool |
|---|---|---|
| Sort 100 files in Downloads | ~7 min (420 s) | ~0.8 s |
| Name conflicts | manual, risk of overwrite | auto-renamed: `name_1.ext` |
| Unknown formats | left in the pile | untouched |

**Speedup:** ~500x.

## Edge Cases Handled

- **File already exists in target folder** → not overwritten, gets suffix `_1`, `_2`, ...
- **Empty folder** → prints summary (0 moved), does not crash.
- **File locked by another process** → exception is caught, error printed, other files still processed.
- **Folder does not exist** → error message, exit code 1.
- **Nested subfolders** → ignored (only top-level files are processed).
- **Unknown extension** → file stays where it is.

## Data Safety

The program **never deletes** files. On name conflict it creates a renamed copy. Access errors are logged but do not stop processing.

## Build

Requirements: Windows 10/11, `g++` (MinGW-w64) in PATH.

```cmd
build.bat
