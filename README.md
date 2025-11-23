# C Record Manager

A comprehensive record management system built in C using structures, pointers, and singly linked lists. This project demonstrates core data structures and algorithms (DSA) concepts, dynamic memory management, and file I/O operations.

## Features

- **Dynamic Record Management**: Add, delete, update, and search records in memory
- **Linked List Implementation**: Uses singly linked lists for efficient data organization
- **Memory Management**: Proper use of `malloc()` and `free()` for dynamic memory allocation
- **File Persistence**: Save and load records to/from binary files
- **Interactive Menu**: User-friendly command-line interface
- **Modular Design**: Clean separation of concerns with header and implementation files

## Project Structure

```
C Record Manager/
├── main.c                 # Main program with menu interface
├── record_manager.c       # Implementation of all record operations
├── record_manager.h       # Header file with structures and declarations
├── Makefile              # Build configuration (Linux/Unix)
├── build.bat             # Build script (Windows)
└── README.md            # This file
```

## Record Structure

Each record contains:
- **ID**: Unique identifier (auto-generated)
- **Name**: Person's name (max 100 characters)
- **Email**: Email address (max 100 characters)
- **Phone**: Phone number (max 20 characters)
- **Age**: Person's age

## Building the Project

### Linux/Unix (Using Make - Recommended)

```bash
make
```

This will compile the project and create the `record_manager` executable.

### Windows

**Option 1: Using build script**
```cmd
build.bat
```

**Option 2: Manual compilation**
```cmd
gcc -Wall -Wextra -std=c11 -g -o record_manager.exe main.c record_manager.c
```

### Manual Compilation (Linux/Unix)

```bash
gcc -Wall -Wextra -std=c11 -g -o record_manager main.c record_manager.c
```

## Running the Program

**Linux/Unix:**
```bash
./record_manager
```

Or using Make:
```bash
make run
```

**Windows:**
```cmd
record_manager.exe
```

## Usage

Upon starting the program, you'll see a menu with the following options:

1. **Add Record**: Create a new record with auto-generated ID
2. **Delete Record**: Remove a record by its ID
3. **Update Record**: Modify an existing record by ID
4. **Search Record by ID**: Find and display a record by ID
5. **Search Record by Name**: Find and display a record by name
6. **Display All Records**: Show all records in the system
7. **Save Records to File**: Persist all records to `records.dat`
8. **Load Records from File**: Load records from `records.dat`
9. **Exit**: Save records and exit the program

### Example Workflow

1. Start the program
2. Add a few records (option 1)
3. Display all records (option 6) to verify
4. Search for a record (option 4 or 5)
5. Update a record (option 3)
6. Save records to file (option 7)
7. Exit (option 9) - records are automatically saved

## File Format

Records are stored in binary format in `records.dat`. The file contains a sequence of `Record` structures written using `fwrite()` and read using `fread()`.

## Memory Management

The program properly handles memory:
- All nodes are dynamically allocated using `malloc()`
- Memory is freed when records are deleted
- All memory is cleaned up on program exit
- No memory leaks with proper cleanup

## Technical Details

### Data Structures
- **Record**: Structure containing record fields
- **Node**: Linked list node containing a Record and pointer to next node

### Key Functions
- `create_node()`: Allocates memory for a new node
- `insert_record()`: Adds a record to the end of the list
- `delete_record()`: Removes a record by ID
- `update_record()`: Modifies an existing record
- `search_record()`: Finds a record by ID
- `search_by_name()`: Finds a record by name
- `save_to_file()`: Writes all records to a binary file
- `load_from_file()`: Reads records from a binary file
- `free_list()`: Deallocates all memory used by the list

## Compilation Requirements

- GCC compiler (or any C11-compliant compiler)
- Linux/Unix environment (or Windows with WSL/MinGW)
- Make utility (optional, for using Makefile)

## Clean Build

**Linux/Unix:**
To remove all build artifacts and data file:
```bash
make clean
```

**Windows:**
Manually delete `record_manager.exe`, `*.o` files, and `records.dat` if they exist.

## Learning Outcomes

This project demonstrates:
- ✅ Linked list data structure implementation
- ✅ Dynamic memory allocation and deallocation
- ✅ Pointer manipulation and dereferencing
- ✅ File I/O operations (binary read/write)
- ✅ Modular programming with header files
- ✅ Error handling and input validation
- ✅ Clean code organization and structure

## License

This is an educational project for learning C programming and data structures.

## Author

Built as a learning project to strengthen core DSA and pointer concepts in C programming.

