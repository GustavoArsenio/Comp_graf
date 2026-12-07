# Repository Guidelines

## Project Structure & Module Organization
This is a Computer Graphics university assignment: C/C++ projects rendering with GLUT, built in Code::Blocks on Windows.

- `Testes/` — active experiments, each a self-contained Code::Blocks project (e.g. `Testes/Snowman/Snowman.cbp`, `Testes/teste/teste.cbp`). Source in `main.cpp`, headers like `lista.h`, textures as `.bmp`/`.jpg`.
- `Tai_essa_porra/` — main project workspace.
- `Arquivos do Professor/` — professor-provided references (lecture PDFs, GLUT demos). Treat as read-only reference; do not refactor.
- `glu/` — bundled GLUT library for Windows (`include/GL`, `lib/glut32.lib`, `bin/glut32.dll`). Do not edit or delete.
- `*.zip`/`*.rar` archives — tutorials and backups; leave untouched.

## Build, Test, and Development Commands
Open the relevant `.cbp` in Code::Blocks (20.03, with GCC), then:
- **Build → Run** (Ctrl+F9/F10 equivalent): compiles and launches the demo window.
- Project settings must link `glu/lib` and copy `glu/bin/glut32.dll` next to the executable; adjust if linking fails.
- There is no automated test suite — "testing" means running the project and visually checking rendering/interaction.

## Coding Style & Naming Conventions
- C/C++ with GLUT callbacks; follow the style already used in `main.cpp`: 4-space indentation, `#include` guards via `#ifdef __APPLE__` for GLUT portability.
- Descriptive camelCase/lowerCamel variables (`deltaAngle`, `idTextura`); keep camera/collision state variables grouped and commented.
- One feature per file where practical (e.g. `lista.c`/`lista.h`); keep textures referenced by relative path.

## Testing Guidelines
No framework. For each change, run the project manually and verify: window opens, camera movement (WASD/arrows/mouse), collisions, and textures load. Note the tested project and observed behavior in the commit or PR.

## Commit & Pull Request Guidelines
- History uses short, imperative Portuguese messages (e.g. "Adicionando texturas", "Colisão no Eixo Y também"). Keep this style; one logical change per commit.
- Work on feature branches off `master` and merge via PR into `develop`/`master` (both branches exist on origin).
- PRs should state which project folder changed, what was visually verified, and include a screenshot of the rendered scene when graphics change.

## Agent-Specific Instructions
Avoid touching `glu/`, archives, or `Arquivos do Professor/`. Do not commit `obj/`, `bin/Debug`, or `.depend`/`.layout` churn unless the project file itself changed.
