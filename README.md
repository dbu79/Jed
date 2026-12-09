Jed is a vim-inspired modal text editor written in C.  

Uses a gap buffer for O(1) insertion and deletion.

| Key | Action |
| --- | --- |
| `a/i` | insert before/after | 
| `r` | replace mode |
| `v` | visual mode |
| `:` | command line |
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

### Usage 
```
git clone
make 
./jed filename
```
