#!/usr/bin/env bash
set -Eeuo pipefail

readonly SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
readonly REPO_ROOT="$(cd -- "${SCRIPT_DIR}/.." && pwd -P)"

if [ $# -ne 2 ]; then
    printf 'Usage: %s <source.cpp> <output.exe>\n' "$0" >&2
    exit 2
fi

source_path="$1"
output_path="$2"
if [[ "$source_path" != /* ]]; then
    source_path="${REPO_ROOT}/${source_path}"
fi
if [[ "$output_path" != /* ]]; then
    output_path="${REPO_ROOT}/${output_path}"
fi

case "$source_path" in
    "${REPO_ROOT}/projects/teste/main.cpp"|"${REPO_ROOT}/projects/Snowman/mainSnowman.cpp") ;;
    *) printf 'Fonte não autorizada para o build i686: %s\n' "$source_path" >&2; exit 2 ;;
esac

case "$output_path" in
    "${REPO_ROOT}/build/windows-i686/teste.exe"|"${REPO_ROOT}/build/windows-i686/Snowman.exe") ;;
    *) printf 'Saída não autorizada para o build i686: %s\n' "$output_path" >&2; exit 2 ;;
esac

readonly CXX="${CXX:-i686-w64-mingw32-g++}"
OBJDUMP="${OBJDUMP:-i686-w64-mingw32-objdump}"
readonly GLUT_DIR="${REPO_ROOT}/third_party/glut"
readonly GLUT_DLL="${GLUT_DIR}/bin/glut32.dll"
readonly GLUT_LIB="${GLUT_DIR}/lib/glut32.lib"

command -v "$CXX" >/dev/null 2>&1 || { printf 'Compilador ausente: %s\n' "$CXX" >&2; exit 127; }
if ! command -v "$OBJDUMP" >/dev/null 2>&1 && [[ -x /mingw32/i686-w64-mingw32/bin/objdump.exe ]]; then
    OBJDUMP=/mingw32/i686-w64-mingw32/bin/objdump.exe
fi
command -v "$OBJDUMP" >/dev/null 2>&1 || { printf 'objdump ausente: %s\n' "$OBJDUMP" >&2; exit 127; }
[[ -r "$GLUT_DLL" && -r "$GLUT_LIB" ]] || { printf 'Arquivos GLUT necessários não estão legíveis.\n' >&2; exit 1; }
mkdir -p -- "$(dirname -- "$output_path")"

printf 'Compilando %s -> %s para Windows i686\n' "$source_path" "$output_path"

"$CXX" \
    -Wall -Wextra \
    -D_STDCALL_SUPPORTED \
    -I "${GLUT_DIR}/include" \
    "$source_path" \
    -L "${GLUT_DIR}/lib" \
    -lglut32 -lopengl32 -lglu32 -lwinmm -lgdi32 \
    -o "$output_path"

cp -- "$GLUT_DLL" "$(dirname -- "$output_path")/glut32.dll"

validate_format() {
    local artifact="$1"
    local expected="$2"
    local description="$3"
    local format
    format="$("$OBJDUMP" -f "$artifact")"
    if [[ "$format" != *"file format ${expected}"* ]]; then
        printf 'Formato inesperado para %s (%s):\n%s\n' "$description" "$artifact" "$format" >&2
        return 1
    fi
    printf 'Formato i386 confirmado: %s\n' "$description"
}

validate_format "$output_path" pei-i386 "executável"
validate_format "$(dirname -- "$output_path")/glut32.dll" pei-i386 "GLUT DLL"
validate_format "$GLUT_LIB" pe-i386 "GLUT import library"
printf 'Build e arquitetura concluídos: %s\n' "$output_path"

# Build BMP24 test (pure C++, no OpenGL)
if [[ "${1:-}" == "projects/teste/main.cpp" ]]; then
    printf '\n=== Building BMP24 decoder test ===\n'
    readonly TEST_SOURCE="${REPO_ROOT}/tests/bmp24_test.cpp"
    readonly TEST_OUTPUT="${REPO_ROOT}/build/windows-i686/bmp24_test.exe"

    if [[ -f "$TEST_SOURCE" ]]; then
        mkdir -p -- "$(dirname -- "$TEST_OUTPUT")"
        printf 'Compilando teste BMP24: %s\n' "$TEST_SOURCE"

        "$CXX" \
            -std=c++11 \
            -Wall -Wextra \
            -I "${REPO_ROOT}/projects/teste" \
            "$TEST_SOURCE" \
            -o "$TEST_OUTPUT"

        printf 'Teste BMP24 compilado com o toolchain i686: %s\n' "$TEST_OUTPUT"

        # Run the test
        printf '\n=== Executando teste BMP24 ===\n'
        cd "${REPO_ROOT}" && "$TEST_OUTPUT"
        TEST_EXIT=$?

        if [[ $TEST_EXIT -eq 0 ]]; then
            printf 'Teste BMP24: PASS\n'
        else
            printf 'Teste BMP24: FAIL (exit code %d)\n' "$TEST_EXIT" >&2
            exit $TEST_EXIT
        fi
    else
        printf 'Arquivo de teste BMP24 obrigatório não encontrado: %s\n' "$TEST_SOURCE" >&2
        exit 1
    fi
fi
