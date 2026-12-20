# Repository Guidelines

## Project Structure & Module Organization

University computer graphics assignment (2020): C/C++ projects rendering with GLUT 3.7 on Windows, built with Code::Blocks 20.03 + MinGW. Restructured to an open-source-style layout in 2026-12 (see `docs/HISTORIA.md`).

- `projects/` — active Code::Blocks projects; each `.cbp` is self-contained:
  - `projects/Snowman/Snowman.cbp` (compiles `mainSnowman.cpp`) — 3D snowman with free camera.
  - `projects/teste/teste.cbp` (compiles `main.cpp`) — map with collisions, brick textures (`tijolos.bmp`), minimap. `lista.c`/`lista.h` are a legacy linked-list experiment (not compiled by the `.cbp`; the struct lives in `main.cpp`).
- `third_party/glut/` — bundled GLUT 3.7 for Windows (`include/GL/glut.h`, `lib/glut32.lib`, `bin/glut32.dll`). Do not edit or delete.
- `references/` — professor-provided material (lecture PDFs, 2018 GLUT backup, snowman demo). Read-only reference; do not refactor.
- `docs/tutoriais/` — recorded tutorial archives (.zip containing .mht pages). `docs/media/` — 2020 screenshots. `docs/HISTORIA.md` — project timeline and branch status.
- `archive/` — historical 2020 code snapshot (formerly `Tai_essa_porra/`). Do not modify.

## Build, Test, and Development Commands

Open the relevant `.cbp` in Code::Blocks (20.03 with MinGW), then Build → Run:
- The `.cbp` files use relative paths (`../../third_party/glut/...`); keep them relative.
- Before running, copy `third_party/glut/bin/glut32.dll` next to the produced `.exe` (or add that folder to PATH), otherwise Windows reports "glut32.dll not found".
- There is no automated test suite — "testing" means running the project and visually checking rendering/interaction.
- Optional Linux cross-check: `x86_64-w64-mingw32-gcc projects/teste/main.cpp -Ithird_party/glut/include -Lthird_party/glut/lib -lglut32 -lopengl32 -lglu32 -lwinmm -lgdi32 -o teste.exe`.

## Coding Style & Naming Conventions

- C/C++ with GLUT callbacks; follow the style already used in `main.cpp`: 4-space indentation, `#include` guards via `#ifdef __APPLE__` for GLUT portability.
- Descriptive camelCase/lowerCamel variables (`deltaAngle`, `idTextura`); keep camera/collision state variables grouped and commented.
- One feature per file where practical; reference textures by relative path (never absolute Windows paths).
- Source files are Windows-1252/latin-1 encoded; preserve the encoding when editing.

## Testing Guidelines

No framework. For each change, run the project manually and verify: window opens, camera movement (Q/E/W/S/A/D/T/G, H/B, space/F, I/O/P/K presets), minimap, collisions, and textures load. Note the tested project and observed behavior in the commit or PR.

## Commit & Pull Request Guidelines

- History uses short, imperative Portuguese messages (e.g. "Adicionando texturas"). Keep this style; one logical change per commit.
- The repository's default branch is `master`; `develop` may be updated independently when the task requests it.
- Never commit `obj/`, `bin/`, `.depend` or `.layout` (see `.gitignore`).
- PRs should state which project folder changed, what was visually verified, and include a screenshot of the rendered scene when graphics change.

## Agent-Specific Instructions

- Avoid touching `third_party/glut/`, `references/`, `docs/tutoriais/` or `archive/`.
- Do not rewrite published git history or force-push unless the user explicitly authorizes it. A direct instruction to replace a branch authorizes that branch update.
- Do not assume `develop` contains the historical "boneco + música" version; inspect the current remote branch before describing or changing it.
- No profanity in folder names, commit messages or comments (the old `Tai_essa_porra/` was renamed to `archive/`).
