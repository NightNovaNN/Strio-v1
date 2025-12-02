# Strio — A Modern UTF-32 String Library for C

Strio is a lightweight, portable, and feature-rich string library for the C programming language.  
It brings Python-style text handling to C, including Unicode support, slicing, replacement, case conversion, and more.

Strio stores text internally as UTF-32 codepoints, allowing clean handling of multilingual text and emoji without the complexity of raw UTF-8 parsing in user code.

---

## ✨ Features

### ✔ Full Unicode Support (UTF-8 → UTF-32)

Strio automatically decodes UTF-8 strings into UTF-32 codepoints, making all operations simple and predictable.

### ✔ Python-Style Slicing

Supports:

- positive slicing
- negative slicing
- step slicing
- reverse slicing

### ✔ Text Operations

- `str_upper` / `str_lower`
- `str_concat`
- `str_find`
- `str_replace`
- `str_startswith`
- `str_endswith`

### ✔ Safe and Portable

- No global state
- No system dependencies
- Works on Windows, Linux, and macOS
- Simple Makefile included

---

## 📁 Project Structure

```
Strio/
│
├── include/
│   ├── main.h
│   ├── slice.h
│   ├── adv.h
│   ├── extra.h
│   └── strio.h
│
├── src/
│   ├── main.c
│   ├── slice.c
│   ├── adv.c
│   ├── extra.c
│   └── strio.c
│
├── test.c
├── Makefile
└── README.md
```

---

## 🔧 Building Strio

### Build the static library + test program

```
make
```

### Run the test suite

```
./test
```

### Clean build files

```
make clean
```

---

## 🧪 Example Usage

```c
#include "include/strio.h"
#include <stdio.h>

int main() {
    strio c = str_new("Hello Strio!");

    strio up = str_upper(c);
    strio lo = str_lower(c);

    print_strio("upper(c)", up);
    print_strio("lower(c)", lo);

    str_free(c);
    str_free(up);
    str_free(lo);

    return 0;
}

```

---

## 🚀 Why Strio Exists

C is powerful, but handling strings — especially Unicode — is painful.  
Strio brings a modern, clean, Python-like text API to C, while staying fast, portable, and dependency-free.

---

## 📜 License

This project is licensed under the MIT License.  
See the **LICENSE** file for details.

---

## 🌟 Author

Created by **ISD NightNova**  
A modular C string library designed with clarity and power in mind.
