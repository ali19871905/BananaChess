# 🍌 BananaChess

<p align="center">
  <strong>A C++17 Chess Engine with WebAssembly Support</strong>
</p>

<p align="center">
  Native C++ • UCI Protocol • FEN Support • WebAssembly • Chess Arena
</p>

---

## 1. Introduction

**BananaChess** is an open-source chess engine written in C++17. It is designed to analyze chess positions, search for possible moves, and select moves using its internal search and evaluation logic.

The project focuses on modular architecture, portability, and integration with different chess applications.

BananaChess supports two main execution environments:

- **Native execution:** Run the engine as a compiled C++ application.
- **WebAssembly execution:** Run the engine inside a web browser through JavaScript and WASM.

BananaChess is also integrated into **Chess Arena**, a browser-based chess application that allows users to play chess against the engine or another local player.

The goal of the project is to combine chess engine development with practical application development.

---

## 2. Project Goals

The main goals of BananaChess are:

- Develop a chess engine using modern C++.
- Keep board management, move generation, and searching modular.
- Support communication through the UCI protocol.
- Load chess positions using FEN notation.
- Allow configurable search time.
- Compile the engine to WebAssembly.
- Integrate the engine into browser-based applications.
- Provide a foundation for future search and evaluation improvements.

---

## 3. Features

### 3.1 Chess Position Management

The `Board` component represents and manages chess positions.

Its responsibilities include:

- Maintaining the current board position.
- Loading positions from FEN strings.
- Providing square information.
- Supporting move application.
- Converting board coordinates into algebraic square names.

### 3.2 Move Generation

The move-generation component is responsible for generating candidate chess moves.

It is separated from the search engine so that move generation can be improved independently.

### 3.3 Search Engine

The `Engine` component searches for candidate moves and selects a move to return.

Search can be controlled through a thinking-time parameter.

### 3.4 UCI Protocol

BananaChess supports the Universal Chess Interface (UCI) protocol.

UCI allows the engine to communicate with compatible chess interfaces and applications.

### 3.5 FEN Support

FEN (Forsyth–Edwards Notation) allows a chess position to be represented as a text string.

BananaChess can load positions from FEN, allowing external applications to send custom positions directly to the engine.

### 3.6 WebAssembly

BananaChess can be compiled using Emscripten.

The generated JavaScript and WebAssembly files allow browser applications to call the C++ engine directly.

This makes it possible to run the engine without a separate Python backend.

### 3.7 Chess Arena Integration

BananaChess is integrated into Chess Arena through WebAssembly.

The application can send the current chess position to the engine and receive a move in UCI notation.

---

## 4. Architecture

BananaChess uses a modular C++ architecture.

| Component | File | Responsibility |
|---|---|---|
| Application | `main.cpp` | Application entry point and UCI communication |
| Board | `board.cpp` | Board representation and position management |
| Move Generator | `movegen.cpp` | Move generation |
| Engine | `engine.cpp` | Move searching and selection |

### 4.1 Board Component

The `Board` component represents the current chess position.

Example:

```cpp
Board board;

if (!board.loadFEN(fen))
{
    // Invalid FEN position
}
```

### 4.2 Move Generator Component

The move generator handles the generation of candidate moves.

Separating this functionality makes it easier to optimize move generation without rewriting the entire engine.

### 4.3 Engine Component

The `Engine` component handles move searching.

A simplified representation of its interface:

```cpp
Move bestMove = Engine::findBestMove(
    board,
    moveTime,
    32
);
```

The parameters represent the board position, requested thinking time, and search configuration used by the current implementation.

### 4.4 Application Component

`main.cpp` connects the different components.

It handles communication with external applications, UCI commands, and the WebAssembly-exported function.

---

## 5. How BananaChess Works

A typical engine request follows this sequence:

1. An application provides a chess position.
2. BananaChess loads the position into its `Board`.
3. The engine searches for a suitable move.
4. The selected move is converted into UCI notation.
5. The move is returned to the requesting application.

Example:

```text
Position: Starting Position
Thinking Time: 1000 ms

Engine:
bestmove e2e4
```

The move is illustrative and is not guaranteed to be returned in every search.

### General Architecture

```text
       Chess Application
               |
               v
        Position / FEN
               |
               v
         Board Component
               |
               v
        Move Generation
               |
               v
          Engine Search
               |
               v
         Move Selection
               |
               v
           UCI Output
```

---

## 6. Requirements

### Native Build

