# CWMB

CWMB parses *Square Enix*'s default `.wmb` undocumented binary file format, intended purely as a data analysis tool.

## Features 
- WMB magic number check *(file verification)*
- Build date info *(Cannot confirm what the date means though)*
- Flag info *(Rather useless, no point explaining)*

- Box info:
    - Minimum X, Y, and Z coords
    - Maximum X, Y, and Z coords

- Bone info:
    - Bone offset *(what byte defines where the bone info starts)*
    - Bone count 
    - Bone translation offset *(which byte defines the translation data affecting the bones)*
    - Bone translate size *(the amount of data in the translation data)*

- Vertex info:
    - Vertex group offset *(which byte vertex groups start at)*
    - Vertex group count

- Batch(es) info:
    - Batch(es) offset *(defines where batch info starts)*
    - batch(es) count

- LODs (**L**evels **o**f **D**etail) info:
    - LOD(s) offset *(where LOD(s) start)*
    - LOD(s) count

- Mesh materials info:
    - Mesh materials offset *(where mesh material data starts)*
    - Mesh materials count


## Installation

```bash
git clone https://github.com/lewislint/cwmb
cd cwmb
gcc -O3 parser.c -o cwmb
```

## Usage

You can execute `cwmb` like this:
```bash
./cwmb /path/to/file.wmb
```

This will then attempt to parse your provided `.wmb` file and print information about said file.

## Limitations

CWMB is in current development, and is not a fully functional program yet, and is only so far capable of reading a portion of a `.wmb` header -- nowhere *near* a full file yet.
Development may be slow, as I am a sole developer.

## Current Goals

- Finish parsing the header
- Store debug data / output in a defined file for later viewing
- Comparisons between 2 different `.wmb` files
- Begin parsing content

