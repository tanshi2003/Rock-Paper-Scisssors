# Rock Paper Scissors 🎮

A clean, responsive Rock Paper Scissors game built for quick solo matches or friendly face-offs on the same device. Choose a mode, pick your move, and keep the rounds going.

## 🎮 Play Online

**[Play Rock Paper Scissors](https://tanshi2003.github.io/Rock-Paper-Scisssors/)**

## ✨ Features

- **Play Against the Computer:** Challenge a randomly selected computer move.
- **Two-Player Mode:** Play with a friend on the same device. Player 1's choice stays hidden while the device is passed to Player 2.
- **Score Tracking:** Keep track of each player's score across rounds in the current match.
- **Player Names:** Add names before starting a match.
- **Sound Effects:** Toggle the built-in game sounds on or off.
- **Keyboard Shortcuts:** Use number keys to select a move and Escape to return to the home screen.
- **Responsive Interface:** Layout adapts to desktop and mobile screens.
- **No Frontend Dependencies:** The browser game uses vanilla HTML, CSS, and JavaScript.

## 🛠️ Tech Stack

| Layer | Technology |
|---|---|
| Frontend | HTML5 |
| Styling | CSS3 |
| Browser interactions | Vanilla JavaScript |
| Backend API | C++17 |
| HTTP framework | Crow |
| Build system | CMake |
| API format | JSON over HTTP |
| Frontend hosting | GitHub Pages |
| Backend packaging | Docker |

## 🧩 Project Architecture

The project contains a static browser frontend and a separate C++ REST API.

- The **frontend** is served from the `frontend/` directory using GitHub Pages.
- The **C++ backend** is in `backend/` and exposes a REST endpoint for a computer-mode round.
- The backend is packaged separately with Docker. GitHub Pages hosts static files only, so the C++ API must run on a separate C++-capable hosting service.

**Important:** The C++ API foundation is present in the repository, but the current browser game JavaScript still handles the computer move and round result locally. The frontend has not yet been wired to call the C++ API, and no hosted API URL is configured. Therefore, the live GitHub Pages game currently runs as a browser-only game.

## 📁 Repository Structure

```text
Rock-Paper-Scisssors/
├── .github/
│   └── workflows/
│       └── pages.yml          # GitHub Pages deployment workflow
├── backend/
│   ├── main.cpp               # C++17 Crow REST API
│   ├── CMakeLists.txt         # CMake build configuration
│   └── Dockerfile             # Backend container configuration
├── frontend/
│   ├── index.html             # Game interface and browser-side logic
│   ├── fist.png               # Rock image
│   ├── peace.png              # Paper image
│   ├── scissors.png           # Scissors image
│   └── rock-paper-scissors.png
├── app.py                     # Earlier optional Flask API
├── requirements.txt           # Earlier Flask API dependencies
└── README.md
```

## 🚀 Run the Frontend Locally

Clone the repository:

```bash
git clone https://github.com/tanshi2003/Rock-Paper-Scisssors.git
cd Rock-Paper-Scisssors
```

Serve the frontend using Python's static file server:

```bash
cd frontend
python -m http.server 8000
```

Open **http://localhost:8000** in your browser.

You can also open `frontend/index.html` directly, though running a local server is recommended.

## ⚙️ Build and Run the C++ API

The backend uses C++17, Crow and CMake. You need a C++17 compiler, CMake, Git, and the dependencies required by Crow.

From the repository root:

```bash
cmake -S backend -B backend/build
cmake --build backend/build --config Release
```

Run the generated executable:

**Windows PowerShell**
```powershell
.\backend\build\Release\game-api.exe
```

**Linux/macOS**
```bash
./backend/build/game-api
```

The API listens on port **8080**.

### Run with Docker

Build the backend image:

```bash
docker build -t rock-paper-scissors-api backend
```

Start the container:

```bash
docker run --rm -p 8080:8080 rock-paper-scissors-api
```

## 🔌 C++ API Reference

### Health Check

`GET /`

Returns a small JSON message confirming that the API is running.

### Play a Round

`POST /api/play`

Request body:

```json
{
  "choice": "rock"
}
```

Allowed choices are `rock`, `paper`, and `scissors`.

Example response:

```json
{
  "yourChoice": "rock",
  "computerChoice": "scissors",
  "result": "win"
}
```

The `result` field is `win`, `lose`, or `draw`. Invalid or missing choices return HTTP `400`.

**Current integration status:** These endpoints can be run and tested independently. The static frontend does not currently send requests to them.

## 🎯 How to Play

### Against the Computer

1. Select **Against the computer**.
2. Enter your name.
3. Select **Start game**.
4. Choose Rock, Paper, or Scissors.
5. The round result and score are displayed.
6. Select **Next round** to continue.

### With a Friend

1. Select **With a friend**.
2. Enter both player names.
3. Select **Start match**.
4. Player 1 chooses a move and passes the device.
5. Player 2 chooses without seeing Player 1's choice.
6. The game reveals both choices and updates the score.

### Keyboard Shortcuts

| Key | Action |
|---|---|
| `1` | Rock |
| `2` | Paper |
| `3` | Scissors |
| `Esc` | Return to the home screen |

## 📦 Notes

- The GitHub Pages workflow deploys only the `frontend/` directory.
- The C++ API is a separate service and is not run by GitHub Pages.
- `app.py` and `requirements.txt` are legacy Flask API files; they are not used by the current Pages deployment or by the C++ backend.
- No database is required for the current game features.
