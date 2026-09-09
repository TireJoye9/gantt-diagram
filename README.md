# Gantt-CLI

![C Version](https://img.shields.io/badge/C-99-blue.svg)
![Build](https://img.shields.io/badge/build-passing-brightgreen.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

---

## Quick Start

```bash
git clone https://github.com/yourusername/gantt-cli.git
cd gantt-cli
make
sudo make install
gantt --help
```

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Usage](#usage)
- [Installation](#installation)
- [Project Structure](#project-structure)
- [Contributing](#contributing)
- [License](#license)

---

## Overview

Gantt-CLI is a lightweight, dependency-aware Gantt chart generator written in C. Designed for developers, project managers, and CLI enthusiasts, it enables visualization of task schedules and dependencies directly in the terminal without requiring a graphical interface.

---

## Features

- **CLI-first interface**: Fast, scriptable, and lightweight
- **Dependency resolution**: Define prerequisites for any task
- **Circular dependency detection**: Automatically detects and reports cyclic relationships
- **Critical path highlighting**: Identifies tasks that directly impact project timeline
- **Terminal visualization**: Clean ASCII and box-drawing character Gantt charts
- **Multiple export formats**: Plain text, CSV, and JSON support

---

## Usage

### Basic Commands

| Command | Description |
|---------|-------------|
| `gantt --file project.json` | Generate chart from JSON definition |
| `gantt --add "Task" --start 2024-01-01 --duration 5` | Add a task |
| `gantt --deps "Task A" "Task B"` | Define task dependencies |
| `gantt --export csv` | Export chart to CSV format |
| `gantt --critical` | Highlight critical path |

### Example Input File (JSON)

```json
{
  "tasks": [
    {
      "name": "Design",
      "start": "2024-01-01",
      "duration": 5
    },
    {
      "name": "Development",
      "start": "2024-01-06",
      "duration": 10,
      "depends_on": ["Design"]
    },
    {
      "name": "Testing",
      "start": "2024-01-16",
      "duration": 4,
      "depends_on": ["Development"]
    }
  ]
}
```

### Example Output

```
Gantt Chart: Project Timeline
[Design]      ████████░░░░░░░░░░░░░░ 5 days
[Development] ░░░░░░░░██████████████ 10 days
[Testing]     ░░░░░░░░░░░░░░░░░██████ 4 days

Critical Path: Design → Development → Testing
Total Duration: 19 days
```

---

## Installation

### Prerequisites

- C compiler (gcc or clang)
- make

### Build Instructions

```bash
# Clone repository
git clone https://github.com/yourusername/gantt-cli.git
cd gantt-cli

# Build
make

# Install system-wide (optional)
sudo make install

# Verify installation
gantt --version
```

### Build Options

```bash
make clean          # Clean build artifacts
make debug          # Build with debugging symbols
make test           # Run test suite
make docs           # Generate documentation
make uninstall      # Remove installed binary
```

---

## Project Structure

```
gantt-cli/
├── src/
│   ├── main.c          # Entry point and CLI interface
│   ├── parser.c        # JSON/input file parsing
│   ├── scheduler.c     # Scheduling and dependency resolution
│   ├── gantt.c         # Chart rendering engine
│   └── export.c        # Export functionality (CSV, JSON, text)
├── include/
│   └── gantt.h         # Core header files
├── tests/              # Unit test suite
├── examples/           # Sample project files
├── Makefile
└── README.md
```

---

## Dependencies

| Dependency | Purpose |
|------------|---------|
| `cjson` | JSON parsing (optional, bundled) |
| `getopt` | Command-line argument handling |
| `stdio.h` | File I/O operations |
| `stdlib.h` | Memory management |

---

## Contributing

### Guidelines

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/your-feature`
3. Write tests for new functionality
4. Ensure all tests pass: `make test`
5. Submit a pull request with clear description

### Reporting Issues

Please include:
- Gantt-CLI version (`gantt --version`)
- Operating system
- Input file or command used
- Expected vs actual behavior

---
