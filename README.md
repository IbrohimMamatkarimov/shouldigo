# Should I Go to Class? 🎓

The website version of `should_i_go.cpp`. **C++ does all the thinking** (scoring, verdicts, history).
The web page is only the face: it sends your answers to C++ and shows what comes back.

## How to run

```bash
cd backend
make run
```

Then open **http://localhost:8080** in your browser. Stop the server with `Ctrl+C`.
(Needs a C++ compiler: on a Mac run `xcode-select --install` once if `make` is missing.)

## What does what

### backend/ (C++)
| File | Job |
|---|---|
| `src/main.cpp` | Starts everything: loads history, starts the server on port 8080 |
| `src/models.h` | The data shapes: `Situation` (your answers) and `Record` (a verdict) |
| `src/lines.h/.cpp` | The funny verdict messages |
| `src/scoring.h/.cpp` | `calculateScore` and `decide`, same rules as the original |
| `src/history.h/.cpp` | Past verdicts, saved to `verdict_history.txt` (max 100) |
| `src/api.h/.cpp` | The API: checks your input, calls scoring/history, answers in JSON |
| `src/http_server.h/.cpp` | Tiny web server (plain sockets): routes API calls and sends the website files |
| `Makefile` | `make` builds, `make run` builds and starts, `make clean` deletes the build |

### frontend/ (what you see)
| File | Job |
|---|---|
| `index.html` | Page layout |
| `css/style.css` | Styling |
| `js/api.js` | The only file that talks to the C++ server |
| `js/ui.js` | Reads the form and draws results and history |
| `js/app.js` | Wires it together when you click the button |

## API
| Request | What it does |
|---|---|
| `POST /api/decide` | Send answers, get a verdict (also saved to history) |
| `GET /api/history` | List past verdicts |
| `DELETE /api/history` | Clear history |

Flow: **form → `api.js` → `POST /api/decide` → `api.cpp` → `scoring.cpp` + `history.cpp` → JSON → `ui.js`**
