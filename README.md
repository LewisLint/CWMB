# CWMB

CWMB parses *Square Enix*'s default `.wmb` undocumented binary file format, intended purely as a data analysis tool.

## Features 
- WMB magic number check *(file verification)*
- Build date info *(Cannot confirm what the date means though)*
- Flag info *(still cannot confirm)*

- Box info:
    - Minimum X, Y, and Z coords
    - Maximum X, Y, and Z coords

- Bone info:
    - Bone offset *(what byte corresponds to the start of the Bone data)*
    - Bone count *(number of Bones in your model displayed as an integer)*
    - Bone translation offset
    - Bone translate size *(size, in bytes, of the amount of Bone translation data existing after the defined offset)*

- Vertex info:
    - Vertex group offset
    - Vertex group count

- Mesh array info:
    - Mesh array offset
    - Mesh array count

- Batch(es) info:
    - Batch(es) offset 
    - batch(es) count

- LoDs (**L**evels **o**f **D**etail) info:
    - LoD(s) offset 
    - LoD(s) count

- Collision Tree Nodes info:
    - Collision Tree Node(s) offset
    - Collision Tree Node(s) count
    *(Note: this may be entirely useless to some users, as* Square Enix *doesn't necessarily use Collision Trees in character models.)*

- Bone Map info:
    - Bone Map offset
    - Bone Map count

- Bone Set info:
    - Bone Set offset
    - Bone set count

- Material info:
    - Material array offset
    - Material count

- Mesh Group info:
    - Mesh group array offset
    - Mesh group count

- Mesh materials info:
    - Mesh materials offset *(where mesh material data starts)*
    - Mesh materials count

- World Data array:
    - World Data array offset
    - World Data array count
    *(Note: I am not sure what World Data Arrays are in this context, nor do other* `.wmb` *parsers out there, as the* `.wmb` *file format is undocumented)*

- Eight Unknown Bytes:
    - There are just eight random unknown bytes at the end of the header (bytes 136-144), which are not defined anywhere, and their uses are not defined anywhere. I do not expect to elaborate on these until they are discovered, just know that this will serve as the end of the header.

## Installation

```bash
git clone https://github.com/lewislint/cwmb
cd cwmb
gcc -O3 header.c -o cwmb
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

* [x] Finish parsing the header 
* [ ] Store debug data / output in a defined file for later viewing
* [ ] Comparisons between 2 different `.wmb` files
* [ ] Begin parsing content

## Extra

Thanks to [WoefulWolf on GitHub](https://github.com/WoefulWolf) for providing a Python parser that I could use as a reference. 
