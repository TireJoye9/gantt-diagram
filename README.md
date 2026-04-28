Gantt-CLI
A lightweight, dependency-aware Gantt chart generator written entirely in C. 
Designed for developers, project managers
and CLI enthusiasts who want to visualize task schedules and dependencies without leaving the terminal.

Features
CLI-first interface – fast, scriptable, and lightweight. Task dependency resolution – define prerequisites for any task. 
Circular dependency detection – automatically detects and reports cyclic relationships. 
Critical path highlighting – identifies tasks that directly impact project timeline. 
Clean terminal output – ASCII and box-drawing character Gantt visualization. 
Multiple export formats – plain text, CSV, and JSON.

Installation
Run the following commands:

git clone https://github.com/yourusername/gantt-cli.git
cd gantt-cli
make
sudo make install

Requires gcc or clang, and make.
