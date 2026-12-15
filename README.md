# Jed
Jed is a vim-inspired modal text editor written in C.  

## Features
- Uses a gap buffer for O(1) insertion and deletion.
- Syntax highlighting for C files (Koda colorscheme)
- Buffer line for multiple file editing

## Motions
| Key | Action |
| --- | --- |
| `a/i` | insert before/after | 
| `r` | replace mode |
| `v` | visual mode |
| `d/k` | left/right |
| `f/j` | down/up |
| `D/K` | line start / line end | 
| `l` | start of next word | 
| `L` | end of current word | 
| `s` | start of current word | 
| `S` | end of previous word | 
| `cl` | delete line | 
| `cw` | delete word | 
| `cc` | delete char | 
| `:` | command line |
| `:w` | write to file |
| `:q` | quit file |
| `:e` | open file |

### Usage 
```
git clone
make 
make install
jed filename
```