- C++17-compatible compiler
- CMake 3.16 or newer
- Make or Ninja

Recommended compilers:

- GCC
- Clang
- MSVC

### WebAssembly Build

- Emscripten SDK
- Emscripten-compatible CMake toolchain

### Chess Arena

The browser application requires:

- A modern web browser.
- JavaScript support.
- `index.html`.
- `banana.js`.
- `banana.wasm`.
- Internet access for the external chess.js library used by the interface.

---

## 7. Building from Source

### 7.1 Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/BananaChess.git
cd BananaChess
```

Replace `YOUR_USERNAME` with the actual GitHub username.

### 7.2 Configure CMake

```bash
cmake -B build
```

### 7.3 Compile

```bash
cmake --build build -j$(nproc)
```

### 7.4 Run

```bash
./build/BananaChess
```

The executable path may differ depending on the build configuration.

---

## 8. UCI Protocol

BananaChess uses the Universal Chess Interface to communicate with chess applications.

UCI commands are sent through standard input, and responses are returned through standard output.

### 8.1 Initialize the Engine

```text
uci
```

### 8.2 Check Readiness

```text
isready
```

Expected response:

```text
readyok
```

### 8.3 Start a New Game

```text
ucinewgame
```

### 8.4 Set the Starting Position

```text
position startpos
```

### 8.5 Search for a Move

```text
go movetime 1000
```

This requests a search with a thinking-time limit of 1000 milliseconds.

### 8.6 Set a Custom Position

```text
position fen rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
```

### 8.7 Exit

```text
quit
```

### Example Session

```text
uci
isready
ucinewgame
position startpos
go movetime 1000
```

A move response can look like:

```text
bestmove e2e4
```

---

## 9. FEN Support

FEN is a compact text format used to represent chess positions.

A FEN string contains six fields:

| Field | Description |
|---|---|
| Piece placement | Position of all pieces |
| Active color | Side to move |
| Castling availability | Available castling rights |
| En passant target | En passant target square |
| Halfmove clock | Halfmoves since a capture or pawn move |
| Fullmove number | Current move number |

Example starting position:

```text
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
```

FEN allows BananaChess to analyze positions supplied by external applications without replaying the entire game.

---

## 10. WebAssembly Compilation

BananaChess can be compiled into WebAssembly using Emscripten.

The browser build produces two main files:

```text
banana.js
banana.wasm
```

- `banana.js` provides the JavaScript interface and module-loading logic.
- `banana.wasm` contains the compiled C++ engine.

### 10.1 CMake Configuration

The WebAssembly build uses Emscripten-specific linker options.

Example configuration:

```cmake
target_link_options(BananaChess PRIVATE
    "-O3"
    "-sWASM=1"
    "-sMODULARIZE=1"
    "-sEXPORT_NAME=createBananaChess"
    "-sENVIRONMENT=web,worker"
    "-sALLOW_MEMORY_GROWTH=1"
    "-sEXPORTED_FUNCTIONS=['_main','_banana_best_move']"
    "-sEXPORTED_RUNTIME_METHODS=['ccall']"
)
```

### 10.2 Build with Emscripten

After activating the Emscripten environment:

```bash
emcmake cmake -B build-wasm
cmake --build build-wasm
```

The generated files must be available in the directory from which the browser application loads them.

---

## 11. JavaScript API

BananaChess exposes a C++ function that can be called from JavaScript:

```cpp
extern "C"
{
    const char* banana_best_move(
        const char* fen,
        int moveTime
    );
}
```

### Parameters

| Parameter | Type | Description |
|---|---|---|
| `fen` | `const char*` | Position in FEN notation |
| `moveTime` | `int` | Requested thinking time in milliseconds |

### Return Value

The function returns a UCI-formatted move.

Example:

```text
e2e4
```

If the position cannot be loaded or no move is available, the interface can return:

```text
0000
```

### 11.1 Loading the Module

```javascript
const Module = await createBananaChess();
```

### 11.2 Calling the Engine

```javascript
const move = Module.ccall(
    "banana_best_move",
    "string",
    ["string", "number"],
    [fen, 1000]
);

console.log(move);
```

### 11.3 Complete Example

```javascript
async function initializeEngine() {
    const engine = await createBananaChess();

    const fen =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    const move = engine.ccall(
        "banana_best_move",
        "string",
        ["string", "number"],
        [fen, 1000]
    );

    console.log("BananaChess move:", move);
}

