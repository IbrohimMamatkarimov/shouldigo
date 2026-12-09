# Should I Go to Class?

**Class Act · Computer Programming (4-CPR-10-386)**

A C++ course project for students weighing attendance against class importance, their commute, sleep, instructor strictness, and weather. The app gives a score out of 100, a verdict, and a short message. [Try the live app](https://shouldigo-tawny.vercel.app/).

## Try an example

Select **Try the rainy-day example** to run this scenario, or enter **40% attendance**, **9/10 class importance**, **8/10 instructor strictness**, **3 hours of sleep**, **28 km**, and **Rainy**. The weighted score is 49. Since attendance is below 75%, the app displays **GO** and raises the Go-meter to **60/100**.

![The live app showing the example inputs and a GO verdict at 60 out of 100](docs/demo.webp)

Click **Should I go today?** again to get a different line for the same verdict. Both versions use the C++ message bank in [`lines.cpp`](backend/src/lines.cpp).

## Classroom Court

Each result opens a short hearing before the ruling. Both sides show points from the shared C++ scoring function. The full evidence lists all six inputs and the ruling explains any attendance override. Different combinations of weather, commute and class importance unlock four outfits for the judge. Discovered outfits are saved in the browser and can be worn again from the wardrobe.

## Run locally

Use Make and a C++17 compiler on Linux or macOS.

```sh
git clone https://github.com/IbrohimMamatkarimov/shouldigo.git
cd shouldigo
make -C backend run
```

Open [http://localhost:8080](http://localhost:8080). Stop the server with Ctrl+C. To select a compiler, pass `CXX=g++` or `CXX=clang++` to Make.

## Run the tests

```sh
make -C backend test
```

The tests call the native C++ functions directly. They check the attendance override, the exact 75% attendance boundary, and how the verdict changes from 34 to 35 and from 49 to 50.

## How the code is organized

| File or folder | Responsibility |
| --- | --- |
| [`backend/src/decision.h`](backend/src/decision.h) | Shared scoring and verdict rules |
| [`backend/src/scoring.cpp`](backend/src/scoring.cpp) | Native C++ adapter that adds a message to the verdict |
| [`backend/src/api.cpp`](backend/src/api.cpp) | Validates inputs and returns results as JSON |
| [`backend/src/history.cpp`](backend/src/history.cpp) | Loads, saves, and clears the last 100 verdicts |
| [`frontend/`](frontend/) | Form, Go-meter, verdict, and history display |
| [`web/decision.cpp`](web/decision.cpp) | Exposes the shared C++ rules to the browser through WebAssembly |
| [`backend/tests/scoring_test.cpp`](backend/tests/scoring_test.cpp) | Six scoring and boundary checks |

The program checks the inputs, calculates a score, applies the attendance rule, and saves the verdict. At 75% attendance or higher, scores of 50 and up give GO, 35–49 give MAYBE, and scores below 35 give SKIP.

The local server saves history in `backend/verdict_history.txt`. On Vercel, C++ runs in the browser as WebAssembly and verdict history stays in that browser. If you change the scoring rules or the original messages in `backend/src/lines.cpp`, rebuild `frontend/assets/decision.wasm` with `make -C backend wasm` using Clang and LLD.

## Credits

Class Act developed the original course project. OpenAI Codex assisted with extracting the shared scoring rules, adapting the app for Vercel, and adding regression tests. The campus and pigeon illustrations were generated with OpenAI ImageGen.
