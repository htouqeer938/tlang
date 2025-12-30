# tlang — TODO Checklist

> Goal: Build a statically typed, Java/.NET–style language that runs on OS and embedded devices  
> Implementation language: C  
> Current status: Lexer complete (v0.1)

---

## 📍 Current Status (Completed)

- [x] Project structure (`src/`, `include/`, `build/`)
- [x] Build toolchain (clang, MSYS2, VS Code)
- [x] Custom file extension (`.tl`)
- [x] Lexer (tokenizer)
  - [x] Identifiers
  - [x] Integer literals
  - [x] Keywords (`let`, `fn`, `return`)
  - [x] Types (`int`, `bool`, `string`)
  - [x] Operators (`+ - * /`)
  - [x] Symbols (`: ; , ( ) { }`)
  - [x] Multi-char tokens (`->`)
  - [x] Comments (`//`)
  - [x] Line/column tracking

---

## 🧱 Phase 1 — Core Language Frontend (Parser + AST)

### Grammar v0 (Minimal)

- [ ] Define grammar for:
  - [ ] Variable declarations
  - [ ] Expressions
  - [ ] Function declarations
  - [ ] Return statements
  - [ ] Blocks

### AST (Abstract Syntax Tree)

- [ ] Define AST node types
  - [ ] Program
  - [ ] VarDecl
  - [ ] FnDecl
  - [ ] Block
  - [ ] ReturnStmt
  - [ ] BinaryExpr
  - [ ] LiteralExpr
  - [ ] IdentifierExpr
- [ ] AST memory management
- [ ] AST debug printer (dump)

### Parser (Recursive Descent)

- [ ] Parser infrastructure
- [ ] Expression parsing (precedence)
- [ ] Statement parsing
- [ ] Error recovery (basic)
- [ ] Line/column error messages

📌 **Milestone:** Parse and dump AST for  
`let x: int = 10;`

---

## ▶ Phase 2 — Interpreter (Executable Language)

### Runtime Execution

- [ ] Value representation
- [ ] Scope / environment
- [ ] Variable evaluation
- [ ] Expression evaluation
- [ ] Function calls
- [ ] Return handling

### Type System v0

- [ ] Type representation
- [ ] Type checking for expressions
- [ ] Type checking for assignments
- [ ] Function return type checking

### Built-ins

- [ ] `print()` function
- [ ] Integer arithmetic

📌 **Milestone:** Run `.tl` programs (DSA supported)

---

## 🔁 Phase 3 — Language Features Expansion

### Control Flow

- [ ] `if` / `else`
- [ ] `while`
- [ ] `for`

### Data Structures

- [ ] Arrays
- [ ] Strings
- [ ] Structs / simple classes
- [ ] Methods

### Modules

- [ ] `import` support
- [ ] Multi-file programs

---

## ⚙ Phase 4 — Compiler Backend (Native Code)

### Backend Architecture

- [ ] AST → IR design
- [ ] Compile-to-C backend
- [ ] Runtime support library
- [ ] Cross-platform builds

### Optimization (Basic)

- [ ] Constant folding
- [ ] Dead code elimination

📌 **Milestone:** Generate native executable from `.tl`

---

## 🖥 Phase 5 — OS Integration

### System APIs

- [ ] File I/O
- [ ] Networking (TCP/UDP)
- [ ] Process execution
- [ ] Threads / async (optional)

### Tooling

- [ ] CLI flags
- [ ] Error formatting
- [ ] Stack traces

---

## 🔌 Phase 6 — Device & Embedded Support

### Embedded Profile

- [ ] No-GC / deterministic memory
- [ ] Embedded standard library subset
- [ ] Hardware abstraction layer (HAL)

### Hardware Communication

- [ ] Serial (UART)
- [ ] USB
- [ ] GPIO
- [ ] I2C / SPI

### Targets

- [ ] ESP32
- [ ] STM32
- [ ] AVR / RP2040

---

## 🛠 Phase 7 — Developer Tooling (Optional but Powerful)

- [ ] REPL
- [ ] Formatter
- [ ] Language Server (LSP)
- [ ] Debugger support
- [ ] Package manager

---

## 🎯 Long-Term Goals

- [ ] Stable language spec
- [ ] Documentation
- [ ] Example projects
- [ ] Community contributions

---

## 🧠 Notes

- Grammar evolves incrementally
- Keep embedded constraints in mind
- Interpreter first, compiler later
- OS profile ≠ Embedded profile