initializeEngine();
```

The search runs synchronously in this example. A long search can temporarily block the browser's main thread. Web Worker support is a possible future improvement.

---

# 12. Chess Arena

<text align="center">A Browser-Based Chess Application Powered by BananaChess</text>

**Chess Arena** is a browser-based chess application that integrates BananaChess through WebAssembly.

It provides a graphical chess interface where users can play chess locally or play against the BananaChess engine.

Rather than running a separate Python server to calculate moves, Chess Arena loads the compiled engine directly in the browser.

<text weight="medium">12.1 Main Concept</text>

Chess Arena separates the chess interface from the engine.

| Component | Responsibility |
|---|---|
| Chess Arena | User interface and game interaction |
| chess.js | Chess rules, legal moves, and position handling |
| BananaChess | Engine search and move selection |
| WebAssembly | Runs the C++ engine inside the browser |
| JavaScript | Connects the interface and engine |

This architecture allows the application to use a C++ chess engine without requiring a separate backend service.

<text weight="medium">12.2 Playing Modes</text>

Chess Arena provides two opponent modes:

**Local 2-Player**

- Two players can play on the same device.
- Players take turns using the same chessboard.
- Moves are handled by the chess interface.

**BananaChess**

- The user plays against the BananaChess engine.
- The application sends the current position to the engine.
- BananaChess searches for a move.
- The returned move is applied to the game.

<text weight="medium">12.3 Chessboard Interface</text>

The chessboard is the central part of Chess Arena.

It provides an interactive way to play and follow a chess game.

The interface includes:

- Interactive chess squares.
- Piece selection and movement.
- Legal move handling through the chess rules library.
- Current position tracking.
- Visual board updates.
- Move history.

<text weight="medium">12.4 Engine Thinking Time</text>

Chess Arena allows the user to configure the engine's thinking time.

The selected value is passed to BananaChess as a millisecond parameter.

For example:

```javascript
const moveTime = 1000;

const move = engine.ccall(
    "banana_best_move",
    "string",
    ["string", "number"],
    [game.fen(), moveTime]
);
```

A higher time limit gives the engine more time to search, although actual playing strength also depends on the search and evaluation implementation.

<text weight="medium">12.5 Engine Communication Flow</text>

When the user requests an engine move, the following process takes place:

```text
       User Makes a Move
               |
               v
       Chess Arena Updates
          the Position
               |
               v
          Generate FEN
               |
               v
        JavaScript Bridge
               |
               v
       BananaChess WASM
               |
               v
          Engine Search
               |
               v
        Return UCI Move
               |
               v
       Validate and Apply
          the Move
               |
               v
       Update Chessboard
```

The engine does not need to understand the graphical interface. It receives a position and returns a move.

<text weight="medium">12.6 FEN Communication</text>

Chess Arena uses the current game position as the input for BananaChess.

The position is obtained through:

```javascript
const fen = game.fen();
```

The FEN string is then passed to the WebAssembly function.

This approach allows BananaChess to continue from the current game position without needing the entire graphical state.

<text weight="medium">12.7 Applying Engine Moves</text>

BananaChess returns moves in UCI notation.

Example:

```text
e2e4
```

Chess Arena extracts the source square, destination square, and optional promotion piece.

The move is then passed to the chess rules library:

```javascript
const move = game.move({
    from: uci.slice(0, 2),
    to: uci.slice(2, 4),
    promotion: uci.length > 4 ? uci[4] : "q"
});
```

This allows the interface to validate the engine's returned move before updating the board.

<text weight="medium">12.8 Game History and Review</text>

Chess Arena includes game-history functionality so players can follow the moves made during a game.

The interface also includes review and statistics areas for examining the current game experience.

The board and move history are maintained by the application, while BananaChess is responsible for choosing engine moves.

<text weight="medium">12.9 Static Website Deployment</text>

Because the engine runs through WebAssembly, Chess Arena can be deployed as a static website.

The required files should be placed in the website's publish directory:

```text
ChessArena/
│
├── index.html
├── banana.js
└── banana.wasm
```

The application loads the JavaScript module, which then loads the WebAssembly binary.

A Python backend is not required for engine move calculation.

The application still needs access to its external chess.js library unless that library is bundled locally.

<text weight="medium">12.10 Example Engine Initialization</text>

```javascript
let bananaModule = null;

