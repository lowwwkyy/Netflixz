# Netflixz Membership Database System

A console-based membership management system for a fictional streaming service called "Netflixz", developed as an academic project for the Data Structure course.

## Author

**Okky**

## Background

Managing subscription-based services requires an efficient system to handle member data—adding new subscribers, searching for existing ones, and removing canceled memberships. Traditional linear data structures like arrays or linked lists can become inefficient as the dataset grows, especially for search and delete operations.

This project addresses that challenge by implementing an **AVL Tree (Adelson-Velsky and Landis Tree)**, a self-balancing binary search tree that maintains O(log n) time complexity for insertion, deletion, and search operations. The AVL Tree ensures that the tree remains balanced after every operation, preventing the worst-case O(n) performance that can occur with unbalanced binary search trees.

The scenario simulates a real-world membership database where administrators can manage subscriber information including their subscription plans, payment methods, and subscription duration.

## Features

- **Insert New Members** - Add new membership records with auto-generated unique IDs
- **View All Members** - Display all membership data in sorted order (in-order traversal)
- **View by Plan** - Filter and display members based on their subscription plan
- **Search by ID** - Find a specific member using their unique membership ID
- **Delete Members** - Remove membership records from the database
- **Self-Balancing Tree** - Automatic AVL rotations to maintain optimal search performance

### Membership Options

| Category | Options |
|----------|---------|
| **Plans** | Student, Basic, Plus, Flagship |
| **Duration** | 7 Days, 1 Month, 3 Months, 6 Months, 1 Year |
| **Payment** | Debit, Credit, E-Wallet |

## Tech Stack

| Technology | Purpose |
|------------|---------|
| **C/C++** | Core programming language |
| **Standard I/O (stdio.h)** | Console input/output operations |
| **Standard Library (stdlib.h)** | Memory allocation and system utilities |
| **String Library (string.h)** | String manipulation functions |
| **Character Library (ctype.h)** | Character handling functions |

### Data Structure

- **AVL Tree** - Self-balancing binary search tree with height tracking and automatic rebalancing through left/right rotations

## Project Files

| File | Description |
|------|-------------|
| `AOL_DS_Kelompok1.cpp` | Source code containing the complete implementation of the AVL Tree-based membership system |
| `AOL_DS_Kelompok1.exe` | Pre-compiled Windows executable for direct usage |
| `AOL DATA STRUCTURE KELOMPOK 1 2024.pdf` | Project documentation and assignment specifications |

## How to Run

### Option 1: Run the Executable (Windows)

Simply double-click `AOL_DS_Kelompok1.exe` or run it from the command line:

```cmd
AOL_DS_Kelompok1.exe
```

### Option 2: Compile from Source

Using GCC/G++:
```bash
g++ AOL_DS_Kelompok1.cpp -o AOL_DS_Kelompok1.exe
./AOL_DS_Kelompok1.exe
```

Using Visual Studio Developer Command Prompt:
```cmd
cl AOL_DS_Kelompok1.cpp
AOL_DS_Kelompok1.exe
```

## Usage

1. **Launch the application** - Run the executable
2. **Main Menu** - Select from available options:
   - `1` - View Database (with sub-options for different view modes)
   - `2` - Insert new membership data
   - `3` - Delete membership data
   - `4` - Exit the application
3. **Follow prompts** - Enter member information as requested (name, age, plan, duration, payment type)

### Sample ID Format

Member IDs are auto-generated based on the subscription plan:
- `S001` - Student plan member #1
- `B002` - Basic plan member #2
- `P003` - Plus plan member #3
- `F004` - Flagship plan member #4

## Implementation Details

The AVL Tree implementation includes:

- **Node Structure** - Contains member data (ID, name, age, plan, payment, duration) plus tree metadata (height, left/right pointers)
- **Balance Factor Calculation** - Determines if subtrees are balanced (left height - right height)
- **Rotation Operations** - Left rotation, right rotation, and double rotations for rebalancing
- **In-Order Traversal** - For sorted display of all members
- **Recursive Search** - Efficient member lookup by ID or plan type

---

*Developed for academic purposes - Data Structure Course*
