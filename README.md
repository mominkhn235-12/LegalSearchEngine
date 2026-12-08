# Pakistan Legal Case Search Engine

A C++17 search engine for a local collection of Pakistani legal documents, with a browser-based frontend served by a local C++ HTTP server.

## Requirements

- Windows with MSYS2 UCRT64 g++ (or another C++17 compiler)
- No Node.js, web framework, or package manager is needed

The two header-only dependencies are included in `third_party/`:

- `cpp-httplib` 0.20.0 (`third_party/httplib.h`)
- `nlohmann/json` 3.12.0 (`third_party/nlohmann/json.hpp`)

Their upstream MIT license texts are included beside the headers. Dependencies are already in the repository; the build does not download anything.

## Build the local web server

Open PowerShell in the project root. This uses the MSYS2 UCRT64 compiler path configured in `.vscode/tasks.json`; adjust that path if MSYS2 is installed elsewhere:

```powershell
& 'D:\msys64\ucrt64\bin\g++.exe' -std=c++17 -Wall -Wextra -Isrc -Ithird_party `
  src/ServerMain.cpp src/SearchEngine.cpp `
  src/DocumentLoader.cpp src/IndexBuilder.cpp src/TextProcessor.cpp `
  src/QueryProcessor.cpp src/SearchModule.cpp src/RankingModule.cpp `
  src/Autocomplete.cpp src/SnippetGenerator.cpp `
  -lws2_32 -o server.exe
```

Alternatively, in an MSYS2 UCRT64 terminal, run the same source list with `g++` and Bash backslash line continuations. `-lws2_32` links Windows sockets used by cpp-httplib. The server indexes the seven `.txt` files in `data/` once during startup and serves the frontend from `web/`.

## Run

Start it from the project root so the default `data` and `web` paths resolve:

```powershell
.\server.exe
```

Then open <http://127.0.0.1:8080/>. Press Ctrl+C in the server terminal to stop it. Optional folders and port can be supplied with `--data`, `--web`, and `--port`, for example:

```powershell
.\server.exe --data .\data --web .\web --port 8080
```

The server listens on loopback only and does not expose the collection to the network.

## API

- `GET /api/search?q=constitution` returns `query` and `results`. Each result contains `documentId`, `filename`, `score` (raw summed term frequency), and a plain-text `snippet`.
- `GET /api/suggest?q=constit` returns a sorted list of up to eight indexed word suggestions for the final query token.

Search uses the existing OR-style term matching and frequency-based ranking modules. Empty queries and queries containing only stop words return no results. Autocomplete suggests indexed words, not document titles or full legal provision names.

## Build and run the CLI

The original interactive command-line program remains available. Build it from the project root with the same UCRT64 compiler:

```powershell
& 'D:\msys64\ucrt64\bin\g++.exe' -std=c++17 -Wall -Wextra -Isrc `
  src/main.cpp src/DocumentLoader.cpp src/IndexBuilder.cpp `
  src/TextProcessor.cpp src/QueryProcessor.cpp src/SearchModule.cpp `
  src/RankingModule.cpp src/ResultFormatter.cpp src/SnippetGenerator.cpp `
  src/Autocomplete.cpp -o main.exe
```

Then run `./main.exe` from the project root.