const bananaReady = createBananaChess().then(module => {
    bananaModule = module;
    return module;
});
```

A move can then be requested after the module has loaded:

```javascript
async function requestBananaMove(game) {
    const engine = await bananaReady;

    const move = engine.ccall(
        "banana_best_move",
        "string",
        ["string", "number"],
        [game.fen(), 1000]
    );

    return move;
}
```

This is a simplified integration example. The complete Chess Arena application also handles game state, errors, move validation, and interface updates.

<text weight="medium">12.11 Why WebAssembly?</text>

Using WebAssembly provides several advantages:

- The engine can run directly in supported browsers.
- The C++ engine can be reused without rewriting it in JavaScript.
- No separate Python engine backend is needed.
- The application can be deployed as a static website.
- The same engine implementation can serve native and browser environments.

---

## 13. Project Structure

A simplified BananaChess source layout:

```text
BananaChess/
│
├── src/
│   ├── main.cpp
│   ├── board.cpp
│   ├── movegen.cpp
│   └── engine.cpp
│
├── build/
├── build-wasm/
│
├── CMakeLists.txt
└── README.md
```

Header files such as `board.h`, `movegen.h`, and `engine.h` are also part of the source organization.

Chess Arena is a separate browser application that uses the generated BananaChess WebAssembly files.

---

## 14. Testing and Debugging

### Native Build Test

```bash
cmake -B build
cmake --build build -j$(nproc)
```

### UCI Test

```text
uci
isready
position startpos
go movetime 1000
```

### FEN Test

Try loading the standard starting position and other valid FEN positions.

### WebAssembly Test

Check that these files are available:

```text
index.html
banana.js
banana.wasm
```

Start a local HTTP server:

```bash
python3 -m http.server 8080
```

Open:

```text
http://localhost:8080
```

### Common Problems

| Problem | Possible Cause |
|---|---|
| `createBananaChess is not defined` | `banana.js` did not load |
| WebAssembly file not found | `banana.wasm` is missing or its path is incorrect |
| `ccall` is unavailable | Runtime method was not exported |
| `banana_best_move` is unavailable | The C++ function was not exported |
| Invalid returned move | Engine output or position handling needs investigation |
| Browser cannot load the page | Local server or file paths may be incorrect |

---

## 15. Development Roadmap

The following are possible future improvements, not claims about currently implemented features.

### Engine Improvements

- Improved position evaluation.
- Search optimizations.
- Better move ordering.
- More advanced search algorithms.
- Opening book support.
- Transposition tables.
- Improved endgame handling.

### Protocol Improvements

- Additional UCI options.
- More robust command handling.
- Better search control.
- Improved engine information output.

### WebAssembly Improvements

- Web Worker support.
- Improved browser responsiveness.
- Better memory management.
- Easier integration with other web applications.

### Chess Arena Improvements

- More detailed game analysis.
- Improved review tools.
- Additional board customization.
- Better engine status information.
- Improved mobile interface.
- Additional game statistics.

### Developer Experience

- Unit tests.
- Performance benchmarks.
- Continuous integration.
- Release automation.
- More detailed documentation.

---

## 16. Contributing

Contributions are welcome!

You can contribute through bug reports, code improvements, documentation, and new features.

### Contribution Workflow

1. Fork the repository.
2. Clone your fork.
3. Create a feature branch.
4. Make your changes.
5. Build and test the project.
6. Commit your changes.
7. Open a Pull Request.

Example:

```bash
git checkout -b feature/my-improvement
```

Keep the code modular and avoid unnecessarily coupling board management, move generation, and engine search.

---

## 17. License

BananaChess is intended to be an open-source project.

The actual license terms are determined by the `LICENSE` file in the repository.

Add a valid license file before distributing the project.

---

## 18. Technologies

| Technology | Usage |
|---|---|
| C++17 | Chess engine |
| CMake | Build configuration |
| Emscripten | WebAssembly compilation |
| WebAssembly | Browser execution |
| JavaScript | Engine integration |
| chess.js | Chess rules and position handling |
| HTML | Chess Arena interface |
| CSS | Chess Arena styling |

---

## 19. Acknowledgements

BananaChess brings together native C++ development and browser technologies.

Thanks to the developers and maintainers of the tools and libraries used by the project.

---

## 20. About

BananaChess is an ongoing chess engine development project focused on C++, chess programming, modular architecture, and WebAssembly.

Chess Arena demonstrates how the engine can be integrated into a practical browser-based chess application.

**Built with C++17. Compiled for the web. Powered by bananas. 🍌**

<p align="center">
  <strong>BananaChess — Think beyond the board.</strong>
</p>
